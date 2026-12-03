#!/bin/bash
# Full independent run of the n=23 max-chain step 22 -> 23 (plus extra validation steps).
# Parameters (23, MMIN 19, MMAX 21, TAU 10, DCAP 6) as in n23-level23-fixed-log.txt.
# Stages, each logged to logs/run-*.txt; STAGES overrides the default list "pre20 main val21 val22".
#   pre20 : 19 -> 20 from out23/level19.bin, compared with out23/level20.bin   (cheap)
#   main  : 22 -> 23 from out23/level22.bin, compared with out23fix/final.txt (the target)
#   val21 : 20 -> 21, compared with out23/level21.bin (12.06M classes, ~1h)
#   val22 : 21 -> 22, compared with out23/level22.bin (4.2M classes from 12M parents, hours)
set -u
cd "$(dirname "$0")"
TH=${TH:-8}
STAGES=${STAGES:-"pre20 main val21 val22"}
mkdir -p work/out23 logs
c++ -O3 -mcpu=native -std=c++17 -Wall -o indep indep.cpp || exit 1
./indep selftest || exit 1
stamp() { date '+%F %T'; }
step_cmp() {  # $1 = child level k, $2 = file with the stored child level, $3 = its record size
  local k=$1 W=work/out23
  echo "$(stamp) stage k=$k start" >> logs/run-progress.txt
  /usr/bin/time -l ./indep step 23 19 21 10 6 ../out23/level$((k-1)).bin 76 $W/mine$k.txt "$TH" > logs/run-step$k.txt 2>&1
  echo "step exit $?" >> logs/run-step$k.txt
  ./indep canon "$2" "$3" $W/theirs$k.txt "$TH" > logs/run-canon$k.txt 2>&1
  echo "canon exit $?" >> logs/run-canon$k.txt
  if [ "$k" = 23 ]; then
    python3 compare.py $W/mine$k.txt $W/theirs$k.txt ../out23fix/final.txt > logs/run-compare$k.txt 2>&1
  else
    python3 compare.py $W/mine$k.txt $W/theirs$k.txt > logs/run-compare$k.txt 2>&1
  fi
  echo "$(stamp) stage k=$k: $(tail -1 logs/run-compare$k.txt) | $(grep '^step' logs/run-step$k.txt | cut -c1-160)" >> logs/run-progress.txt
}
for s in $STAGES; do
  case $s in
    pre20) step_cmp 20 ../out23/level20.bin 76 ;;
    main)  step_cmp 23 ../out23fix/final.txt 0 ;;
    val21) step_cmp 21 ../out23/level21.bin 76 ;;
    val22) step_cmp 22 ../out23/level22.bin 76 ;;
  esac
done
echo "$(stamp) run.sh done" >> logs/run-progress.txt
