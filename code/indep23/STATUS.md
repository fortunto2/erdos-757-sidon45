# indep23: independent reproduction of the n=23 max-chain step 22 -> 23

Waiter: `wait-and-run.sh`, **PID 87307**, started 2026-10-22 01:48 with nohup. Polls every 5 min
(`logs/waiter.txt`), starts `run.sh` (nice 10, 8 threads) once the 15-min load average is below 6
at two consecutive polls. Progress of the run: `logs/run-progress.txt`.

## Design (shares no code with chain.cpp / maxchain.cpp / review/)
`indep.cpp`, from the spec in docs/paper-757/main.tex:
- canonical form: own individualisation-refinement (vertex colour refinement, lex-min edge
  certificate over all leaves, twin pruning, per-component canon); no nauty;
- pairs: matchings enumerated vertex by vertex, not pair-index subsets;
- tau: parent's minimum transversals by exclusion branching + packing bound, alive set as
  per-vertex bitsets; every kept child re-checked by direct B&B tau; every 997th rejected
  leaf audited by direct tau (must be < bound);
- linearity, Δ(child) = d <= DCAP, window, F7 (two disjoint edges + centre) and SDR (BFS) are
  checked on the child itself; windows from an own DP.
`compare.py` compares canonical class sets (and, for k=23, the (m,τ) histogram of final.txt).

## Validation (2 threads, nice 19) — canonical class sets equal at every level
| run | params | levels |
|---|---|---|
| mx14 | 14 0 12 6 6 | 1..14 (61); controls ma_tang, sat14 FOUND |
| mx16, mxfree_16 | 16 0 14 7 7 / 9 | 1..16 (7) |
| mx18 | 18 16 16 8 4 | 1..18 (3) |
| mxfree_18 | 18 0 16 8 9 | 1..18 (3) |
| out20 / out20hy | 20 18 18 9 4 / 20 0 18 9 9 | 1..20 (0) |
| out22 | 22 20 20 10 4 | 1..22 (0) |
| out23 | 23 19 21 10 6 | 1..19 (19,968 at k=19; kept-children 22,255,031 = original raw) |
Lemma audit, recheck, assertion counters: 0 bad everywhere. Logs: `logs/validate-*.txt`.

## Cost estimate for 22 -> 23
Stride-2000 sample of level22 (2,103 parents): 10.6 CPU-s, 218.6M leaves, 558 classes →
full step ≈ 21,000 CPU-s ≈ 45 min on 8 threads.
