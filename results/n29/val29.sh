#!/bin/bash
# n=29 cross-checks: (1) independent generator (indep.cpp, no nauty, no maxchain code) step 28->29
# from the stored level 28, compared as canonical class sets with maxchain's level 29;
# (2) realise_fast.py (every SDR, FLINT nullspace, shares nothing with rt.cpp) on all 172 classes.
cd /root/indep && mkdir -p work
( (time ./indep29 step 29 26 27 13 5 /root/w/out29/level28.bin 132 work/mine29.txt 36) > step29.log 2>&1
  ./indep29 canon /root/w/out29/level29.bin 132 work/theirs29.txt 36 > canon29.log 2>&1
  python3 compare.py work/mine29.txt work/theirs29.txt > compare29.log 2>&1
  echo "INDEP $(tail -1 compare29.log)" >> /root/w/val29.progress ) &
( cd /root/rf && true
  cat /root/w/rt29/s*.txt > /root/w/rt29/all.txt
  /root/.local/bin/uv run -q --with python-flint python realise23/realise_fast.py /root/w/out29/final.txt "" --jobs 36 > /root/w/rf29.txt 2>&1
  echo "RF rc=$? $(tail -2 /root/w/rf29.txt | tr '\n' ' ')" >> /root/w/val29.progress ) &
wait
echo DONE >> /root/w/val29.progress
