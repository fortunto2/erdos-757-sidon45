#!/bin/bash
# Reproduce stored max-chain levels step by step with the independent generator and compare
# canonical class sets. usage: validate.sh DIR N MMIN MMAX TAU DCAP KMAX [THREADS]
set -u
cd "$(dirname "$0")"
D=../$1; N=$2; MMIN=$3; MMAX=$4; TAU=$5; DCAP=$6; KMAX=$7; TH=${8:-2}
W=work/$1; mkdir -p "$W"
fail=0
for k in $(seq 1 "$KMAX"); do
  if [ "$k" = 1 ]; then IN=EMPTY; else IN=$D/level$((k-1)).bin; fi
  K=$k ./indep step "$N" "$MMIN" "$MMAX" "$TAU" "$DCAP" "$IN" 76 "$W/mine$k.txt" "$TH" > "$W/step$k.log" || { echo "step $k exit $?"; fail=1; }
  ./indep canon "$D/level$k.bin" 76 "$W/theirs$k.txt" "$TH" > "$W/canon$k.log" || { echo "canon $k exit $?"; fail=1; }
  r=$(python3 compare.py "$W/mine$k.txt" "$W/theirs$k.txt" | head -1)
  python3 compare.py "$W/mine$k.txt" "$W/theirs$k.txt" > /dev/null || fail=1
  echo "$1 k=$k: $r | $(grep -o ' leaves [0-9]*\|recheck-bad [0-9]*\|lemma-audit [0-9]* bad [0-9]*\|assert-bad [0-9]*' "$W/step$k.log" | tr '\n' ' ')"
done
echo "$1 RESULT: $([ $fail = 0 ] && echo ALL-EQUAL || echo FAILURE)"
exit $fail
