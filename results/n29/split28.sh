#!/bin/bash
# Level 28 tail: blocks 0,1 of c10000 (tasks 0..19999) as 2000 blocks of 10 tasks on the idle cores,
# merged back; then stop the n29d workers 7687 7688 (parent 7532 exits) and restart from level 27
# (level 28 blocks reused) as tmux n29e with CHUNK2=1000 for level 29.
cd /root/w
L=split28.log
echo "$(date +%T) split28 start" >> $L
START_K=27 CHUNK=10 BLK_LO=0 BLK_HI=2000 FORK_AT=50 NP=16 ./mc8/maxchain8 29 26 27 13 5 out29 74 >> $L 2>&1 || { echo "SPLIT-FAIL $?" >> $L; exit 1; }
for b in 0 1; do
  f=out29/ck28_np16_c10000/blk$b.bin
  [ -e $f ] && continue
  MERGE_OUT=$f ./mc8/maxchain8 merge $(for t in $(seq $((1000*b)) $((1000*b+999))); do echo out29/ck28_np16_c10/blk$t.bin; done) >> $L 2>&1 || { echo "MERGE-FAIL $b" >> $L; exit 1; }
done
echo "$(date +%T) blk0 blk1 ready" >> $L
if [ ! -e out29/level28.bin ] && grep -q maxchain8 /proc/7532/cmdline 2>/dev/null; then
  for w in 7687 7688; do grep -q maxchain8 /proc/$w/cmdline 2>/dev/null && kill $w; done
  while kill -0 7532 2>/dev/null; do sleep 2; done
  echo "$(date +%T) n29d stopped" >> $L
  echo 'cd /root/w && CHUNK=10000 CHUNK2=1000 START_K=27 FORK_AT=50 NP=16 ./mc8/maxchain8 29 26 27 13 5 out29 76 > n29e.log 2>&1; echo EXIT $? >> n29e.log' > n29e.sh
  tmux new -d -s n29e bash /root/w/n29e.sh
  echo "$(date +%T) restarted as tmux n29e" >> $L
else
  echo "$(date +%T) n29d already past level 28 blocks: no restart" >> $L
fi
