#!/usr/bin/env bash
# Independent replay of R. Iqbal's 17a bundle (diagonal Ramsey, C_17 <= 37589/10000*), commit a695c31.
# Usage: ./replay.sh [workdir]   Needs git, python3, cc (C11), elan (pulls lean v4.32.1; Mathlib cache ~7 GB).
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
WORK="${1:-$HERE/work}"
REPO=https://github.com/abdulrahimiqbal/verified-world-records
COMMIT=a695c319b510efe2c93ae01a31a8d2c41b2223ea
UP=https://github.com/snorin239/RamseyLean
UPC=90e87da214701dd6eb3d56a2c7121839d8269d14
OUT="$HERE/results"
mkdir -p "$WORK" "$OUT"
LOG="$OUT/replay.log"
: > "$LOG"
say() { echo "$@" | tee -a "$LOG"; }

say "== replay of $REPO @ $COMMIT, $(date -u +%FT%TZ)"
if [ ! -d "$WORK/repo" ]; then
  git clone -q --filter=blob:none --no-checkout "$REPO" "$WORK/repo"
  git -C "$WORK/repo" sparse-checkout set examples/ramsey_17a_asymmetric
fi
git -C "$WORK/repo" checkout -q "$COMMIT"
B="$WORK/repo/examples/ramsey_17a_asymmetric"
say "checked out $(git -C "$WORK/repo" rev-parse HEAD)"

say "== 1. bundle checksums (SHA256SUMS.txt)"
(cd "$B" && shasum -a 256 -c SHA256SUMS.txt) 2>&1 | tee -a "$LOG"

say "== 2. our endpoint check: exp(F_s(1)) from the certificate coefficients"
python3 -I "$HERE/check_endpoint.py" "$B/cert_17a_asym.json" | tee -a "$LOG"

say "== 3. author's C11 verifier"
cc -O2 -Wall -Wextra -Werror -std=c11 -o "$WORK/verify_17a_exact" "$B/verify_17a_exact.c"
s=$(date +%s); "$WORK/verify_17a_exact" "$B/cert_17a_asym.json" > "$OUT/verify_c.txt" 2>&1
say "$(grep -E 'CERTIFIED|TAMPER TESTS|ALL C11' "$OUT/verify_c.txt")  ($(( $(date +%s) - s )) s)"

say "== 4. author's Python verifier (about 18 min)"
s=$(date +%s); python3 -I "$B/verify_17a_exact.py" "$B/cert_17a_asym.json" > "$OUT/verify_py.txt" 2>&1
say "$(tail -5 "$OUT/verify_py.txt")  ($(( $(date +%s) - s )) s)"

say "== 5. Lean 4.32.1 + Mathlib: the three modules on $UP @ $UPC"
[ -d "$WORK/rl" ] || git clone -q "$UP" "$WORK/rl"
git -C "$WORK/rl" checkout -q "$UPC"
cp "$B"/ramsey_lean_mathlib/RamseyLean/Asym*.lean "$WORK/rl/RamseyLean/"
cp "$B"/ramsey_lean_mathlib/AxiomAudit.lean "$WORK/rl/"
export PATH="$HOME/.elan/bin:$PATH"
cd "$WORK/rl"
lake exe cache get >/dev/null 2>&1
s=$(date +%s); lake build RamseyLean.AsymBook RamseyLean.AsymDescent RamseyLean.AsymCertBridge > "$WORK/build.log" 2>&1
say "$(tail -1 "$WORK/build.log")  ($(( $(date +%s) - s )) s); sorry warnings: $(grep -c "declaration uses .sorry." "$WORK/build.log" || true)"
lake env lean AxiomAudit.lean > "$OUT/axioms.txt" 2>&1
say "axioms: $(grep -c 'depends on axioms: \[propext, Classical.choice, Quot.sound\]' "$OUT/axioms.txt") of $(wc -l < "$OUT/axioms.txt" | tr -d ' ') theorems use only propext, Classical.choice, Quot.sound"
for m in RamseyLean.AsymBook RamseyLean.AsymDescent RamseyLean.AsymCertBridge; do
  if lake env leanchecker "$m" >/dev/null 2>&1; then say "leanchecker $m: OK"; else say "leanchecker $m: FAIL"; fi
done

{ echo "date: $(date -u +%FT%TZ)"; echo "os: $(uname -srm)"; echo "cpu: $(sysctl -n machdep.cpu.brand_string 2>/dev/null || grep -m1 'model name' /proc/cpuinfo | cut -d: -f2)";
  echo "cc: $(cc --version | head -1)"; echo "lean: $(lean --version)"; echo "python: $(python3 --version)"; } > "$OUT/env.txt"
say "== done $(date -u +%FT%TZ)"
cd "$OUT" && shasum -a 256 replay.log verify_c.txt verify_py.txt axioms.txt env.txt > SHA256SUMS && cat SHA256SUMS
