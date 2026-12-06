# n = 27: no (4,5)-set on 27 points has a Sidon subset of only 15 points

**Verdict: independent check of Turcotte's f(27) = 16; see Limits (levels 1–23 computed once, build not recorded; the unfiltered step 26 → 27 was checked by no second code).** First obtained by H. Turcotte (certificate L016,
[hturcotte1/Erdos-757](https://github.com/hturcotte1/Erdos-757)); this is an independent check by a
different method. Henning–Yeo alone allows h = 15 at n = 27; the upper bound f(27) ≤ 16 is
Turcotte's 27-point witness C27, rechecked here (`witness27.json`, `witness27-check.txt`: (4,5), h = 16). With f(25) = 15 (`../n25/`), f(29) = 17 (H. Turcotte, 27 Oct 2026,
unrefereed computation [Tu2026c]; Open Problems Lab claim 757-14 [OPL26b]; our `../n29/` run is only
a partial check) and Henning–Yeo for n = 26, 28, **the smallest (4,5)-set with h(A)/|A| < 4/7 has
exactly 30 points, assuming f(29) = 17** (the size of Gill's and Choi's sets). This conclusion is
Turcotte's own (journal entry 2026-10-27T10:55Z, commit e4954171, unrefereed; his n = 29 cell
(29,26,13) is closed by his L017, Theorem 1(e), accepted by two AI referee runs).

**Limits of this check.** Levels 1–23 were computed once; their log stayed on the rented machine and
only a prefix of the unfiltered level-23 hash (d6967326…) was kept. Both runs below share levels 1–23
and the extension code. The independent generator was never run on the unfiltered run: it reproduced
in number only the 10 pre-filter classes of the filtered run's step 26 → 27, so step 26 → 27 of the
unfiltered run is checked by no second code, and levels 24–26 of that run were not hashed.

## Shape

h = 15 means τ = 12. Henning–Yeo 17τ ≤ 5n + 3m gives m ≥ 23; m ≤ n − 2 = 25. Degree cap
3Δ ≤ s + 12 with s = 5n + 3m − 17τ: uniform cap 6.

## Chain (`../../code/maxchain.cpp`, `maxchain 27 23 25 12 6`, up to 76 workers)

Two runs on a rented 80-thread machine (Vast.ai, 125 GB), both from the same stored level 23.

| k | classes, max-flow filter off from level 24 | classes, max-flow filter on |
|---|---|---|
| 23 | 21,056,040 | 21,056,040 |
| 24 | 12,242,193 | 11,235,425 |
| 25 | 4,618,019 | 1,884,544 |
| 26 | 118,367 | 4,059 |
| 27 | **562** | **0** (10 before the filter) |

HY-violations 0 at every level of both runs.

**Run without the max-flow filter** (`summary.txt`): `maxchain 27 23 25 12 6 out27nf 76` with
`CHUNK=200 CHUNK2=200 INTERLEAVE_FROM=24 START_K=23 FORK_AT=50 NP=16`, no `SPARSE_FROM`,
22,048 s. `final.txt`: 562 classes (m = 24: 4, m = 25: 558; all τ = 12), sha256
`d8ce37701c86b226c4b204d7ff96b37c2e64545263414a4564ac97e5d5996a80`.

**Filtered run**: same code with `SPARSE_FROM=23`, a per-class max-flow check of
e(S) ≤ |S| − 2 for every vertex set S (fact (i) of the paper: Ma–Tang Lemma 2.4 applied to
every subset). It ends with 0 classes at level 27 (raw 31 → 10 classes before the filter, all 10
dropped).

**What the second run checks.** Both runs use Ma–Tang Lemma 2.4 through m_k ≤ k − 2 along
the deletion chain. The run without the max-flow filter cross-checks the filter's implementation
(which applies Lemma 2.4 to all subsets); it is not independent of the lemma. The stored level 23 that both runs start from was itself written
with `SPARSE_FROM=23`: the filter removed 47,807 of 21,103,847 classes (0.23%) there. 
The 47,807 classes the filter removed at level 23 were then run up without the filter as well (10,102 / 131,935 / 51,267 / 137 classes at k = 24..27); 137 reach level 27, all unrealisable by rt.cpp (12,937 exact checks, 0 false alarms) and realise_fast. All 137 are isomorphic to classes among the 562 (the union is the same 562 classes); list in
`catchup-final.txt` (sha256 `ca5dcd5d290dbb02de7b3bbe99db03e77941a2a6e4414a3ca0a0d1c1f04e8c15`).
The dropped set was taken as the unfiltered level 23 (21,103,847, sha256 d6967326…) minus the
filtered one, compared byte by byte: exactly 47,807. Run: same binary and env, `START_K=23`,
651 s; rt controls 3U + 1R first; realise_fast 0 realisable, 0 disagreements, 499 s. So without
the max-flow filter on levels 23–27, level 27 has 562 classes and none is realisable; Lemma 2.4
is still used through m_k ≤ k − 2. Fact (i) is a consequence of Ma–Tang
Lemma 2.4, and the chain uses m_k ≤ k − 2 on every level in any case, so both runs depend on that lemma
(and on levels 1–23, computed once); the second run removes the filter code as a single point of failure for
levels 23–27.

## Realisability (all 562 classes)

- `rt.cpp` (`../../code/n23/rt.cpp`, run as `rt final.txt --shard i/76`): controls first
  (3 non-realisable + 1 realisable reproduced); **562 of 562 unrealisable**, 122,801 exact checks,
  0 modular false alarms (`summary.txt`).
- `realise_fast.py` (`../../code/n23/realise_fast.py`, run as `realise_fast FINAL '' --jobs 76`;
  every middle assignment, FLINT exact nullspace, no code shared with rt.cpp): 562 classes,
  **0 realisable**, 0 disagreements with rt.cpp, 1,046 s.

## The 10 pre-filter classes of the filtered run

`indep27-prefilter.txt` lists them as produced by the independent generator `indep.cpp`
(own canonical form, no nauty, `Form::CAP` 28), started from the filtered run's level 26
(4,059 classes): 10 classes, all m = 25, τ = 12, equal in number to maxchain's pre-filter count;
2,593 lemma audits, 0 bad. An independent max-flow (networkx) confirms max(e(S) − |S|) = 0 > −2
on all 10, so the filter's drop is correct. rt.cpp: all 10 unrealisable (5,472 exact checks,
0 false alarms); realise_fast agrees. A canonical comparison of these 10 with the 562 of the
run without the filter has not been made yet.
