#!/bin/bash
# Split the slow block 0 of level 27 (CHUNK=100000) into 1000 blocks of 100 tasks on the idle cores,
# merge them into blk0.bin, then restart the run from level 26 so it merges level 27 and goes on
# with finer blocks (CHUNK2=10000) for levels 28-29. Known answer: n=20 split/merge = plain run.
cd /root/w
echo "$(date +%T) split start" >> split27.log
START_K=26 CHUNK=100 BLK_LO=0 BLK_HI=1000 FORK_AT=50 NP=16 ./mc8/maxchain8 29 26 27 13 5 out29 72 >> split27.log 2>&1 || { echo "SPLIT-FAIL $?" >> split27.log; exit 1; }
n=$(ls out29/ck27_np16_c100 | grep -c '^blk[0-9]*\.bin$')
[ "$n" = 1000 ] || { echo "only $n blocks" >> split27.log; exit 1; }
if [ ! -e out29/ck27_np16_c100000/blk0.bin ]; then
  MERGE_OUT=out29/ck27_np16_c100000/blk0.bin ./mc8/maxchain8 merge $(for i in $(seq 0 999); do echo out29/ck27_np16_c100/blk$i.bin; done) >> split27.log 2>&1 || { echo "MERGE-FAIL" >> split27.log; exit 1; }
fi
echo "$(date +%T) blk0 ready" >> split27.log
W=206; M=205
if [ ! -e out29/level27.bin ] && grep -q maxchain7 /proc/$W/cmdline 2>/dev/null; then
  kill $W
  while kill -0 $M 2>/dev/null; do sleep 2; done
  echo "$(date +%T) old run stopped (worker $W)" >> split27.log
  cat > n29d.sh <<'EOS'
cd /root/w && CHUNK=100000 CHUNK2=10000 START_K=26 FORK_AT=50 NP=16 ./mc8/maxchain8 29 26 27 13 5 out29 76 > n29d.log 2>&1; echo EXIT $? >> n29d.log
EOS
  tmux new -d -s n29d bash /root/w/n29d.sh
  echo "$(date +%T) restarted as tmux n29d" >> split27.log
else
  echo "$(date +%T) old run already past blk0: no restart" >> split27.log
fi
