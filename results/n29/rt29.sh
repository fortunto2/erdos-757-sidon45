#!/bin/bash
# realisability of the n=29 survivors (172 classes): controls first, then 76 shards, then summary
cd /root/w && mkdir -p rt29
sha256sum /root/rt/rt.cpp out29/final.txt > rt29/sha.txt
/root/rt/rt /root/rt/controls-small.txt > rt29/controls.txt 2> rt29/controls.err
/root/rt/rt /root/rt/n18-final.txt > rt29/n18.txt 2> rt29/n18.err
for i in $(seq 0 75); do /root/rt/rt out29/final.txt --shard $i/76 > rt29/s$i.txt 2> rt29/e$i.txt & done
wait
cat rt29/s*.txt | awk '{print $2}' | sort | uniq -c > rt29/verdicts.txt
cat rt29/e*.txt | awk -F'[= ]' '{c+=$2; f+=$4} END{print "exact_checks="c" false_alarms="f}' >> rt29/verdicts.txt
echo DONE >> rt29/verdicts.txt
