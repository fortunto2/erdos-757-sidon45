# Referee report, round 2 (hostile, fresh reader), 6 Dec 2026

Scope: `paper/main.pdf` / `paper/main.tex` at commit 0a34b5d, `results/`, `code/`, public sources.
Written before reading `docs/reviews/paper-review-round1.md` and `docs/paper-polish-report.md`;
the check of the round-1 fixes is a separate section at the end.

## What was recomputed here (not taken from `docs/number-trace.md`)

- Henning–Yeo shape table for all n ≤ 30 (script): shapes (16,9) m 13–14, (18,10) m 16, (20,11) m 18,
  (22,12) m 20, (23,13) m 19–21, (25,14) m 21–23, (27,15) m 23–25, (29,16) m 26–27; caps 4/5, 4, 4, 4,
  4/5/6, 4/5/6, 4/5/6, 4/5. No shape at n ≤ 15, 17, 19, 21, 24, 26, 28. Matches Sections 1–2 and 4.
- Table 5: all nine sets have 14 distinct points, are (4,5)-sets (all 4-subsets), have 12 progressions
  and h = 8 (exact search); the nine progression hypergraphs are pairwise non-isomorphic (networkx).
  The SAT set is type 6, the EA280 set is type 8.
- n = 25 witness A14 ∪ (10^9 + 7919 B): 25 points, (4,5)-set, 19 progressions, h = 15; h(B) = 7.
- Logs vs tables: Tables 1–4 and every level count in the n = 16, 18, 20, 22, 23 text match
  `results/` (n25.log + n25b.log and r25.log identical per level; levels-n29.txt; n27/summary.txt;
  n18-23/*.txt). 4,568 = 13 + 4,555; 86,094 = 152 + 85,942; 21,103,847 − 47,807 = 21,056,040.
- Sums: rt-n23 column 3 = 61,863,808 (86,094 U, 0 R); sample200 = 11,838,299; rf-special 19 rows
  = 2,590,904; rf-sample300 = 25,399,141; rf29 172 rows = 140,090,802, 0 realisable; n27 final.txt
  4 × m24 + 558 × m25, all τ 12; n29 final.txt 172 × (27,13); middle-assignment counts for n = 16, 18.
- Bareiss/Hadamard bounds: 2·6^24 ≈ 9.5e18 < 2^64; 2·6^28 ≈ 1.2e22 < 2^127.
- Code read against Section 3: `build_windows` (window DP), `extend_max` (d ≥ Δ(parent), d ≤ cap,
  touched degree ≤ d, τ rule via all minimum transversals), `has_f7` (centre + two disjoint transversal
  edges = exactly F7 as a subhypergraph), `has_sdr`, `hit`/`mt_rec`, NP part split, interleaved and
  split/merge block indexing, worker exit and missing-shard aborts. I found no gap between the code
  and the completeness argument. The window lists printed in n25.log and n29d.log agree with a hand
  recomputation of the DP.
- New cross-check: Turcotte's six classes X_0..X_5 of cell(25,23,11,4) (certificate L023, unmerged
  branch, 27 Oct 2026) are, up to isomorphism, exactly the 6 classes of `results/n25/final.txt` with
  max e(S) − |S| = −2 (bijection X0↔3, X1↔4, X2↔2, X3↔5, X4↔1, X5↔0 in file order of those six).

The proofs as written are complete in my reading: the reduction uses Ma–Tang Lemmas 2.3, 2.4, 2.5,
5.2 and Thm 5.3 exactly as numbered in arXiv:2602.23282v2; Thm 5.3 has no hypothesis beyond linear,
3-uniform, F7-free; the degree cap 3d ≤ s + 12 is correct; both deletion chains are complete; the
realisability criterion is correct in both directions; upper bounds are explicit sets (n = 25, 27) or
deletion from a 30-point set (n = 29). The failures are credit and provenance.

## Findings

SEVERITY | where | what is wrong | exact fix
---|---|---|---
BLOCKER | main.tex 34–36 (abstract), 101–103, 111, 146–148; PDF p.1–3 | "settles the two sizes below 30 that were still open", "The new result of this paper settles it", "the only other size below 30 that was open", "The new results of this paper are Theorems 3 and 4". Turcotte's public repository already has both values by computation: unmerged branch `claude/intelligent-pasteur-22z06m`, commit 9ea13d70 (27 Oct 2026 06:35 UTC, "f(25)=15 by computation (6 classes non-realizable)"), b923512e (08:48 UTC, certificate L023 f(25) = 15, submitted, unrefereed, one declared GAP), e4954171 (10:55 UTC, "I11 at n=29 by computation, f(29)=17", journal/STATE.md, no certificate). This paper's runs are 4–5 Dec 2026. Neither value was open on 4 Dec, and no credit is given. | Delete "still open", "new" and "settles". Add to *Prior and parallel work*: "On 27 October 2026 Turcotte's public repository (unmerged branch claude/intelligent-pasteur-22z06m, commits 9ea13d70, b923512e, e4954171) recorded computer-assisted derivations of f(25) = 15 (certificate L023, submitted, unrefereed, with one declared gap) and of f(29) = 17 (journal entry, no certificate) [Tu2026c]. Theorems 3 and 4 give complete proofs, with data, by a different search." Head Theorems 3 and 4 "(computed first by Turcotte [Tu2026c])". Add [Tu2026c] to the bibliography and correct the credit in teorth PR #557, which credits only this paper.
BLOCKER | main.tex 474–475 (Discussion, PDF p.8) | "For n = 25 and n = 29 no second method in the sense of Turcotte's induction has been run" is false. Turcotte's induction was run at both sizes on 27 Oct 2026: cell(25,23,11,4) has 6 classes and none is realisable; (29,27,13,3) is empty, so I11 holds on his class C for n ≤ 29. I checked that his six classes X_0..X_5 are, up to isomorphism, exactly the 6 classes of `results/n25/final.txt` that respect (i). That is an agreement of two different methods at the top level of n = 25. At n = 29 it is consistent with all 172 of our classes violating (i). | Replace with: "Turcotte's window-cell induction, run on 27 October 2026 (unrefereed) [Tu2026c], finds at n = 25 the same six classes that respect (i), which we checked to be isomorphic one by one to ours, and at n = 29 an empty top cell. That is consistent with all 172 of our classes violating (i)." Commit the comparison script and its output to `results/n25/`. Also amend 466–467 ("agree on every size n ≤ 24 and on n = 27").
SHOULD | main.tex 477 (PDF p.8) | "every number above comes from the released code and data" is not true as written. (a) n = 29 levels 1–26 and the level-27 blocks other than block 0 were written by build maxchain7, whose source was not kept (354–358). (b) n = 27 levels 1–23 and the whole filtered run (Table 4 row 2; 21,103,847; 47,807 at 393–394) have no log in `results/n27/`, only prose in RESULTS.md. (c) The n = 18 push-down check (266–267) and "the capped run returns the same three classes" (264) exist only in `docs/reviews/maxchain-review.md`. | Rerun n = 29 levels 1–28 with `code/maxchain.cpp` at d148fd8 and compare the sha256 with `results/n29/level-sha-n29.txt` (levels 23–28). Commit the n = 27 level 1–23 and filtered-run logs, and the n = 18 checks to `results/`. Until then write "every number comes from logs in `results/`, except …" and list the exceptions.
SHOULD | main.tex 84 (PDF p.2) | "with the full enumeration data released" is not true. The repo (3.1 MB `results/`) has top levels, logs and level hashes, not the levels. The parents that the independent generator started from (n = 25 level 24, n = 29 level 28, n = 27 level 26) are not released, so no reader can rerun those checks without recomputing the chain. | Write "with the top-level class lists, logs and level hashes released", or deposit at least the parent levels of each top step on Zenodo and cite the record.
SHOULD | main.tex 346–347 (PDF p.6) | "the whole risk for Theorem 4 lies in the completeness of levels 1–28" overclaims. Theorem 4 also rests on Henning–Yeo (used as restated by Ma–Tang; the original Thm 7 is paywalled and its number is second-hand), on Ma–Tang Lemmas 2.3–2.5 and 5.2, and on the unpreserved maxchain7 build. | "the computational risk for Theorem 4 lies in the completeness of levels 1–28, computed once, mostly by a build whose source was not kept".
SHOULD | main.tex 61–62 (PDF p.1) | The paper cites Tao's page as recording "f(25) = 15 and f(29) = 17 from the data of this paper". That entry was added by the author's own PR #557 (merged 5 Dec 2026), so citing the page as corroboration is circular, and the page now omits Turcotte (see the first BLOCKER). | "records f(25) = 15 and f(29) = 17, added by our pull request #557 (5 December 2026)", and fix the credit there.
SHOULD | main.tex 314–317, 466–467 (PDF p.5, p.8) | "The chain was run twice from scratch" overstates what the double run shows. The first run was itself resumed from its own stored level 21 (`n25b.log`: "resume from level 21"). Both runs used the same source, so they guard against lost workers and nondeterminism, not logic errors. The Discussion says levels below the top were computed by one implementation only for n = 29, but the same is true of n = 25 (levels 1–24). | "run twice with the same code (the first run resumed once from its own level 21)". In the Discussion: "for n = 25 and n = 29 the levels below the top were computed by one implementation", followed by the L023 agreement from the second BLOCKER.
SHOULD | main.tex 362–364, 141 (PDF p.6) | f(29) ≤ 17 rests only on f(30) = 17 [Gi2026, Ch2026], and neither of those is refereed (Choi says it has had no peer review). No explicit 29-point set is given, unlike n = 25 (explicit set, checked) and n = 27. | Give the 29-point set: Gill's set minus one point, its h = 17 checked on all 4-subsets with an exact Sidon search. Commit it as `results/n29/witness29.json`.
NIT | main.tex 79 (PDF p.2) | "Gill gave a 30-point set with h = 17, so f(30) = 17": the lower bound f(30) ≥ 17 is Henning–Yeo, as Gill says. | "so, with the Henning–Yeo bound, f(30) = 17".
NIT | main.tex 171–175 (PDF p.3) | "[HY2021, Thm 7]": the theorem number is second-hand (Ma–Tang, EA280); Clark cites "Theorem 6" of the same paper; the Springer abstract states the bound for 3-uniform F7-free hypergraphs. | Check the number against the journal version, or cite only "[MT26, Thm 5.3], from [HY21]".
NIT | main.tex 291–292, 326–327 (PDF p.5–6) | "Here τ = 11" / "τ = 13": the theorem covers h ≤ 14 (τ ≥ 11), and the reason τ ≥ 12 (resp. τ ≥ 14) needs no run is not stated. | Add "(τ ≥ 12 would need m ≥ 27 > 23)" and "(τ ≥ 14 would need m ≥ 31 > 27)".
NIT | main.tex 218 (PDF p.4) | "3m_k ≤ dk" reads as d_k or as d·k. | Write $3m_k\le d_k\,k$.
NIT | main.tex 229–231 (PDF p.4) | "x_a + x_c − 2x_b (non-edges)" does not say that all three choices of middle are tested for each non-edge triple. | "for every triple {a,b,c} that is not an edge and each choice of middle b".
NIT | main.tex 362–363 (PDF p.6) | "about 32 hours of wall time": `levels-n29.txt` has no timings, and n29d/n29e cover only the resumed parts, so the figure is only in RESULTS.md. | Cite RESULTS.md or drop the figure.
NIT | bibliography [SK2026], [OPL26], [Ou2026] | Author names cannot be confirmed from the cited commits. The afa2e10 commit author is "Jeetu SK", not "S. Suresh Kannan". The GitHub account kyleglsn22-spec has no display name, so "C. Gilson" is unconfirmed. The 1 Dec Ouahchi commit is a file rename, and the Lean commit c7e4f678 was not located. | Take the names from teorth's references or the repositories' own author files, and cite the commit that contains the claimed proof.

**Count: BLOCKER 2, SHOULD 6, NIT 6. Verdict: FAIL.**

Both BLOCKERs are about credit and a false statement on what others have run. The mathematics and the numbers held up: every number I recomputed matches.

## Strongest argument that a main theorem is unproven (f(29) = 17)

Theorem 4's lower bound depends on levels 1–28 of a single enumeration. Levels 1–26 and most of level 27
were produced by build maxchain7, whose source was not kept and whose binary was never hashed. No level
below 29 was regenerated by a second implementation, or even rerun with the committed code, and the level
files are not released. The three top-level kills (rank test, exhaustive SDRs, max-closure) say nothing
about classes that were never generated. One parent dropped below level 29 would leave the theorem
silently unproven. That could come from a lost worker in an unlogged build, a stale checkpoint block
reused across three stop/resume/split cycles, or a filter bug in the lost build. The only outside support
is Turcotte's unrefereed 27 Oct "by computation" line, which has no certificate. At n = 25, by contrast,
his six classes coincide with ours.

## After reading round 1 and the polish report: do the fixes hold?

Read only after everything above was written.

- **Held (checked in main.tex at 0a34b5d):**
  - "first posted" changed to "posted independently" (182–183).
  - The 332,157 control was replaced by 2,474,852 with `results/maxchain-vs-brute.txt`. I re-summed the six families.
  - The Henning–Yeo statement and the F7 remark are now in the text (171–175).
  - The τ rule is stated correctly (219–222).
  - The proof dependencies were moved out of Theorem 1 (93–95).
  - The text now says "AI-agent referee runs".
  - Theorem 7 credits L007 in its header.
  - The L004 caveat is in (72).
  - f(26) = 15 was removed.
  - The max-closure kills for n = 16, 25, 27, 29 now have data files (checked).
  - "byte-identical" became "same class count and histogram"; the logs agree.
  - The independent generator is now described as "the same chain".
  - Erdős–Sós is confirmed on erdosproblems.com.
  - n ≤ 27 for I11 is fixed.
- **Partly held:** the n = 29 build provenance (round-1 SHOULD) is now disclosed. The fix asked for a sha of
  each build, and that does not exist: the maxchain7 source is lost. Disclosure is not verification, so
  it is my first SHOULD (rerun levels 1–28 with d148fd8 and compare the stored level hashes).
- **Failed:** round 1 ("no f(25) or f(29) anywhere") and the polish report's priority search ("no
  statement of f(25)=15 or f(29)=17 by anyone else before … 4 Dec") both looked only at Turcotte's
  `main`. His unmerged branch `claude/intelligent-pasteur-22z06m` has f(25) = 15 (L023, 27 Oct) and
  f(29) = 17 (journal, 27 Oct). That is both of my BLOCKERs. The lesson for the next priority search:
  list every branch of each competing repository (`gh api repos/<o>/<r>/branches`), not only the
  default one.
