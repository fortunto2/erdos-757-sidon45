# Erdős Problem #757: independent verification that no (4,5)-set with at most 27 points has Sidon ratio below 4/7 (f(25) = 15, f(27) = 16; first by Turcotte), and a partial check at n = 29

[![DOI](https://zenodo.org/badge/1426742593.svg)](https://doi.org/10.5281/zenodo.23494596)

All our results and verifications, one verify script each: https://github.com/fortunto2/discovery-lab-results

Computer-assisted results on Erdős Problem #757, the constant C_5b in Tao's repository
of optimisation constants. The constant is the largest c such that every (4,5)-set of
n reals contains a Sidon subset of size c·n. A (4,5)-set is a set in which every 4
points determine at least 5 distinct differences. Ma–Tang (arXiv 2602.23282, 2026) prove
9/17 ≤ c ≤ 4/7; a self-similar family (erdosproblemaday.com, 2026-10-17) gives c ≤ 5/9,
with 65 points in its first set below 4/7. The smallest known set below 4/7 has 30 points
(h = 17, K. Gill, doi:10.5281/zenodo.24521014, 24 Nov 2026; also K. Choi,
doi:10.5281/zenodo.24651310).

**New (v1.10, 2026-12-15): independent replay of Pan Arabica Systems' Lean proof of C_5b >= 6/11**
(commit 8f4f3ed of PanoramicaSystems/erdos757-six-elevenths). Both definition bodies match Formal Conjectures.
Comparator's Lean default, nanoda and con-ron kernels accepted all four statements. See [the replay report](replay/pa-6-11/).

**New (v1.9, 2026-12-13): independent replay of R. Iqbal's 17a certificate (diagonal Ramsey, C_17 <= 3.7589*)**
(commit a695c31 of abdulrahimiqbal/verified-world-records, Tao PR #749): checksums, our own recomputation of
exp F(1), both of the author's exact verifiers (C and Python), Lean 4.32.1 + Mathlib build, standard axioms and
`leanchecker`. The Lean part proves the reduction; the 3.7589 instance rests on the verifiers. See `replay/iqbal-17a/`.

**New (v1.8, 2026-12-13): independent replay of A. Ouahchi's Lean proof of C_5b >= 8/15**
(commit c7e4f67 of aminouahchiao-lab/erdos757-eight-fifteenths, Palomar PALOMAR-2026-12-05-000021): clean build,
statement compared with Formal Conjectures, standard axioms, `leanchecker`, and the Rust type checker `nanoda_bin`
on the exported proof (16,853 declarations, 0 errors). See `replay/ouahchi-8-15/`.

**New (v1.7, 2026-12-13): independent replay of R. Iqbal's Lean proof of C_5b >= 7/13**
(commit 00d4e4a of abdulrahimiqbal/verified-world-records): clean build, statement compared with Formal
Conjectures, standard axioms, `leanchecker` on all modules, the Rust type checker `nanoda_bin` on the exported
proof (15,393 declarations, 0 errors), and the author's `verify_typeIII.py`. See `replay/iqbal-7-13/`.

**New (v1.5, 2026-12-06): our own run of f(27) = 16.** f(27) = 16 was first obtained by H. Turcotte
(certificate L016); this is an independent verification by a different method. The max-degree
chain `maxchain 27 23 25 12 6`, run without the max-flow sparse-subset filter on levels 23–27, leaves 562
hypergraph classes at n = 27; none is realisable, by two independent checkers (`rt.cpp`: 122,801
exact checks, 0 false alarms; FLINT nullspace over every middle assignment: 0 realisable). The run
with the filter ends empty. So, with f(25) = 15 and assuming f(29) = 17 (Turcotte, 27 Oct 2026; OPL claim 757-14; our n = 29
run is only a partial check, see the correction below), **the smallest (4,5)-set with Sidon
ratio below 4/7 has exactly 30 points**. That conclusion is Turcotte's: his journal entry of
27 Oct 2026, 10:55 UTC (commit e4954171, unmerged branch `claude/intelligent-pasteur-22z06m`) states
that no 29-point set beats 4/7 and that, with f(25) = 15, the first size not excluded is n = 30. His
n = 29 computation closes the cell (29,26,13) by his lemma L017, Theorem 1(e) (accepted by two AI
referee runs, ledger K64), and (29,27,13,3) and the other cells by computation. The 27-point
witness C27 from L016 is rechecked in `results/n27/witness27.json` (`witness27-check.txt`: h = 16). Both runs use Ma–Tang Lemma 2.4 (m_k ≤ k − 2
along the deletion chain); the run without the filter cross-checks the filter's implementation,
which applies the lemma to all subsets, not independence from the lemma. The 0.23% of level 23 that the filter removed were also run up without it; 137 reach level 27, all unrealisable by rt.cpp (12,937 exact checks, 0 false alarms) and realise_fast, and all 137 are isomorphic to classes among the 562. Data and checks: `results/n27/`.

**Priority correction (6 Dec 2026).** f(25) = 15 and f(29) = 17 were computed first by
H. Turcotte, on 27 Oct 2026, on an unmerged branch of his repository
(`claude/intelligent-pasteur-22z06m`: commit 9ea13d70, f(25) = 15 by computation; b923512e,
certificate L023, submitted, two AI referee runs (needs-work, accept-with-fixes), not in his ledger, one declared gap; and an unrefereed computation with its data and provenance,
`experiments/20261027-0340-induction-n28-n29-f25/` (commits 616de8aa, 9db8f29b: I11 at n = 28 and
n = 29, top cell (29,27,13,3) empty, hence f(29) = 17; no certificate)). Our earlier priority search looked only at his default branch, so v1.3–v1.5 called
these values new; they are not. The Open Problems Lab
([kyleglsn22-spec/open-problems-lab](https://github.com/kyleglsn22-spec/open-problems-lab),
`ledger/erdos-757.md`) also reported them with its own code before our runs: claim 757-12,
f(25) = 15 (commit a9633e34, 29 Nov 2026), and claims 757-13/757-14, I11 for n ≤ 28 and n = 29, 30
(commits 7cd37ba9, 5a622e36, 29–30 Nov 2026), which gives f(29) = 17. What this repository adds for
n = 25 is a third, independent computation by a different search. For n = 29 it is only a partial
independent check, not a proof, until a clean rerun exists: the level-27 blocks of the lost build
were taken over unread on resume (`maxchain.cpp:255`), and `read_level` has no record count. What is
released for n = 29 is the top level, the level log and sha256 of levels 23–29; levels 1–26 (and the
level-27 blocks other than block 0) came from a build whose source was not kept, and a clean rerun
with the committed code is planned. At n = 25 his six top classes are, up to isomorphism,
exactly our six classes that respect e(S) ≤ |S| − 2 (`results/n25/l023-vs-ours.txt`; rerun:
`cd code && python3 l023_vs_n25.py ../results/n25/turcotte-L023-X.txt ../results/n25/final.txt`,
needs networkx, about 2 min).

**Priority.** The values f(16) = 10, f(18) = 11, f(20) = 12, f(22) = 13 and f(23) = 14 (hence
"no set below 4/7 on fewer than 25 points"), and the fact that every extremal 14-point set has
12 progressions, were first proved by H. Turcotte in
[hturcotte1/Erdos-757](https://github.com/hturcotte1/Erdos-757) (certificates dated 17 and
20 Oct 2026). We found that work after our own runs. This repository is an independent
verification by a different method (degree-ordered deletion chains + exact rank test, versus
Turcotte's 11τ ≤ 3n + 2m window-cell induction). J. Clark gives a short human-checkable proof
of f(18), f(20), f(22) (doi:10.5281/zenodo.24571312). f(25) = 15 and f(29) = 17: see the correction above. The 9 hypergraph types at n = 14
are also Turcotte's: his L014 (C5(c), submitted 18 Oct 2026) records that the 2,910 census sets
occupy exactly 9 of the 11 classes of cell(14,12,6,4), conditional on the completeness of census
L004; our enumeration gives the same 9 types without relying on the census
(`results/n14-types-vs-turcotte.txt`). (The 4 Dec 2026 search that found "no earlier statement of f(25)" missed Turcotte's unmerged branch.)

## Results

1. **(Independent check of Turcotte's result.) No (4,5)-set has (n, h) with n = 16, h ≤ 9; n = 18, h ≤ 10; n = 20, h ≤ 11;
   n = 22, h ≤ 12; or n = 23, h ≤ 13.** Here h is the size of the largest Sidon subset.
   By Henning–Yeo these are the only shapes with n ≤ 24 that could beat 4/7, so **every
   (4,5)-set with h/n < 4/7 has at least 25 points.** n = 16, 18, 20 are Henning–Yeo-free;
   n = 22, 23 use it (m range and degree cap). n = 23 leaves 86,094 hypergraph classes, none
   realisable (`results/n18-23/`).
2. **f(25) = 15 (computed first by Turcotte, L023, and by the Open Problems Lab, claim 757-12; ours is a third computation, with data).** The max-degree chain `maxchain 25 21 23 11 6` (τ = 11, Henning–Yeo
   m ∈ [21, 23], cap Δ ≤ 6) leaves 4,568 classes at n = 25 (13 with m = 22, 4,555 with m = 23).
   None is realisable: the rank test (`code/n23/rt.cpp`, 1,440,012 exact checks, 0 modular false
   alarms); 4,562 of them also contain a set S spanning ≥ |S| − 1 edges. Cross-checks: the whole
   chain was run twice with the same extension step (builds b4679d2/53baa39/5ad108c and 1f61ada of the working repository, sources in `code/history/`) on different machines with different work splits, with
   the same class count and (m,τ) histogram at every level (second run's hashes in `r25.sha`); an independent generator (`code/indep23`) reproduces the
   last step 24 → 25 exactly; the exhaustive FLINT test agrees on 19 special and 300 random classes.
   Upper bound: an explicit 25-point (4,5)-set with h = 15 (`results/n25/witness25.json`,
   `python3 results/n25/witness_check.py`). About 8 hours on rented 64- and 78-thread machines.
3. **Classification at n = 14.** Every 14-point (4,5)-set with h = 8 has exactly 12
   three-term progressions (also proved by Turcotte, L007). Its progression hypergraph is one of 9 isomorphism types (also recorded by Turcotte, L014 C5(c)),
   and each type is realised by an integer set (listed in `results/RESULTS.md`).
4. **f(29) = 17 (computed by Turcotte's 27 Oct computation and OPL claim 757-14; ours is a partial check pending a clean rerun).** `maxchain 29 26 27 13 5` (τ = 13, Henning–Yeo m ∈ [26, 27], cap Δ ≤ 5)
   leaves 172 classes at n = 29, all with m = 27. None is realisable: `rt.cpp` (27,492 exact
   checks, 0 false alarms) and, independently, the exhaustive FLINT test on all 172 classes
   (0 of 140,090,802 middle assignments). The independent generator reproduces the last step
   28 → 29 exactly. Upper bound: Gill's 30-point set minus one point, h = 17 (`results/n29/witness29.json`). About 32 hours on a rented 80-thread
   machine (`results/n29/RESULTS.md`).
5. **(Independent check of Turcotte's f(27) = 16.)** `maxchain 27 23 25 12 6` (τ = 12,
   Henning–Yeo m ∈ [23, 25], cap Δ ≤ 6). Without the max-flow sparse filter from level 24 on: 12,242,193 /
   4,618,019 / 118,367 / 562 classes at k = 24..27 (the 47,807 level-23 classes the filter removed,
   run up separately, add 137 classes at k = 27, all isomorphic to ones among the 562) (m = 24: 4, m = 25: 558); none realisable by
   `rt.cpp` (562/562, 122,801 exact checks, 0 false alarms) and by the FLINT test (0 realisable,
   0 disagreements). With the filter the run ends with 0 classes (10 before the filter, all
   non-sparse and non-realisable; the independent generator reproduces the count 10). About 6 h
   for levels 24–27 on a rented 80-thread machine (`results/n27/RESULTS.md`). Levels 1–23 were computed once (no log or
   level hash kept beyond a prefix of level 23), and no second code checked any level of the unfiltered run.
6. A 14-point set with h = 8 that differs from Ma–Tang's set:
   `0 323 416 468 509 517 537 557 566 575 613 646 717 1018`.

**Erratum (v1.1).** `chain.cpp`/`maxchain.cpp` before v1.1 stored at most 18 edges per
hypergraph. Runs with m ≤ 18 (all of n ≤ 18, the v1.0 results) were unaffected; an
internal n = 23 run had wrongly reported 0 classes. Fixed in v1.1 (`MAXE = 32` + guard),
n = 20 and 22 reproduced. Reviews: `docs/reviews/`.

## Method in one paragraph

For a (4,5)-set, h equals the independence number of its 3-AP hypergraph H (Ma–Tang,
Lemma 2.3). H is linear and F7-free (F7 = AG(2,3) minus two points), and every point is
the middle of at most one progression, so m ≤ n − 2. Henning and Yeo (Graphs and
Combinatorics 37, 2021) show 17τ ≤ 5n + 3m, which leaves the five shapes above. We
enumerate linear 3-graphs up to isomorphism with nauty, adding one vertex of degree ≤ 2
per level. This is complete because 3m ≤ 3(n − 2) < 3n. Hereditary filters prune the
search. Each surviving (hypergraph, middle assignment) is tested for realisability by a
rank criterion, and integer sets are scored with the EinsteinArena verifier. Full
details: `results/RESULTS.md`, `docs/method-notes.md`.

## Controls

- The search re-finds the AP hypergraphs of both known 14-point sets with h = 8.
- An independent edge-by-edge generator (`code/brute.cpp`) agrees with the chain on
  four smaller families.
- The rank test reproduces known cases (F7 0/54, Fano 0/24, Pasch 24/30 realisable).
- The SAT set (result 6) and the EinsteinArena thread-280 set are of types 6 and 8 of the n = 14
  table (`code/controls14_types.py`, output `results/n14-controls-types.txt`).
- The builds of both n = 25 runs are in `code/history/` (with a note on what differs between them).
- n = 18..23 use the max-degree chain (`code/maxchain.cpp`, `code/n23/maxresume.cpp` for the
  last n = 23 step); every `brute.cpp` class appears in the max-chain level on six families up to
  (13 points, 11 edges); the chain levels are supersets (`results/maxchain-vs-brute.txt`). n = 23 realisability: `code/n23/rt.cpp` (DFS over middle
  assignments, mod-p screening, every prune confirmed exactly), cross-checked against an
  exhaustive enumeration on 200 random classes (`code/n23/realise_fast.py`).
- Independent generator (`code/indep23/`, v1.2): no shared code with the chain (own
  canonical form, no nauty). Reproduces every level of the n = 14..22 runs, levels 1..20
  of n = 23, and from the stored levels 21 and 22 it reproduces level 22 (4,204,760
  classes) and level 23 (86,094 classes) exactly. Step 20 → 21 was not repeated.
  Logs: `results/indep23/`.

## Reproduce

```bash
brew install nauty
c++ -O3 -mcpu=native -std=c++17 -DWORDSIZE=64 -I/opt/homebrew/include \
    -o chain code/chain.cpp -L/opt/homebrew/lib -lnautyL1
./chain 16 13 14 7 out16 6                       # about 5 min on 6 cores (Apple M5)
python3 code/fetch_verifier.py                   # the platform's public verifier
uv run --with numpy --with sympy python code/realise.py out16/final.txt
```

n = 18..23 (max-degree chain; arguments `N MMIN MMAX TAU DCAP OUTDIR [P]`, see the
header comment of `code/maxchain.cpp` and the logs in `results/n18-23/` for the exact runs):

```bash
c++ -O3 -mcpu=native -std=c++20 -DWORDSIZE=64 -I/opt/homebrew/include \
    -o maxchain code/maxchain.cpp -L/opt/homebrew/lib -lnautyL1
c++ -O3 -std=c++17 -o rt code/n23/rt.cpp
gunzip -k results/n18-23/n23-level23-classes.txt.gz
./rt results/n18-23/n23-level23-classes.txt > rt-n23.txt   # ~5 min on 4 cores
```


## History (superseded release notes)

*Retracted (v1.4 text, 2026-12-05):* v1.4 claimed that f(29) = 17 was proved here: that no 29-point
(4,5)-set has h = 16 (172 hypergraph classes at the top of the chain, none realisable), hence that no
(4,5)-set with at most 26 points, or with 28 or 29 points, has Sidon ratio below 4/7. **Retracted:**
the n = 29 run is only a partial check (levels 1–26 came from a build whose source was not kept, and
a clean rerun is pending); f(29) = 17 rests on Turcotte's 27 Oct 2026 computation and OPL claim
757-14, both unrefereed. See the priority correction above. Data: `results/n29/`.

*Historical (v1.3 text; superseded by the priority correction above and by Turcotte's L016 for n = 27):* ~~v1.3, 2026-12-04: f(25) = 15 (new).~~ No 25-point (4,5)-set has h = 14, so none has Sidon ratio
below 4/7. With Henning–Yeo for n = 26, 28, no (4,5)-set with at most 26 points, or with 28 points,
goes below 4/7. If Turcotte's f(27) = 16 (certificate L016, not independently reproduced) holds,
every set below 4/7 has at least 29 points, and only n = 29 is open below the 30-point sets.
Data and checks: `results/n25/`.

## Paper and links

- Write-up: `paper/main.pdf` (source `paper/main.tex`), archived as preprint version 6 (13 Dec 2026):
  [doi:10.5281/zenodo.25139833](https://doi.org/10.5281/zenodo.25139833) (concept DOI 10.5281/zenodo.24822088).
  v5/v6 add the current bounds (8/15 <= c <= 5/9; 7/13 announced by R. Iqbal, replayed in v1.7.0); v6 corrects v5's
  sentence on Iqbal's proof, which covers 13 tau <= 3n+3m+c only on graphs with no 3-regular subgraph (J13 on the whole
  class remains open). The results are those of v4 ([doi:10.5281/zenodo.24901878](https://doi.org/10.5281/zenodo.24901878)).
  Versions 1-3 predate the priority correction (they present f(25) = 15 and f(29) = 17 as new, n = 29 as proved and
  the 30-point statement as unconditional) and are superseded.
- On Hexagon: [hexagon:2612.01492v1](https://hexagonmath.org/2612.01492v1) (text of Zenodo v4). A v2 with the text of
  Zenodo v6 will follow (a first v2 package carried v5's inaccurate sentence and was canceled in moderation).
- Tao's page for the constant: https://teorth.github.io/optimizationproblems/constants/5b.html
- Next step, in progress: [`j13/`](j13/README.md), conjecture J13 (13 tau <= 3n + 3m + c on linear F7-free
  3-graphs), which would give C_5b >= 7/13; 18 tight graphs with a verifier, announced non-existence results.

## How this was made

The search was designed and run with AI agents (Claude, Anthropic) in an autoresearch
setup, with human direction and review. Every number comes from logs and data in `results/`,
except those listed in the paper's "Computation and reproducibility" paragraph (run-note numbers,
n = 27 levels 1–23, the n = 20 split control, wall times).

<!-- related-works:start -->
## Related works

- No 16-point (4,5)-set with Sidon number 9 and the fourteen-point classification (v1.0.0) (release) — [DOI 10.5281/zenodo.23494597](https://doi.org/10.5281/zenodo.23494597) · [GitHub](https://github.com/fortunto2/erdos-757-sidon45/releases/tag/v1.0.0)
- Independent checks through 24 points (v1.1.0) (release) — [GitHub](https://github.com/fortunto2/erdos-757-sidon45/releases/tag/v1.1.0)
- Independent generation of the final levels at 23 points (v1.2.0) (release) — [GitHub](https://github.com/fortunto2/erdos-757-sidon45/releases/tag/v1.2.0)
- Independent computation of f(25) = 15 (v1.3.0) (release) — [DOI 10.5281/zenodo.24819086](https://doi.org/10.5281/zenodo.24819086) · [GitHub](https://github.com/fortunto2/erdos-757-sidon45/releases/tag/v1.3.0)
- Partial check at n = 29, with credit corrected in v1.5.1 (v1.4.0) (release) — [DOI 10.5281/zenodo.24867218](https://doi.org/10.5281/zenodo.24867218) · [GitHub](https://github.com/fortunto2/erdos-757-sidon45/releases/tag/v1.4.0)
- Independent computation of f(27) = 16 (v1.5.0) (release) — [GitHub](https://github.com/fortunto2/erdos-757-sidon45/releases/tag/v1.5.0)
- 5b: Erdős #757 at small n: f(25) = 15 and f(27) = 16 (verification) — [GitHub](https://github.com/fortunto2/discovery-lab-results/tree/main/results/5b-erdos757-small-n)
- Discovery Lab: verified results (tool) — [GitHub](https://github.com/fortunto2/discovery-lab-results)
- Erdős #757: Sidon subsets of (4,5)-sets and independent proof checks (software) — [DOI 10.5281/zenodo.23494596](https://doi.org/10.5281/zenodo.23494596) · [GitHub](https://github.com/fortunto2/erdos-757-sidon45)
- Six independent replays of recent machine-assisted bounds: Erdős #757, diagonal Ramsey and Romanoff’s constant (note) — [DOI 10.5281/zenodo.25156945](https://doi.org/10.5281/zenodo.25156945)
- Connected sparse linear F7-free 3-graphs on at most 13 vertices with transversal numbers (dataset) — [DOI 10.5281/zenodo.25184124](https://doi.org/10.5281/zenodo.25184124)
- J13 conjecture, eighteen tight examples and verifier (v1.6.0) (release) — [GitHub](https://github.com/fortunto2/erdos-757-sidon45/releases/tag/v1.6.0)
- Replay of Iqbal’s Lean proof of 7/13 (v1.7.0) (release) — [GitHub](https://github.com/fortunto2/erdos-757-sidon45/releases/tag/v1.7.0)
- Replay of Ouahchi’s Lean proof of 8/15 (v1.8.0) (release) — [GitHub](https://github.com/fortunto2/erdos-757-sidon45/releases/tag/v1.8.0)
- Replay of Iqbal’s diagonal Ramsey certificate (v1.9.0) (release) — [GitHub](https://github.com/fortunto2/erdos-757-sidon45/releases/tag/v1.9.0)
- Small (4,5)-sets with few Sidon elements: an independent computer-assisted verification for n ≤ 27 and a partial check at n = 29 (Erdős Problem #757) (paper) — [DOI 10.5281/zenodo.25139833](https://doi.org/10.5281/zenodo.25139833) · [Hexagon 2612.01492](https://hexagonmath.org/abs/2612.01492)
- 5b: independent replay of R. Iqbal's Lean proof of C_5b ≥ 7/13 (verification) — [GitHub](https://github.com/fortunto2/discovery-lab-results/tree/main/results/5b-verify-iqbal-7-13)
- 5b: independent replay of A. Ouahchi's Lean proof of C_5b ≥ 8/15 (verification) — [GitHub](https://github.com/fortunto2/discovery-lab-results/tree/main/results/5b-verify-ouahchi-8-15)
- 17a: independent replay of R. Iqbal's diagonal Ramsey bound C₁₇ ≤ 3.7589 (verification) — [GitHub](https://github.com/fortunto2/discovery-lab-results/tree/main/results/17a-verify-iqbal-ramsey)
<!-- related-works:end -->

## Citation

See `CITATION.cff`. Data and results are licensed CC BY 4.0, code MIT.
