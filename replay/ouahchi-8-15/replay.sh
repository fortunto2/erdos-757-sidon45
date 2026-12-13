#!/usr/bin/env bash
# Independent replay of A. Ouahchi's Lean proof of C_5b >= 8/15 (Erdos #757), commit c7e4f67.
# Usage: ./replay.sh [workdir]   (env PACKAGES=<dir> reuses an existing Mathlib v4.37.0-rc2 .lake/packages)
# Needs: git, curl, python3, elan (lean toolchain v4.37.0-rc2 ships leanchecker, leanexport, nanoda_bin).
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
WORK="${1:-$HERE/work}"
REPO=https://github.com/aminouahchiao-lab/erdos757-eight-fifteenths
COMMIT=c7e4f6785ac09c1636f9aaa63546f5990e16d8a7
FC=f606af160664c5a10952e9a957b100a1cd45bbeb
TC=leanprover--lean4---v4.37.0-rc2
OUT="$HERE/results"
mkdir -p "$WORK" "$OUT"
LOG="$OUT/replay.log"
: > "$LOG"
say() { echo "$@" | tee -a "$LOG"; }
t() { local s; s=$(date +%s); "$@"; echo "  ($(( $(date +%s) - s )) s)" >>"$LOG"; }

say "== replay of $REPO @ $COMMIT, $(date -u +%FT%TZ)"
[ -d "$WORK/repo" ] || git clone -q "$REPO" "$WORK/repo"
git -C "$WORK/repo" checkout -q "$COMMIT"
say "checked out $(git -C "$WORK/repo" rev-parse HEAD)"
L="$WORK/repo"
say "toolchain: $(cat "$L/lean-toolchain")"
say "mathlib rev in manifest: $(python3 -I -c 'import json,sys; m=json.load(open(sys.argv[1])); print([p["rev"] for p in m["packages"] if p["name"]=="mathlib"][0])' "$L/lake-manifest.json")"

say "== 1. statement against Formal Conjectures @ $FC"
curl -sfL "https://raw.githubusercontent.com/google-deepmind/formal-conjectures/$FC/FormalConjectures/ErdosProblems/757.lean" -o "$WORK/fc757.lean"
curl -sfL "https://raw.githubusercontent.com/google-deepmind/formal-conjectures/$FC/FormalConjecturesForMathlib/Combinatorics/Basic.lean" -o "$WORK/fcbasic.lean"
python3 -I "$HERE/check_statement.py" "$L" "$WORK/fc757.lean" "$WORK/fcbasic.lean" | tee -a "$LOG"

say "== 2. source scan (sorry, native_decide, axiom, eval/IO)"
grep -nE '^\s*(axiom|#eval|run_cmd)|native_decide|\bsorry\b|IO\.|implemented_by|@\[extern' "$L"/Solution.lean \
  | grep -vE '^[0-9]+:\s*(--|/-)' | tee -a "$LOG" || true
say "(Challenge.lean has the one intended sorry: it is the statement file)"

say "== 3. lake build"
export PATH="$HOME/.elan/bin:$PATH"
cd "$L"
if [ -n "${PACKAGES:-}" ]; then mkdir -p .lake; ln -sfn "$PACKAGES" .lake/packages; else t lake exe cache get >>"$LOG" 2>&1; fi
t lake build >>"$LOG" 2>&1
say "$(grep "declaration uses .sorry." "$LOG" | grep -vc '^warning: Challenge.lean' | sed 's/^/sorry warnings outside Challenge: /')"

say "== 4. axioms"
lake env lean "$HERE/Axioms.lean" 2>&1 | tee -a "$LOG"

say "== 5. kernel replay (leanchecker)"
for m in Solution; do
  if lake env leanchecker "$m" >/dev/null 2>&1; then say "leanchecker $m: OK"; else say "leanchecker $m: FAIL"; fi
done

say "== 6. independent kernel: nanoda_bin (Rust) on the export of the main theorem"
B="$HOME/.elan/toolchains/$TC/bin"
lake env "$B/leanexport" Solution -- Erdos757EightFifteenths.eight_fifteenths_le_sSup E757.main_ineq > "$WORK/solution.export"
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

{ echo "date: $(date -u +%FT%TZ)"; echo "os: $(uname -srm)"; echo "cpu: $(sysctl -n machdep.cpu.brand_string 2>/dev/null || grep -m1 'model name' /proc/cpuinfo | cut -d: -f2)";
  echo "elan: $(elan --version 2>&1 | head -1)"; echo "lean: $(cd "$L" && lean --version)"; echo "lake: $(cd "$L" && lake --version)";
  echo "mathlib: v4.37.0-rc2 ($(python3 -I -c 'import json,sys; m=json.load(open(sys.argv[1])); print([p["rev"] for p in m["packages"] if p["name"]=="mathlib"][0])' "$L/lake-manifest.json"))";
  echo "python: $(python3 --version)"; } > "$OUT/env.txt"
say "== done $(date -u +%FT%TZ)"
cd "$OUT" && shasum -a 256 replay.log env.txt > SHA256SUMS && cat SHA256SUMS
