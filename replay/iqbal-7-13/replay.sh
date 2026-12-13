#!/usr/bin/env bash
# Independent replay of R. Iqbal's Lean proof of C_5b >= 7/13 (Erdos #757), commit 00d4e4a.
# Usage: ./replay.sh [workdir]   (env PACKAGES=<dir> reuses an existing Mathlib v4.37.0-rc2 .lake/packages)
# Needs: git, curl, python3, elan (lean toolchain v4.37.0-rc2 ships leanchecker, leanexport, nanoda_bin).
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
WORK="${1:-$HERE/work}"
REPO=https://github.com/abdulrahimiqbal/verified-world-records
COMMIT=00d4e4acac99c86358b61959a5b7b0019b10a453
FC=f606af160664c5a10952e9a957b100a1cd45bbeb
TC=leanprover--lean4---v4.37.0-rc2
OUT="$HERE/results"
mkdir -p "$WORK" "$OUT"
LOG="$OUT/replay.log"
: > "$LOG"
say() { echo "$@" | tee -a "$LOG"; }
t() { local s; s=$(date +%s); "$@"; echo "  ($(( $(date +%s) - s )) s)" >&2; }

say "== replay of $REPO @ $COMMIT, $(date -u +%FT%TZ)"
[ -d "$WORK/repo" ] || git clone -q "$REPO" "$WORK/repo"
git -C "$WORK/repo" checkout -q "$COMMIT"
say "checked out $(git -C "$WORK/repo" rev-parse HEAD)"
D="$WORK/repo/examples/erdos757_5b_seven_thirteenths"
L="$D/lean"
say "toolchain: $(cat "$L/lean-toolchain")"
say "mathlib rev in manifest: $(python3 -I -c 'import json,sys; m=json.load(open(sys.argv[1])); print([p["rev"] for p in m["packages"] if p["name"]=="mathlib"][0])' "$L/lake-manifest.json")"

say "== 1. statement against Formal Conjectures @ $FC"
curl -sfL "https://raw.githubusercontent.com/google-deepmind/formal-conjectures/$FC/FormalConjectures/ErdosProblems/757.lean" -o "$WORK/fc757.lean"
curl -sfL "https://raw.githubusercontent.com/google-deepmind/formal-conjectures/$FC/FormalConjecturesForMathlib/Combinatorics/Basic.lean" -o "$WORK/fcbasic.lean"
python3 -I "$HERE/check_statement.py" "$L" "$WORK/fc757.lean" "$WORK/fcbasic.lean" | tee -a "$LOG"

say "== 2. source scan (sorry, native_decide, axiom, eval/IO)"
grep -nE '^\s*(axiom|#eval|run_cmd)|native_decide|\bsorry\b|IO\.|implemented_by|@\[extern' "$L"/*.lean "$L"/E757SevenThirteenths/*.lean \
  | grep -vE '^\S+:[0-9]+:\s*(--|Zero `sorry`)' | grep -v 'Challenge.lean' | tee -a "$LOG" || true
say "(Challenge.lean has the one intended sorry: it is the statement file)"

say "== 3. lake build"
export PATH="$HOME/.elan/bin:$PATH"
cd "$L"
if [ -n "${PACKAGES:-}" ]; then mkdir -p .lake; ln -sfn "$PACKAGES" .lake/packages; else t lake exe cache get >>"$LOG" 2>&1; fi
t lake build >>"$LOG" 2>&1
say "$(grep -c "declaration uses 'sorry'" "$LOG" | sed 's/^/sorry warnings outside Challenge: /')"

say "== 4. axioms"
lake env lean "$HERE/Axioms.lean" 2>&1 | tee -a "$LOG"

say "== 5. kernel replay (leanchecker) on every module"
B="$HOME/.elan/toolchains/$TC/bin"
for m in Solution E757SevenThirteenths.Basic E757SevenThirteenths.Bridge E757SevenThirteenths.Claim4Base \
         E757SevenThirteenths.Claim46 E757SevenThirteenths.TypeIIITable E757SevenThirteenths.TypeA; do
  if lake env leanchecker "$m" >/dev/null 2>&1; then say "leanchecker $m: OK"; else say "leanchecker $m: FAIL"; fi
done

say "== 6. independent kernel: nanoda_bin (Rust) on the export of the main theorem"
lake env "$B/leanexport" Solution -- Erdos757SevenThirteenths.seven_thirteenths_le_sSup > "$WORK/solution.export"
say "export: $(wc -c < "$WORK/solution.export") bytes"
cat > "$WORK/nanoda.json" <<JSON
{"export_file_path": "$WORK/solution.export", "use_stdin": false, "num_threads": 4,
 "stack_size_bytes": 1073741824, "permitted_axioms": ["propext", "Classical.choice", "Quot.sound"],
 "unpermitted_axiom_hard_error": false, "nat_extension": true, "string_extension": true,
 "print_success_message": true}
JSON
say "nanoda_bin: $TC/bin/nanoda_bin (nanoda_lib 0.4.31, shipped with the toolchain)"
s=$(date +%s); "$B/nanoda_bin" "$WORK/nanoda.json" > "$WORK/nanoda.out" 2>&1 || true
say "$(sed -n 1p "$WORK/nanoda.out")  ($(( $(date +%s) - s )) s; the pretty-printer note is about printing axioms, not checking)"

say "== 7. author's Python verifier"
python3 -I "$D/verify_typeIII.py" 2>&1 | tee "$OUT/verify_typeIII.txt" | tee -a "$LOG"

{ echo "date: $(date -u +%FT%TZ)"; echo "os: $(uname -srm)"; echo "cpu: $(sysctl -n machdep.cpu.brand_string 2>/dev/null || grep -m1 'model name' /proc/cpuinfo | cut -d: -f2)";
  echo "elan: $(elan --version 2>&1 | head -1)"; echo "lean: $(cd "$L" && lean --version)"; echo "lake: $(cd "$L" && lake --version)";
  echo "mathlib: v4.37.0-rc2 ($(python3 -I -c 'import json,sys; m=json.load(open(sys.argv[1])); print([p["rev"] for p in m["packages"] if p["name"]=="mathlib"][0])' "$L/lake-manifest.json"))";
  echo "python: $(python3 --version)"; } > "$OUT/env.txt"
say "== done $(date -u +%FT%TZ)"
cd "$OUT" && shasum -a 256 replay.log verify_typeIII.txt env.txt > SHA256SUMS && cat SHA256SUMS
