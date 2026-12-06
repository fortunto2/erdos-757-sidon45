# Number trace for `paper/main.tex` (v1.5.1 + review rounds 1–4 fixes, 6 Dec 2026)

Every number in the paper, with the file it comes from. "Recomputed" means re-derived on
6 Dec 2026 from the file (script or arithmetic shown), not copied from a summary.
Paths are relative to the repo root. External numbers (other people's results) point to the
cited source and are marked *external*.

## Henning–Yeo arithmetic (Sections 1–2, abstract)

All recomputed with one script: for every n ≤ 29 and h with h/n < 4/7, τ = n − h, keep
m ≤ n − 2 with 17τ ≤ 5n + 3m; cap Δ ≤ ⌊(5n + 3m − 17τ + 12)/3⌋.

| Number in paper | Value | Check |
|---|---|---|
| shapes (n,h) for n ≤ 24 | (16,9) (18,10) (20,11) (22,12) (23,13) | script output, no other n ≤ 24 |
| m ranges | (16,7): m ≥ 13; (18,8): 16; (20,9): 18; (22,10): 20; (23,10): 19–21 | script |
| n = 24: τ ≥ 11 needs m ≥ 23 > 22 | 187 ≤ 120 + 3m ⇒ m ≥ 22.3 | arithmetic |
| degree caps | Δ ≤ 4 for (16,13) (18,16) (20,18) (22,20) (23,19); 5 for (16,14) (23,20); 6 for (23,21) | script |
| trivial cap | ⌊(n − 1)/2⌋ | linearity |
| n = 25: τ = 11, 21 ≤ m ≤ 23, caps 4,5,6 | script | also `results/n25/RESULTS.md` "Shape" |
| n = 27: τ = 12, 23 ≤ m ≤ 25, cap 6 | script | `results/n27/RESULTS.md` "Shape" |
| n = 29: τ = 13, 26 ≤ m ≤ 27, caps 4,5 | script | `results/n29/RESULTS.md` "Shape" |
| n = 26, 28: h ≥ 15, 16; 15/26 > 4/7, 16/28 = 4/7; 16/27 > 4/7 | ⌊(5n + 3(n−2))/17⌋ = 11, 12; 105 > 104; 112 > 108 | arithmetic |
| n = 27: Henning–Yeo alone allows h = 15 | τ ≤ ⌊210/17⌋ = 12 | arithmetic |
| n = 14: α ≥ 8 | τ ≤ ⌊(70 + 36)/17⌋ = 6 | arithmetic |
| c ≥ 8/15 gives h ≥ 14 (n = 25), h ≥ 16 (n = 29) | ⌈25·8/15⌉ = 14, ⌈29·8/15⌉ = 16 | arithmetic |
| 17/30 < 4/7 | 119 < 120 | arithmetic |
| self-similar family 11 + 9K, 7 + 5K; K = 6: 65, 37; bound 5/9 | *external* [EPAD]; 37/65 < 4/7 and K = 5 gives 32/56 = 4/7 | arithmetic |
| 1/2 + 1/(141·76), 3/5, 9/17, 4/7, 9001/17000, 8/15 | *external* [Bl757, GL95, MT26, OPL26, Ou26] | — |
| c ≥ 1/2 by Erdős and Sós | *external* [Bl757], re-read 6 Dec 2026: "Erdős and Sós proved that c ≥ 1/2"; [Tao5b] lists 1/2 under [GL95] ("a short 2-colorability argument"); the paper gives both | — |
| F7: τ = 3, 17·3 = 51 > 50 = 5·7 + 3·5 | arithmetic (7 points, 5 edges) | — |
| 2,910 sets, 12 progressions (Turcotte) | *external* [Tu26]: `data/census_n14_m12_summary.json` (`n_affine_classes: 2910`) | also `results/n14-types-vs-turcotte.txt` |
| 6 ≤ n ≤ 15 and n = 17, 19, 21 on Tao's page | *external* [Tao5b] | — |

## n = 16 (Table 1 and text)

| Number | Source |
|---|---|
| 121,143 / 2,532,413 / 33,240,040 / 6,530,370 / 2 at k = 12..16 | `results/RESULTS.md` "Level sizes"; `results/n16-log.txt` (level 15, 16 lines) |
| about 5 minutes on 6 cores | `results/RESULTS.md` ("6 workers", "Total about 5 min wall time") |
| both survivors m = 14, τ = 7 | `results/n16-realise.json` |
| 0 of 5184, 0 of 5280 | `results/n16-realise.json` (`sdrs`, `realisable_mu`) |
| 7-point, 6-edge Fano-minus-a-line | `results/RESULTS.md` "Conclusion" |
| 7 classes HY-free, all m = 14, τ = 7 | `results/n18-23/n16-maxchain-log.txt` (level k=16: 7, m14/t7:7) |
| HY-free n = 16 parameters: every m ≤ 14, trivial cap 7 | round 4: `results/n18-23/n16-hyfree-rerun.txt` (`maxchain 16 0 14 7 7`, code at 4951476; level lines identical to the original log, times stripped) |
| 0 of 555, 495, 477, 504, 513, 5184, 5280 | `results/n18-23/n16-maxchain-realise.json` |
| all seven violate (i): five with e(S) = \|S\|, two (Fano minus a line) with e(S) = \|S\| − 1 | `results/n18-23/n16-dense-check.txt` (max e(S) − \|S\| histogram 0: 5, −1: 2; per class by number of middle assignments) |

## n = 18, 20, 22

| Number | Source |
|---|---|
| 41, 280, 250, 80, 3 at k = 14..18 (HY-free run: m ≤ 16, cap 9) | `results/n18-23/n18-maxchain-log.txt` (window 0..16 at k = 18: the HY-free run, as the paper now says) |
| three survivors m = 16, τ = 8; 0 of 11,880, 11,664, 12,100 | `results/n18-23/n18-realise.json`; `results/n18-23/n18-final.txt` (3 lines) |
| capped run (m = 16, Δ ≤ 4): same counts at k = 14, 15, 17, 18; 245 instead of 250 at k = 16 (m10/t6: 239 vs 244); same three classes (round 3: the old "same level counts" was false) | `results/n18-23/n18-rerun-capped-vs-hyfree.txt` (round 2: both runs redone 6 Dec 2026 with `code/maxchain.cpp` at HEAD; both finals sha256 f6d9d03d… = committed `n18-final.txt`) |
| three survivors lie in min-chain level 14 | removed from the paper in round 2 (only in `docs/reviews/maxchain-review.md` N2; a soundness check, carries nothing) |
| 47/528/2712/282/17/0 at k = 15..20 | `results/n18-23/n20-maxchain-log.txt` |
| n = 20 HY-free ends empty | `results/n18-23/n20-hyfree-log.txt` (k = 20: 0) |
| HY-free n = 20 parameters: every m ≤ 18, trivial cap 9 | round 4: `results/n18-23/n20-hyfree-rerun.txt` (`maxchain 20 0 18 9 9`; class counts and histograms identical at every level; raw count at k = 18 is 452 vs 541, raw depends on the worker count: P = 1/2/6 give 9,299/446/617, all 282 classes) |
| 45/318/250/95/3/0 at k = 17..22 | `results/n18-23/n22-maxchain-log.txt` |

## n = 23

| Number | Source |
|---|---|
| 813 / 19,968 / 201,615 / 12,059,483 / 4,204,760 at k = 18..22 | `results/n18-23/n23-maxchain-log-BUGGY-step23.txt` (levels ≤ 22, m ≤ 18, unaffected by the bug) |
| 86,094 at k = 23; 152 with m = 20, 85,942 with m = 21 | `results/n18-23/n23-level23-fixed-log.txt` |
| none realisable; 61,863,808 DFS nodes | `results/n18-23/rt-n23.txt.gz` (86,094 lines `U`, column 3 summed = 61,863,808, recomputed) |
| up to 253,440 assignments per class | `results/n18-23/REALISE-n23.md` |
| 11.8 million assignments over 200 random classes | `results/n18-23/sample200.jsonl` (200 rows, `sdrs` sum 11,838,299, recomputed) |
| 2^61 − 1 | `code/n23/rt.cpp` |
| indep. generator: levels of n = 14..22, n = 23 levels 1–20 | `code/indep23/STATUS.md` (validation table), `results/indep23/validate-*.txt`, `results/indep23/run-compare20.txt` (EQUAL) |
| level 22 (4,204,760) and 23 (86,094) reproduced | `results/indep23/run-compare22.txt`, `run-compare23.txt` (EQUAL, same (m,τ) histogram) |
| step 20 → 21 stopped after ten hours | `results/indep23/run-step21.txt` (35,385 s real, exit 143) |

## n = 25 (Table 2 and text)

| Number | Source |
|---|---|
| 859 / 26,463 / 714,576 / 2,433,913 / 17,446,802 / 623,172 / 4,568 | `results/n25/n25.log`, `n25b.log`, `r25.log` |
| 13 with m = 22, 4,555 with m = 23 | `results/n25/r25.log` (level 25 line), `step25.log` |
| 1,440,012 exact checks, 0 false alarms | `results/n25/verdicts.txt` (total; `rt-n25.txt` holds only the per-class lines) |
| 24 rows, norm √6, 6^12, 2·6^24 < 2^64, 128-bit | recomputed: 23 progression rows + 1 form; (√6)^24 = 6^12; 2·6^24 ≈ 9.5·10^18 < 2^64 ≈ 1.8·10^19 |
| 4,562 classes with e(S) ≥ \|S\| − 1, incl. all 13 with m = 22; remaining 6 | `results/n25/RESULTS.md` "Structure of the survivors" (13 + 4,546 + 3 = 4,562); `results/n25/dense-check.txt` (4,562 / 6; histogram −2: 6, −1: 1,017, 0: 3,545) |
| 19 special classes, 2.6 million assignments | `results/n25/rf-special.jsonl` (19 rows, sum 2,590,904, recomputed) |
| 300 random classes, 25.4 million assignments | `results/n25/rf-sample300.jsonl` (300 rows, sum 25,399,141, recomputed) |
| independent generator reproduces level 25 (4,568, same (m,τ)) | `results/n25/step25.log`, `compare25.log` (EQUAL) |
| first run resumed once from its own level 21 | `results/n25/n25b.log` line 27 ("resume from level 21: 714576 classes") |
| two runs: same class count and (m,τ) histogram at every level | `results/n25/n25.log` + `n25b.log` vs `r25.log` (level lines diffed 6 Dec 2026, raw counts and times excluded: identical, 25 levels). Second-run level hashes: `r25.sha`. First-run level hashes: not in the repo, so the paper no longer says "byte-identical" |
| about 8 hours on 64- and 78-thread machines | `n25.log` (3,516 s to level 21) + `RESULTS.md` (≈ 4.3 h for 22–25) + `r25.log` (10,228 s full rerun) ≈ 8.1 h |
| witness 10⁹ + 7919 (pdftotext renders it "109 + 7919"), B = A14 \ {454, 500, 526}, h(B) = 7, h = 15 | `results/n25/witness25.json`, `witness_check.py` |
| f(26) = 15 | removed from the paper (round 1: not one of the certificates cited) |
| τ ≥ 12 would need m ≥ 27 > 23 | recomputed: 17·12 = 204 ≤ 125 + 3m ⇒ m ≥ 26.3, so m ≥ 27 |
| Turcotte's X_0..X_5 = our six (i)-respecting classes, one by one | `results/n25/l023-vs-ours.txt` from `cd code && python3 l023_vs_n25.py ../results/n25/turcotte-L023-X.txt ../results/n25/final.txt` (119 s on Apple M5, byte-identical rerun in round 3; networkx VF2 on incidence graphs; input `results/n25/turcotte-L023-X.txt`, copied from L023 at commit b923512e, sha256 of the certificate in the header). Our six = lines 3772, 3773, 4145, 4146, 4147, 4252 of `final.txt` (max e(S) − \|S\| = −2); bijection X0↔3, X1↔4, X2↔2, X3↔5, X4↔1, X5↔0, as found independently by the round-2 referee |
| the other 4,562 violate (i) | 4,568 − 6; `results/n25/dense-check.txt` |

## n = 27 (Table 4 and text)

| Number | Source |
|---|---|
| 21,056,040 / 12,242,193 / 4,618,019 / 118,367 / 562 (row "no filter from k = 24, on filtered k = 23"; k = 23 is the filtered level, the unfiltered one has 21,103,847) | `results/n27/RESULTS.md` table; `results/n27/summary.txt` (levels 24–27) |
| 21,056,040 / 11,235,425 / 1,884,544 / 4,059 / 0 (filter) | `results/n27/RESULTS.md` table (filtered-run log not in repo: recorded in RESULTS.md only) |
| 4 with m = 24, 558 with m = 25, τ = 12 | `results/n27/final.txt` (562 lines; first two fields) |
| 430 classes with e(S) = \|S\|, 132 with e(S) = \|S\| − 1 | `results/n27/dense-check.txt` |
| 122,801 exact checks, 0 false alarms | `results/n27/summary.txt` |
| FLINT test: 0 realisable, agrees on every class | `results/n27/RESULTS.md` "Realisability" |
| 10 pre-filter classes, reproduced in number; e(S) = \|S\| | `results/n27/indep27-prefilter.txt`, `RESULTS.md` |
| 47,807 of 21,103,847 (0.23 %) | `results/n27/RESULTS.md`; 47,807 / 21,103,847 = 0.2265 % |
| 10,102 / 131,935 / 51,267 / 137 at k = 24..27 (Table 4 row "no filter, the 47,807 dropped at k = 23"); union at k = 27 = 562 | `results/n27/RESULTS.md` line 43 |
| 137 isomorphic to classes among the 562; 12,937 exact checks | `results/n27/catchup-final.txt` (137 lines), `RESULTS.md` |
| 22,048 s on an 80-thread machine | `results/n27/summary.txt` (`t=22048.3s`), `RESULTS.md` |
| upper bound: Turcotte's 27-point set | *external* [Tu27], `tests/test_c27_witness.py` in his repo |

## n = 29 (Table 3 and text)

| Number | Source |
|---|---|
| 28,725 / 758,859 / 2,458,801 / 17,597,849 / 727,200 / 10,258 / 172 | `results/n29/levels-n29.txt` |
| all 172 have m = 27, τ = 13 | `results/n29/levels-n29.txt` (k = 29: m27/t13:172), `final.txt` |
| 27,492 exact checks, 0 false alarms | `results/n29/verdicts.txt` (total; `rt-n29.txt` holds only the per-class lines) |
| 28 rows, 2·6^28 < 2^127 | recomputed: 27 rows + 1 form; 2·6^28 ≈ 1.2·10^22 |
| 140,090,802 assignments, none realisable | `results/n29/rf29.txt` (172 rows, `sdrs` sum recomputed = 140,090,802, `flint` sum 0) |
| independent generator reproduces level 29 | `results/n29/step29.log`, `compare29.log` (EQUAL) |
| three slow blocks recomputed (level 27 block 0 as 1,000 blocks, level 28 blocks 0–1 as 2 × 1,000); n = 20 known case | `results/n29/RESULTS.md`, `split27b.sh` (checks 1000 c100 blocks), `split27b.log` ("merged 1000 files"), `split28.log` (two "merged 1000 files") |
| 15 slowest level-27 c100 blocks again as 1,500 one-task blocks, merged by a second helper; first helper killed | `results/n29/split27b.sh` (BLK_LO=0 BLK_HI=1500, CHUNK=1; merges c100 blk0–14; kills PIDs 6800/6804), `split27b.log` ("merged 100 files -> …/blk14.bin", "merged 1000 files -> …c100000/blk0.bin: 151403 classes") |
| block files written to tmp + rename | `code/maxchain.cpp` at d148fd8: `write_level(f + ".tmp", …)` then `rename` in the merge path and in each worker's block write (`_exit(6)` on failure). Scoped in the paper to maxchain8; maxchain7 unknown |
| n = 20 split/merge control: a level-17 block rebuilt from 10 blocks gives the same class count | `results/n29/RESULTS.md` (run notes only, no log; listed as an exception in the paper since round 3) |
| merge and level abort on a missing block | `code/maxchain.cpp` at d148fd8 (`missing %s` → exit 5 in merge mode; `missing shard` → exit 5 in the level merge) |
| level-27 blocks of maxchain7 taken over unread; read_level has no count | round 4: `code/maxchain.cpp:255` (`if (access(f.c_str(), R_OK) == 0) continue;`), `code/chain.cpp` `read_level` (fread to EOF); 2,816 blocks = ⌈17,597,849 · 16 / 100,000⌉ (NP 16 from `ck27_np16_*` in `split27b.log`, CHUNK 100,000 from `results/n29/RESULTS.md`); merged 31 s after resume (`n29d.log`, k = 27 line) |
| builds maxchain7 / maxchain8; levels 1–26 and level-27 blocks ≠ 0 by maxchain7 | `split27.sh`, `split27b.sh` (kill `maxchain7` worker 206, restart as `mc8/maxchain8` from level 26), `n29d.log` (resume from 26, level 27 merged in 31 s), `n29e.log` (resume from 27) |
| maxchain8 source = `code/maxchain.cpp` at d148fd8, sha256 a0f62188… | `git show d148fd8:code/maxchain.cpp \| shasum -a 256` = a0f6218886222665c477101c1d0dc70601d8ea79da093ff8957ba4e5d164bdf0. That the binary was built from it is from the commit, not from a binary hash (none recorded) |
| extension step, filters, window unchanged 747b0db → d148fd8 | `git diff 747b0db d148fd8 -- code/maxchain.cpp`: hunks only in `main()` (merge mode, CHUNK, BLK_LO/HI, CHUNK2) |
| all 172 contain S with e(S) = \|S\| | `results/n29/dense-check.txt` (histogram 0: 172) |
| τ ≥ 14 would need m ≥ 31 > 27 | recomputed: 17·14 = 238 ≤ 145 + 3m ⇒ m ≥ 31 |
| about 32 hours on an 80-thread machine | `results/n29/RESULTS.md` "Box" (paper now says the figure is from run notes; `levels-n29.txt` has no timings) |
| witness: Gill's 30-point set minus 38,930,218, 29 points, (4,5), h = 17 | `results/n29/witness29.json`, `results/n29/witness29-check.txt` (`../n25/witness_check.py`: all 4-subsets, exact branch and bound, 5 s). The 30-point list is the "30-point certificate" printed by Gill's ancillary `verify_erdos757.py` (Zenodo 24521014, sha256 27dceb21…, "All checks passed" rerun 6 Dec 2026) |

## n = 14 (Theorem 7, Table 5, Controls)

| Number | Source |
|---|---|
| 9 types, 12 progressions, h = 8; the nine integer sets | `results/RESULTS.md` "Realisable 14-point types"; `results/n14-realise.json` (score 4/7) |
| HY-free run: 61 classes, m = 12, τ = 6; 9 realisable | `results/n18-23/n14-hyfree-log.txt`; `results/n14-hyfree-rt.txt` (rerun 6 Dec 2026: 9 R, 52 U) |
| Turcotte's 2,910 sets fall into the same 9 types, 141–569 per type | `results/n14-types-vs-turcotte.txt`, `code/types14_vs_turcotte.py` (new, 6 Dec 2026) |
| SAT set {0, 323, …, 1018} is type 6; EA280 set is type 8 | `code/controls.py`; `docs/reviews/paper-referee.md` (type match) |

## Controls

| Number | Source |
|---|---|
| four families (min-degree chain), 87,093 classes | `results/RESULTS.md` controls table (4 rows: 73 + 3,250 + 221 + 83,549 = 87,093; the 83,549 row is a subset check, 83,549 ⊆ 83,554) |
| six families, up to 13 points and 11 edges, 2,474,852 generator classes, none missing | `results/maxchain-vs-brute.txt` (rerun 6 Dec 2026; 73 + 3,250 + 83,549 + 221 + 2,055,602 + 332,157 = 2,474,852; the old 332,157 was the (13,11,τ≥5) family alone) |
| generator cannot reach m ≥ 19 | `docs/reviews/review23.md`, `docs/reviews/paper-referee.md` N2 |
| F7 0/54, Fano 0/24, Pasch 24/30 | `results/RESULTS.md` controls; `results/n18-23/REALISE-n23.md` |
| erratum: edge array for m > 18 | `results/n18-23/n23-maxchain-log-BUGGY-step23.txt` (k = 23: 0), README "Erratum" |

## Priority dates (round 2)

| Claim | Source |
|---|---|
| Turcotte: f(25) = 15 by computation, 27 Oct 2026 06:35 UTC | *external*, hturcotte1/Erdos-757, branch `claude/intelligent-pasteur-22z06m`, commit 9ea13d70 (GitHub API, 6 Dec 2026) |
| L023 certificate, submitted, one declared GAP, 08:48 UTC; referee runs 10:39 UTC NEEDS-WORK, 10:50 UTC ACCEPT WITH FIXES; not in `results/LEDGER.md` of the branch | commit b923512e; `results/reviews/L023-f25-equals-15__referee__20261027T103944Z.md` and `…T105008Z.md` on the branch; LEDGER.md lists L020–L022, L024 only (GitHub API, 6 Dec 2026) |
| L023 commit time, 08:48 UTC | commit b923512e (2026-10-27T08:48:21Z; commit message and certificate header read 6 Dec 2026) |
| "I11 at n=29 by computation, f(29)=17", journal, no certificate, 10:55 UTC | commit e4954171 (GitHub API, 6 Dec 2026) |
| our runs 4–5 Dec 2026 | commit dates of 747b0db (n = 25) and d148fd8 (n = 29) |
| PR #557 merged 5 Dec; PR #570 opened 6 Dec, open, title "5b: credit Turcotte for f(25), f(29); …" | `gh pr view 570 -R teorth/optimizationproblems` (6 Dec 2026) |
| names Suresh Kannan, Gilson; Ouahchi commits c820c67, c7e4f67 | *external*, teorth `constants/5b.md` references (read 6 Dec 2026) |

## Numbers without a data file in `results/` or `code/`

After round 1 (6 Dec 2026): the 332,157 control and the n = 16 "five extra classes" now have data
files (`results/maxchain-vs-brute.txt`, `results/n18-23/n16-dense-check.txt`); "byte-identical"
(n = 25) and f(26) = 15 were removed from the paper. Still review-notes only: the n = 18 push-down
check ("IN, IN, IN", `docs/reviews/maxchain-review.md` N2), the HY-free n = 18 run returning the
same three classes (N1, N4), and the filtered n = 27 run's raw log (counts in
`results/n27/RESULTS.md`). None of them carries a theorem.

After round 2: the n = 18 capped-vs-HY-free claim has a log (`n18-rerun-capped-vs-hyfree.txt`) and
the push-down sentence is gone. The paper now lists its exceptions in the reproducibility paragraph:
n = 29 levels 1–26 and level-27 blocks ≠ 0 (build maxchain7, source lost; rerun with the committed
code not done, ≈ 32 h), the n = 27 levels 1–23 and filtered-run logs (left on the rented machine),
and wall times (run notes).

## Priority dates (round 3): Open Problems Lab

| Claim | Source |
|---|---|
| 757-5: Lean proof of f(20) = 12, f(22) = 13, 29 Nov 2026 13:10 UTC | *external*, kyleglsn22-spec/open-problems-lab commit 8f8a0ff8 (PR #276), GitHub API 6 Dec 2026 |
| 757-12: f(25) = 15, cell (25,23,11) has 6 classes (Δ ≤ 4), none realisable; engine reproduces 144 outside cell lists; internal audit pending | commit a9633e34 (2026-11-29T15:51Z); `ledger/erdos-757.md` line 142–148 (blob 55e57115, read 6 Dec 2026) |
| 757-13: I11 on class C for n ≤ 28, own engine; internal audit pass (PR 351) | commit 7cd37ba9 (2026-11-29T21:11Z); ledger lines 153–160 |
| 757-14: I11 for n = 29, 30; Conjecture A for ≤ 30 points; internal audit pass (PR 835) | commit 5a622e36 (2026-11-30T00:34Z); ledger lines 161–164 |
| I11 at n = 29 ⇒ f(29) = 17 | recomputed: 11τ ≤ 87 + 2·27 = 141 ⇒ τ ≤ 12 ⇒ h ≥ 17 |
| Henning–Yeo Theorem 7 formalised in Lean | `Lab/HenningYeo/Theorem7.lean` (`theorem7_of_theorem6`, hypotheses `IsL3`, `F7Free`), read 6 Dec 2026 |

## Numbers without a data file (round 3)

Added to the paper's exception list: the n = 20 split/merge control (run notes only). The n = 29
statement no longer says "complete proof with released data"; it lists what is released (top
level, level log, sha256 of levels 23–29) and that a clean rerun with the committed code is planned.

## Priority and status (round 4)

All read through the GitHub API on 6 Dec 2026.

| Claim in the paper | Source |
|---|---|
| Turcotte n = 28/29 computation: folder `experiments/20261027-0340-induction-n28-n29-f25`, 03:10–11:10 UTC, unrefereed | *external*, branch `claude/intelligent-pasteur-22z06m`: README ("I11 holds on C for n = 29: YES", "UNREFEREED computation"), `PROVENANCE_29.md`, `needed_cells.json`, `results.json` (key n29, closure 192 cells), `validate/val_output.txt` ((29,27,13,3) noprune hits_all = 0), `lists_sha256.txt` (cell_29_27_13_D3.txt sha256 37bbced6…; the .txt itself is not in the repository, only its `.json` count file, `{"classes": 0}`) |
| n = 28 at 616de8aa (05:52 UTC), final 9db8f29b (10:59 UTC) | commits of that folder |
| L023 concludes no (4,5)-set with ≤ 28 points beats 4/7 | as quoted in round-4 review; with I11 at n = 28 from the same folder |
| L014: submitted 18 Oct 00:29 UTC, merged 20 Oct (PR #4, 19:14 UTC); cell (23,21,10) | commit 39b767e7 (2026-10-18T00:29:41Z), PR #4 merged 2026-10-20T19:14:38Z; `experiments/prover/L014/README.md` line 1: "the maximum-degree-3 case of the record cell (23,21,10) is empty"; the 699 Δ = 4 classes are L012 Theorem 3(a), non-realisable by 3(b), recomputed in L014 C5(a) |
| L014 C5(c): the 2,910 census sets occupy 9 of the 11 classes of cell(14,12,6,4) (hence the 9 types, conditional on L004) | `results/proofs/L014-f23-equals-14.md` C5(c), identical at 39b767e7 (submitted 2026-10-18T00:29:41Z, on main via PR #3, 2026-10-20T16:09Z) and 979a093 (merge of PR #4) |
| OPL notes 757-15: (23,21,10) 699 classes, 0 realisable | `explorer/erdos757/tight/TIGHT.md` table row; commit 25c9bc81 (2026-11-30T04:09Z, PR #1363); `ledger/audits.md` line 2374 (PASS) |
| OPL 757-14 audit: 13 of 15 cells rerun, top cells (29,27,13,3), (30,26,13,3) accepted from committed trace | `ledger/audits.md` line 2326 |
| Zenodo v1.5.0 (record 24888792) description: unconditional 30 points, "9 types (new here)" | Zenodo API `records/24888792`, read 6 Dec 2026 |
| at (23,21) I11 allows τ = 10 | recomputed: 11·10 = 110 ≤ 69 + 42 = 111 |
| OPL 757-12 audit: pass, conditional on outside I11 (PR #312, 5f6acf9); ledger entry still "pending" | `ledger/audits.md` line 1781; `ledger/erdos-757.md` line 148 |
| OPL 757-13 audit pass (PR #351), 757-14 audit pass (PR #835); 757-14 states Conjecture A ≤ 30 points, not f(29) | `ledger/audits.md` lines 2151–2155 and 2326; `ledger/erdos-757.md` lines 161–164 |

## Numbers without a data file (round 4)

Added to the paper's exception list: the n = 25 machines and work splits (not in `n25.log`,
`n25b.log`, `r25.log`), and the four min-degree-chain control families (87,093; table in
`results/RESULTS.md` only). Removed from it by new logs: the HY-free n = 16 and n = 20 parameters.

## Round 5 additions (6 Dec 2026)

| Number / claim | Source |
|---|---|
| SAT set ≅ type 6, EA2026 set ≅ type 8; both (4,5), h = 8, 12 progressions; the 9 table types pairwise non-isomorphic | `results/n14-controls-types.txt` (`code/controls14_types.py`) |
| n = 20 / n = 22 capped runs reproduced with code at 4951476 (`maxchain 20 18 18 9 4`, `maxchain 22 20 20 10 4`) | headers of `results/n18-23/n20-maxchain-log.txt`, `n22-maxchain-log.txt`; originals are discovery-lab c6e79c9 (20 Oct, before the MAXE fix b4679d2) |
| n = 25 builds b4679d2 (run 1, levels 1–21), 53baa39/5ad108c (run 1, 22–25), 1f61ada (run 2); extension step identical up to the first-pair split | `code/history/` (sources + sha256 + diff notes) |
| n = 29 timings: k = 27 31.0 s, k = 28 1.8 s, k = 29 908.0 s (resumed steps only) | `results/n29/n29d.log` line 32, `n29e.log` lines 32–33 |
| `maxchain.cpp` existence-only skip: line 206 at d148fd8, line 255 at 4951476 | `git show d148fd8:code/maxchain.cpp` |
| OPL engine reproduces all 144 of Turcotte's cell lists, incl. (23,21,10,3) empty and (23,21,10,4) 699 | OPL `explorer/erdos757/cell25/results/crosscheck_outside.log` (commit a9633e34), `SUMMARY equal=144 different=0` |
| PR #570 credits OPL | teorth/optimizationproblems PR #570, commit f7ec7f67 (6 Dec 2026, per round-5 review) |
| Turcotte K66 f(21) = 12, K70 f(19) = 11 | hturcotte1/Erdos-757 commits 5667c453 (27 Oct 06:27 UTC), 86811744 (27 Oct 09:02 UTC) |
| f(27) ≤ 16: Turcotte's C27 (27 points, (4,5), h = 16) | `results/n27/witness27.json`, `witness27-check.txt` (`results/n25/witness_check.py`); source L016 `experiments/prover/L016/c27_construction.py` at a1f28cc8 |
| Turcotte's 30-point conclusion and the n = 29 cells (29,26,13) by L017 Thm 1(e), (29,27,13,3) and (28,24,12,3) empty | hturcotte1/Erdos-757 `journal/LOG.md` at e4954171 (27 Oct 10:55:53 UTC), entry "2026-10-27T10:55Z" |
| L017 accepted by two AI referee runs (05:25, 05:30 UTC), ledger K64 | L017 STATUS line and `kb/known_results.md` row K64 at e4954171 |
| n = 16 min-degree run: 776.9 s to level 15, resume from 14 ending at 142.2 s | `results/n16-log.txt` lines 15–18 |
| maxchain7 killed by `split27b.sh` line 25 at 13:56:00 | `results/n29/split27b.log` line 51; `split27.log` ends at "12:50:07 split start" |
