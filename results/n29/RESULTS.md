# n = 29: partial independent check that no 29-point (4,5)-set has a Sidon subset of only 16 points

**Verdict: partial independent check, no class survives; not a proof until a clean rerun.** Our
chain leaves 172 classes at n = 29 and none is realisable, but levels 1–26 and the level-27 blocks
other than block 0 were written by a build (`maxchain7`) whose source was not kept, and the
committed build took those blocks over unread on resume (`code/maxchain.cpp` at d148fd8, line 206).
f(29) = 17 was computed first by H. Turcotte (27 Oct 2026, unrefereed experiment folder on branch
`claude/intelligent-pasteur-22z06m`, commits 616de8aa, 9db8f29b) and is implied by claim 757-14 of
the Open Problems Lab (30 Nov 2026); it rests on those, see paper/main.tex (Computational result 4,
Corollary 6, conditional). Henning–Yeo gives h ≥ 16, and f(29) ≤ f(30) = 17 (Gill; Choi) by
deleting a point. *(Historical: v1.4 of this file read "Verdict: f(29) = 17" and called f(27) = 16
"not yet reproduced here"; both superseded, see `../n27/` and the README's priority correction.)*

## Shape

h = 16 means τ = 13. Henning–Yeo 17τ ≤ 5n + 3m gives m ≥ 26; m ≤ n − 2 = 27.
Degree cap 3Δ ≤ s + 12 with s = 5n + 3m − 17τ: Δ ≤ 4, 5 for m = 26, 27; uniform cap 5.

## Chain (`../../code/maxchain.cpp`, `maxchain 29 26 27 13 5`, NP = 16, up to 76 workers)

| k | classes | raw |
|---|---|---|
| 22 | 938 | 9,917,955 |
| 23 | 28,725 | 122,714 |
| 24 | 758,859 | 6,335,077 |
| 25 | 2,458,801 | 17,894,200 |
| 26 | 17,597,849 | 94,964,292 |
| 27 | 727,200 | 1,749,567 |
| 28 | 10,258 | 27,838 |
| 29 | **172** | 327 |

All levels: `levels-n29.txt` (every level: HY-violations 0). Level sha256: `level-sha-n29.txt`.
`final.txt` sha256 `a850ad42df1221bc226dbb231a66d7fd502ef38481f23d5656bb6466c22af0e1`:
172 classes, all m = 27, τ = 13 (none with m = 26).

Levels 27 and 28 were computed in checkpointed blocks of tasks (`CHUNK`). A block is the
dedup'ed union of its tasks' children (dedup = sort + unique), so a slow block can be recomputed
as smaller blocks and merged (`BLK_LO/BLK_HI`, `MERGE_OUT`): level 27 block 0 (100,000 tasks) as
1,000 blocks of 100 and its slowest 15 again as 1,500 one-task blocks (`split27*.sh`), level 28
blocks 0–1 as 2,000 blocks of 10 (`split28.sh`). Known answer before use: n = 20, a level-17 block
rebuilt from 10 smaller blocks and merged gives the same class count, and the resumed run gives a
byte-identical `final.txt` and identical per-level counts.

## Realisability

- `rt.cpp` (sha256 7f99a4e3…, `../../code/n23/rt.cpp`; DFS over middles, mod 2^61−1 screen,
  every prune confirmed by exact Bareiss in __int128): **172 of 172 unrealisable**
  (`rt-n29.txt`, `verdicts.txt`), 27,492 exact checks, 0 modular false alarms. At most 28 rows of
  norm ≤ √6, so every intermediate value is below 2·6^28 < 2^127.
- Controls on the same box first (`controls.txt`, `n18.txt`): Fano, F7, Fano−line U; Pasch R;
  the three n = 18 survivors U.
- Independent cross-check `realise_fast.py` (every SDR, FLINT nullspace, no code shared with
  rt.cpp): all 172 classes, **0 of 140,090,802 middle assignments realisable**, 0 disagreements
  (`rf29.txt`).

## Independent generator

`indep.cpp` (own canonical form, no nauty, no maxchain code; `Form::CAP` raised 24 → 28 for m = 27,
selftest 0 failures), started from the stored level 28: **172 classes, EQUAL** to maxchain's level 29
as canonical class sets, same (m, τ) histogram; every kept child re-checked by direct τ, 3,993,151
lemma audits, 0 bad (`step29.log`, `compare29.log`).

Box: Vast.ai, 80 threads, 125 GB; about 32 h wall time for the chain, with restarts.
