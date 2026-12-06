# n = 25: no (4,5)-set on 25 points has a Sidon subset of only 14 points

> Paths in this file are from the working repo (discovery-lab). Here: `../maxchain.cpp` is `code/maxchain.cpp`, `rt.cpp` is `code/n23/rt.cpp`, `realise_fast.py` is `code/n23/realise_fast.py`, `../indep23/indep.cpp` is `code/indep23/indep.cpp`.

*Historical header (4 Dec 2026), kept as written; the f(26) = 15 claim and "open: n = 29 only" are superseded: the paper uses at n = 26 only h ≥ 15 from Henning–Yeo, and f(25) = 15 needs no value of f(26) (see "Upper bound witness" below); f(25) = 15 was computed first by Turcotte (L023, 27 Oct) and by the Open Problems Lab (757-12), and f(29) = 17 by Turcotte (27 Oct) and OPL 757-14 (see the README's priority correction).*

**Verdict: f(25) = 15.** No 25-point (4,5)-set has h = 14 (Sidon ratio 14/25 < 4/7).
~~With f(24) = 14 and f(26) = 15 (Henning–Yeo + separated unions; Erdős Problem a Day, Turcotte)
and f non-decreasing, f(25) = 15.~~ *[Superseded: f(25) ≤ 15 is the explicit witness below
(`witness25.json`); no value of f(26) and no monotonicity is used.]* With n = 26, 28 excluded by
Henning–Yeo arithmetic and n = 27 by Turcotte (f(27) = 16, PR #7), every (4,5)-set with Sidon ratio
below 4/7 has ~~**at least 29 points**. Open: n = 29 only~~ *[superseded: at least 29 points as of
4 Dec; with f(29) = 17 (Turcotte, 27 Oct; OPL 757-14; both unrefereed) at least 30, Turcotte's
conclusion]* (30-point sets exist: Gill, Choi).

## Shape

h = 14 means τ = 11. Henning–Yeo 17τ ≤ 5n + 3m gives m ≥ 21; m ≤ n − 2 = 23.
Degree cap 3Δ ≤ s + 12 with s = 5n + 3m − 17τ: Δ ≤ 4, 5, 6 for m = 21, 22, 23; uniform cap 6.

## Chain (`../maxchain.cpp`, `maxchain 25 21 23 11 6`, 78 workers, NP = 16)

| k | classes | raw | note |
|---|---|---|---|
| 19 | 859 | | run 1 |
| 20 | 26,463 | 54,837,764 | run 1 |
| 21 | 714,576 | 1,831,205 | run 1, 3516 s |
| 22 | 2,433,913 | 15,619,236 | run 2 (resume from 21) |
| 23 | 17,446,802 | 86,721,392 | |
| 24 | 623,172 | 4,021,138 | m18:3, m19:1002, m20:622,167 |
| 25 | **4,568** | 30,380 | m22/τ11: 13, m23/τ11: 4,555 |

Logs: `n25.log` (run 1, levels 1–21, round-robin; killed at k = 22 because one worker held a
heavy parent), `n25b.log` (run 2, dynamic (parent, part) tasks). `final.txt` sha256
`03e64fc69fc602847c498baa6c334bbc15d940a595912fba99cbb732fe3b198c`.
Box: Vast.ai, 78 threads, 125 GB; about 4.3 h for levels 22–25.

## Realisability

- `rt.cpp` (DFS over middles, mod 2^61−1 screen, every prune confirmed by exact Bareiss):
  **4,568 of 4,568 unrealisable** (`rt-n25.txt`), 1,440,012 exact checks, 0 modular false
  alarms. DFS nodes per class: mean 1196, max 3395.
  Bareiss bound: at most 24 rows (23 progression rows + the tested form), each of norm ≤ √6,
  so by Hadamard every minor is ≤ 6^12 and every Bareiss product ≤ 6^24 < 2^63, far inside __int128.
- Controls on the box first: Fano 0/24, F7 0/54, Fano−line 0, Pasch 24/30; the three n = 18
  survivors U.
- Independent cross-check `realise_fast.py` (every SDR, FLINT nullspace, shares nothing with
  rt.cpp): the 19 special classes (`special19.txt`: 13 with m = 22, 6 without a dense subset),
  2,590,904 SDRs, 0 realisable (`rf-special.jsonl`); 300 random classes (seed 1), 25,399,141 SDRs,
  0 realisable, 0 disagreements with rt (`rf-sample300.jsonl`). A full pass was started and
  stopped after 181 classes (all agree, `rf25-partial.jsonl`): about 8 h for all 4,568.
- Independent generator (`../indep23/indep.cpp`, own canonical form, no nauty), started from the
  stored level 24 (623,172 parents): **level 25 reproduced exactly**, 4,568 = 4,568 classes,
  same (m,τ) counts (`step25.log`, `compare25.log`; 2.6e10 leaves, lemma audit 0 bad, recheck 0
  bad). Known answer first on the 1-in-8723 sample: 44 = 44 classes, kept 549 = maxchain raw 549.
  Steps up to level 24 are from maxchain alone.

## Structure of the survivors (rt diagnostics)

| m | dense subset (e(S) ≥ \|S\|−1) | Fano | count |
|---|---|---|---|
| 22 | yes | no | 13 |
| 23 | yes | no | 4,546 |
| 23 | yes | yes | 3 |
| 23 | no | no | 6 |

All 13 classes with m = 22 contain a dense subset, so they lie outside Turcotte's class C
(e(S) ≤ |S| − 2 for all S), consistent with his I11 (which forces m = 23 at n = 25 inside C).
Only 6 classes lie in C; they are unrealisable too.

## Sample check made before the full run

1 in 8723 of level 23 (2001 parents): 44 top classes, all m = 23, all U. Not a proof; kept
in the journal as the estimate that sized the run.

## Upper bound witness: f(25) <= 15

`witness25.json`: A14 ∪ (10^9 + 7919·B), A14 the 14-point set of type 1 (h = 8), B = A14 minus
{454, 500, 526} (11 points, h = 7). `witness_check.py` checks the (4,5) property on all 4-subsets
and finds h = 15 by exact branch and bound. So f(25) = 15 needs no outside value of f(26).

## Rerun for completeness (review M1, 2026-12-04)

The first run ignored worker exit status, so a worker killed by OOM would have dropped its tasks
silently. Evidence it did not: container cgroup `memory.events` oom_kill 0, disk 11%. Then a full
rerun from level 1 on a second machine (EPYC 7551P, 64 threads) with maxchain commit 1f61ada (source: `code/history/maxchain-1f61ada.cpp`)
(aborts on a failed worker or missing shard; fault-injection tested) and a different split
(NP = 7, DEDUP_AT = 1e7, P = 62): **same class counts and (m,τ) histograms at every level**
(`n25.log`, `n25b.log` vs `r25.log`); **final.txt identical** (sha256 03e64fc6…). The second run's
level hashes are 0ca67c4c, 6489b4ac, 4152e513, a87a5eae (levels 21–24, `r25.sha`); the first run's
level files and hashes were not kept, so only final.txt is compared byte by byte.
