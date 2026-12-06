# Number trace for `paper/main.tex` (v1.5.1, 6 Dec 2026)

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
| 0 of 555, 495, 477, 504, 513, 5184, 5280 | `results/n18-23/n16-maxchain-realise.json` |
| five extra classes violate (i) | `docs/reviews/maxchain-review.md` N2 (recorded in review, no separate data file) |

## n = 18, 20, 22

| Number | Source |
|---|---|
| 41/280/250/80/3 at k = 14..18 | `results/n18-23/n18-maxchain-log.txt` |
| three survivors m = 16, τ = 8; 0 of 11,880, 11,664, 12,100 | `results/n18-23/n18-realise.json`; `results/n18-23/n18-final.txt` (3 lines) |
| HY-free run returns the same three | `docs/reviews/maxchain-review.md` N1, N4 (finals diffed) |
| three survivors lie in min-chain level 14 | `docs/reviews/maxchain-review.md` N2 ("IN, IN, IN") |
| 47/528/2712/282/17/0 at k = 15..20 | `results/n18-23/n20-maxchain-log.txt` |
| n = 20 HY-free ends empty | `results/n18-23/n20-hyfree-log.txt` (k = 20: 0) |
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
| 1,440,012 exact checks, 0 false alarms | `results/n25/rt-n25.txt` (last lines) |
| 24 rows, norm √6, 6^12, 2·6^24 < 2^64, 128-bit | recomputed: 23 progression rows + 1 form; (√6)^24 = 6^12; 2·6^24 ≈ 9.5·10^18 < 2^64 ≈ 1.8·10^19 |
| 4,562 classes with e(S) ≥ \|S\| − 1, incl. all 13 with m = 22; remaining 6 | `results/n25/RESULTS.md` "Structure of the survivors" (13 + 4,546 + 3 = 4,562) |
| 19 special classes, 2.6 million assignments | `results/n25/rf-special.jsonl` (19 rows, sum 2,590,904, recomputed) |
| 300 random classes, 25.4 million assignments | `results/n25/rf-sample300.jsonl` (300 rows, sum 25,399,141, recomputed) |
| independent generator reproduces level 25 (4,568, same (m,τ)) | `results/n25/step25.log`, `compare25.log` (EQUAL) |
| levels 21–24 and final byte-identical across two runs | `results/n25/r25.sha`, `results/n25/RESULTS.md` "Rerun" |
| about 8 hours on 64- and 78-thread machines | `n25.log` (3,516 s to level 21) + `RESULTS.md` (≈ 4.3 h for 22–25) + `r25.log` (10,228 s full rerun) ≈ 8.1 h |
| witness 10^9 + 7919, B = A14 \ {454, 500, 526}, h(B) = 7, h = 15 | `results/n25/witness25.json`, `witness_check.py` |
| f(26) = 15 | *external* [Tu26] README "Exact values" (derived there) |

## n = 27 (Table 3 and text)

| Number | Source |
|---|---|
| 21,056,040 / 12,242,193 / 4,618,019 / 118,367 / 562 (no filter) | `results/n27/RESULTS.md` table; `results/n27/summary.txt` (levels 24–27) |
| 21,056,040 / 11,235,425 / 1,884,544 / 4,059 / 0 (filter) | `results/n27/RESULTS.md` table (filtered-run log not in repo: recorded in RESULTS.md only) |
| 4 with m = 24, 558 with m = 25, τ = 12 | `results/n27/final.txt` (562 lines; first two fields) |
| 122,801 exact checks, 0 false alarms | `results/n27/summary.txt` |
| FLINT test: 0 realisable, agrees on every class | `results/n27/RESULTS.md` "Realisability" |
| 10 pre-filter classes, reproduced in number; e(S) = \|S\| | `results/n27/indep27-prefilter.txt`, `RESULTS.md` |
| 47,807 of 21,103,847 (0.23 %) | `results/n27/RESULTS.md`; 47,807 / 21,103,847 = 0.2265 % |
| 10,102 / 131,935 / 51,267 / 137 at k = 24..27 | `results/n27/RESULTS.md` |
| 137 isomorphic to classes among the 562; 12,937 exact checks | `results/n27/catchup-final.txt` (137 lines), `RESULTS.md` |
| 22,048 s on an 80-thread machine | `results/n27/summary.txt` (`t=22048.3s`), `RESULTS.md` |
| upper bound: Turcotte's 27-point set | *external* [Tu27], `tests/test_c27_witness.py` in his repo |

## n = 29 (Table 4 and text)

| Number | Source |
|---|---|
| 28,725 / 758,859 / 2,458,801 / 17,597,849 / 727,200 / 10,258 / 172 | `results/n29/levels-n29.txt` |
| all 172 have m = 27, τ = 13 | `results/n29/levels-n29.txt` (k = 29: m27/t13:172), `final.txt` |
| 27,492 exact checks, 0 false alarms | `results/n29/rt-n29.txt` |
| 28 rows, 2·6^28 < 2^127 | recomputed: 27 rows + 1 form; 2·6^28 ≈ 1.2·10^22 |
| 140,090,802 assignments, none realisable | `results/n29/rf29.txt` (172 rows, `sdrs` sum recomputed = 140,090,802, `flint` sum 0) |
| independent generator reproduces level 29 | `results/n29/step29.log`, `compare29.log` (EQUAL) |
| three slow blocks recomputed; n = 20 known case | `results/n29/RESULTS.md` (level 27 block 0, level 28 blocks 0–1), `split27*.sh`, `split28.sh` |
| about 32 hours on an 80-thread machine | `results/n29/RESULTS.md` "Box" |

## n = 14 (Theorem 6, Table 5, Controls)

| Number | Source |
|---|---|
| 9 types, 12 progressions, h = 8; the nine integer sets | `results/RESULTS.md` "Realisable 14-point types"; `results/n14-realise.json` (score 4/7) |
| HY-free run: 61 classes, m = 12, τ = 6; 9 realisable | `results/n18-23/n14-hyfree-log.txt`; `results/n14-hyfree-rt.txt` (rerun 6 Dec 2026: 9 R, 52 U) |
| Turcotte's 2,910 sets fall into the same 9 types, 141–569 per type | `results/n14-types-vs-turcotte.txt`, `code/types14_vs_turcotte.py` (new, 6 Dec 2026) |
| SAT set {0, 323, …, 1018} is type 6; EA280 set is type 8 | `code/controls.py`; `docs/reviews/paper-referee.md` (type match) |

## Controls

| Number | Source |
|---|---|
| four families (min-degree chain) | `results/RESULTS.md` controls table (4 rows) |
| six families, up to 13 points and 11 edges, 332,157 classes | `docs/reviews/maxchain-review.md` N2 (recorded in review, no data file) |
| generator cannot reach m ≥ 19 | `docs/reviews/review23.md`, `docs/reviews/paper-referee.md` N2 |
| F7 0/54, Fano 0/24, Pasch 24/30 | `results/RESULTS.md` controls; `results/n18-23/REALISE-n23.md` |
| erratum: edge array for m > 18 | `results/n18-23/n23-maxchain-log-BUGGY-step23.txt` (k = 23: 0), README "Erratum" |

## Numbers without a data file in `results/` or `code/`

Three numbers rest on the review notes in `docs/reviews/` only: the 332,157 brute-force
classes of the six max-chain families, the "five extra classes violate (i)" at n = 16, and the
"IN, IN, IN" check at n = 18. The filtered n = 27 run's level counts are in
`results/n27/RESULTS.md` but its raw log is not in the repo. None of them carries a theorem:
each is a control or a cross-check of a result that has its own data file.
