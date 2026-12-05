#!/bin/bash
# The 15 slowest c100 blocks (tasks 0..1499) again, one task per block, on the idle cores; then
# rebuild those c100 blocks by merge, stop helper 1 (PIDs 6800 bash, 6804 maxchain8 + children),
# and do split27.sh's tail: blk0 of c100000, stop the old worker 206, restart as tmux n29d.
cd /root/w
L=split27b.log
echo "$(date +%T) split b start" >> $L
START_K=26 CHUNK=1 BLK_LO=0 BLK_HI=1500 FORK_AT=50 NP=16 ./mc8/maxchain8 29 26 27 13 5 out29 60 >> $L 2>&1 || { echo "SPLITB-FAIL $?" >> $L; exit 1; }
for b in $(seq 0 14); do
  f=out29/ck27_np16_c100/blk$b.bin
  [ -e $f ] && continue
  MERGE_OUT=$f ./mc8/maxchain8 merge $(for t in $(seq $((100*b)) $((100*b+99))); do echo out29/ck27_np16_c1/blk$t.bin; done) >> $L 2>&1 || { echo "MERGE-B-FAIL $b" >> $L; exit 1; }
done
if grep -q split27 /proc/6800/cmdline 2>/dev/null; then kill 6800; fi
if grep -q maxchain8 /proc/6804/cmdline 2>/dev/null; then kill $(pgrep -P 6804) 6804; fi
sleep 3
n=$(ls out29/ck27_np16_c100 | grep -c '^blk[0-9]*\.bin$')
[ "$n" = 1000 ] || { echo "only $n c100 blocks" >> $L; exit 1; }
if [ ! -e out29/ck27_np16_c100000/blk0.bin ]; then
  MERGE_OUT=out29/ck27_np16_c100000/blk0.bin ./mc8/maxchain8 merge $(for i in $(seq 0 999); do echo out29/ck27_np16_c100/blk$i.bin; done) >> $L 2>&1 || { echo "MERGE-FAIL" >> $L; exit 1; }
fi
echo "$(date +%T) blk0 ready" >> $L
W=206; M=205
if [ ! -e out29/level27.bin ] && grep -q maxchain7 /proc/$W/cmdline 2>/dev/null; then
  kill $W
  while kill -0 $M 2>/dev/null; do sleep 2; done
  echo "$(date +%T) old run stopped (worker $W)" >> $L
  echo 'cd /root/w && CHUNK=100000 CHUNK2=10000 START_K=26 FORK_AT=50 NP=16 ./mc8/maxchain8 29 26 27 13 5 out29 76 > n29d.log 2>&1; echo EXIT $? >> n29d.log' > n29d.sh
  tmux new -d -s n29d bash /root/w/n29d.sh
  echo "$(date +%T) restarted as tmux n29d" >> $L
else
  echo "$(date +%T) old run already past blk0: no restart" >> $L
fi
