# Paper polish report (6 Dec 2026)

Scope: `paper/main.tex` → `paper/main.pdf` (8 pages, tectonic, zero warnings, no undefined
references). Number trace: `docs/number-trace.md`. No release, Zenodo version, arXiv
submission, PR, post or email was made.

## What changed in the paper

**Priority and credit**
- Title now names both kinds of result: "f(25)=15 and f(29)=17, with independent
  verifications for n ≤ 24 and n = 27".
- Abstract: Turcotte credited for n ≤ 23 and for f(27)=16; "the first size left open … and
  also the last one" replaced by "the two sizes below 30 that were still open"; the 30-point
  conclusion now reads "with Turcotte's f(27)=16, which we also verify independently".
- New paragraph in "Prior and parallel work": the overall approach (Ma–Tang reduction +
  Henning–Yeo + exhaustive search of the remaining hypergraphs + exact realisability) is
  Turcotte's and he applied it first; what differs is the search (deletion chains vs
  window-cell induction) and its implementation.
- Theorem 1 now carries "(Turcotte [Tu2026])", like Theorem 5 and Corollary 2; Corollary 6
  carries "(with Turcotte and Gill)".
- Removed the claim that the 9 hypergraph types at n = 14 are "to our knowledge, new". New
  check (see below) shows Turcotte's 2,910 sets fall into exactly the same 9 types, so the
  classification is derivable from his data. The only results presented as new are
  Theorems 3 and 4 (f(25)=15, f(29)=17).
- "We reproduce it with the same method" (ambiguous) → "We verify it independently, with the
  method we use for n = 25 and n = 29"; "unrelated method" → "different search".
- Discussion rewritten: two methods agree on n ≤ 24 and n = 27; f(25) and f(29) rest on one
  method each, and for n = 29 the levels below the last were computed once.

**Proof gaps closed**
- Fact (i) said every subset S spans at most |S| − 2 progressions; false for |S| = 1. Now
  "every S with |S| ≥ 2".
- Realisability criterion (Section 3.3) now states its hypotheses (linear 3-graph, injective
  middle map) and says why the three form families capture the (4,5) condition exactly.

**Tao page and [S2026c]**
- The sentence about Tao's page was stale (it said the page reports only a heuristic search).
  It now says the page credits the n ≤ 24 exclusions to Turcotte and records f(25), f(29) from
  this paper's data, and that the independent f(27)=16 check is proposed as [S2026c]
  (teorth/optimizationproblems PR #570, opened 6 Dec 2026, open).
- The bibliography switched to alphabetic labels in the style of Tao's page ([Tu2026],
  [Tu2026b], [Gi2026], …) so that [S2026c] reads naturally.

**References** (all 18 checked against Crossref, arXiv, Zenodo API, GitHub API, the sites
themselves; no entry removed)
- DOIs added: GL95 (10.1006/jctb.1995.1028), HY21 (10.1007/s00373-021-02285-x), nauty
  (10.1016/j.jsc.2013.09.003). MT26 pinned to v2.
- New: [Bl] erdosproblems.com/757, the source for "Erdős and Sós proved c ≥ 1/2" (the paper
  had "observed", uncited). New: [S2026c].
- SK26: "S. Suresh Kannan" was copied from a secondary list and is not verifiable → "J. SK
  (GitHub JeetuSK0808)", commit date 23 Oct 2026. OPL26: name kept as C. Gilson (Tao's page)
  with the GitHub handle, commit date 29 Nov 2026 added. Tao5b: "T. Tao et al." → "T. Tao and
  contributors" (crowdsourced repository, no suggested citation). Clark: version 3. Choi:
  Zenodo type "report". Ouahchi: Lean repository and commit c7e4f678 added; the Palomar id is
  verifiable through its registry API.
- Checked and unchanged: Er97 (erdosproblems.com cites the same paper as the source), EPAD,
  EA280, Tu26 (commit 979a093, 20 Oct; L007–L011 dated 17 Oct, L014 20 Oct, three referee
  ACCEPTs each; I11 proved on class C for n ≤ 26 by L013; f(26)=15 listed there as derived),
  Tu27 (PR #7 merged 21 Oct; three referee reviews in the ledger; witness
  A_base ∪ (10^9 + 7919·(A_base \ {1056})), the separated-union template we cite), Gill.
- Priority search (GitHub, Zenodo, OpenAlex, arXiv): no statement of f(25)=15 or f(29)=17 by
  anyone else before our v1.3.0 (4 Dec) and v1.4.0 (5 Dec). Turcotte's own PR #7 says that for
  n ≤ 30 a record is "not excluded only at 25, 29, 30". His repo has n = 25 SAT runs of 14 Oct
  with status UNKNOWN, which settle nothing.

**Small fixes**: fixed date instead of `\today`; float placement; ragged bibliography (the
underfull boxes are gone); grammar in the proof of Corollary 6.

## New checks run today (files in the repo)

| Check | Result | Files |
|---|---|---|
| Turcotte's 2,910 extremal 14-point sets vs our 9 types | all have 12 APs; exactly 9 types, one per row of Table 5, 141–569 sets each | `code/types14_vs_turcotte.py`, `results/n14-types-vs-turcotte.txt` |
| n = 14 HY-free run + rank test (rerun on the laptop) | 61 classes, 9 realisable, each isomorphic to one of the 9 types | `results/n14-hyfree-rt.txt` |
| n = 25 dense-subset count with code sharing nothing with the chain or rt | 4,562 of 4,568 classes (all 13 with m = 22) have S with e(S) ≥ \|S\| − 1; 6 without; known-answer on Fano, Fano−line, Pasch, one edge first | `code/dense_check.py`, `results/n25/dense-check.txt` |
| Henning–Yeo shape table and degree caps for all n ≤ 29 | matches every value in the paper | script in `docs/number-trace.md` |
| SDR sums (n = 23, 25, 29), DFS node sum (n = 23) | 11,838,299; 2,590,904; 25,399,141; 140,090,802; 61,863,808, all match | `docs/number-trace.md` |

The paper sentence "checked by direct counting with separate code" (n = 25) had no data file
behind it; it now points to the max-closure check above.

## Reviewer

**Not run. Blocked by the weekly limit**: the harness hook refuses Opus subagents at 93% of the
weekly limit ("no Opus subagents or workflows until it resets") and offers only sonnet or
haiku. You ruled out sonnet, and haiku is no substitute for a cold Opus read, so I did not
route around the hook. Prepared instead:

- Brief: `docs/reviews/paper-review-brief.md` (cold read, gets the PDF, `results/`, `code/`,
  the public sources; checks proofs, every number, priority, overclaims, references; output
  BLOCKER/SHOULD/NIT per line, plus the strongest argument that f(25) or f(29) is false).
- One command, from the repo root, after the limit resets:
  `claude -p --model opus "$(cat docs/reviews/paper-review-brief.md)"`
  It writes `docs/reviews/paper-review-round1.md`; then a session fixes the BLOCKERs and runs
  a fresh round until zero.

What I did in its place (not a substitute for a separate reviewer: same agent that edited the
text): a full adversarial read of the built PDF and of every number against the data. Found
and fixed: the |S| = 1 gap in fact (i), the unstated hypotheses of the realisability
criterion, the unsupported "separate code" sentence, the "new" claim on the 9 types, the
missing attribution on Theorem 1, the stale Tao-page sentence, the uncited Erdős–Sós bound.
Rejected: none (no external findings to reject yet).

## What blocks arXiv

- **Opus review** above (your own requirement).
- **Endorsement for math.CO.** The author has no arXiv papers (arXiv API author search: 0;
  known answer for the same query form, Q. Tang: 73), so a first submission to math.CO
  needs an endorser. Natural choices: J. Ma or Q. Tang (arXiv:2602.23282, math.CO, the reduction
  this paper is built on). Start the submission to get the endorsement code, then one short email
  with the PDF. Not drafted or sent.
- **Category**: math.CO primary; optional cross-list cs.DM. **Licence**: CC BY 4.0 (matches the
  data licence). **Comments field**: "8 pages, 5 tables; code and data: doi:10.5281/zenodo.23494596".
  **Metadata**: name as on the paper, ORCID 0009-0002-1620-1897 linked to the arXiv account.
- **Neighbour check (skill rule)**: send the draft to H. Turcotte before arXiv, since the paper
  describes his work and its dates in detail, and wait a few days for corrections. Not sent.
- **Code/data version**: these paper changes and the new checks are on `main` only; the latest
  Zenodo archive (v1.5.0) does not contain them. A v1.5.1 release would make the cited DOI
  carry them. Not made.

## Remaining risks

- **Ma–Tang lemma numbers** (2.3, 2.4, 2.5, 5.2) are not re-checked against the v2 PDF in this
  pass; a renumbering between v1 and v2 would make four citations point to the wrong lemma.
- **Single-run parts**: for n = 29 every level below 29 was computed once (only the last step
  was reproduced by the independent generator); for n = 27 levels up to 23 were computed once;
  for n = 23 the step 20 → 21 has no independent repetition. The paper says each of these.
- **Controls resting on review notes only**: 332,157 brute-force classes (six max-chain
  families), "five extra classes violate (i)" at n = 16, the n = 18 push-down check, and the
  filtered n = 27 run's raw log. None carries a theorem; listed in `docs/number-trace.md`.
- **Names of people known only by handle**: "J. SK", "C. Gilson" (from Tao's page), EVO-harishsg
  (an AI agent). Turcotte's first name is only inferred from the GitHub user name, so the paper
  keeps "H. Turcotte".
- **Henning–Yeo hypothesis**: the abstract (via the SDU portal) states the bound for 3-uniform
  hypergraphs without AG(2,3) minus two points; linearity comes from the title and Theorem 7 as
  quoted in EA280. The full text was not read in this pass (Turcotte's repo notes it was not
  obtainable for them either).
- The PDF shows the author's business email (as in earlier versions).

## Round 1 fixes (6 Dec 2026)

Review: `docs/reviews/paper-review-round1.md` (BLOCKER 2, SHOULD 13, NIT 6). All addressed; none
rejected. New data: four files, all cheap reruns on this Mac (longest 9 min of CPU).

| Finding | Fixed how |
|---|---|
| BLOCKER, "shape table first posted by EVO-harishsg" | "first" dropped. The table is now said to be immediate from Ma–Tang Thm 5.3, Turcotte's L008–L011 (17 Oct) are named as excluding exactly n = 16, 18, 20, 22, and EA280 is "also posted independently". |
| BLOCKER, 332,157 control without a file | Rerun: `results/maxchain-vs-brute.txt`, six families (10,8,4) … (13,11,5) with the trivial cap, 2,474,852 generator classes, missing 0. The old number turned out to be the (13,11,τ≥5) family alone (332,157 again today). Paper gives the total and the file; it also says the generator shares the canonical form and filter primitives with the chain. |
| SHOULD, Henning–Yeo statement | Stated as [HY21, Thm 7] via [MT26, Thm 5.3], with hypotheses (linear, no F7 subhypergraph), the remark that it applies to every subhypergraph, and F7: 51 > 50. |
| SHOULD, τ rule in §3.2 | Rewritten against the child's bound τN − (N − k), with the parent = bound − 1 case and the reason. Matches `extend_max`. |
| SHOULD, Theorem 1 credits our dependencies to Turcotte | Dependency sentences moved out of the theorem into "Our proof of …; Turcotte's proof has its own dependencies". |
| SHOULD, "independent referee runs" | "accepted by three AI-agent referee runs recorded in his ledger" (and "including full recomputations" for L016). |
| SHOULD, Theorem 7 header | "Theorem 7 (first part: Turcotte [Tu26], L007)". |
| SHOULD, census L004 caveat | Added "(census L004, checked there by sampling and consistency checks, not by a second enumeration)" and "Theorem 7 itself rests on our enumeration, not on that census". |
| SHOULD, f(26) = 15 not in the cited certificates | Sentence deleted; the 25-point witness proves f(25) ≤ 15. |
| SHOULD, n = 29 provenance (two binaries) | Added: which build wrote which levels (maxchain7: levels 1–26 and level-27 blocks ≠ 0; maxchain8: the rest), maxchain8's source = `code/maxchain.cpp` at d148fd8 (sha256 a0f62188…), maxchain7's source not kept, no binary hashed; 747b0db → d148fd8 touches only `main()`; block counts 1,000 and 2 × 1,000; merges abort on a missing block. Not claimed: identity of maxchain7 with any released source (no file). |
| SHOULD, 172 dense classes at n = 29 | `code/dense_check.py` now prints the max e(S) − \|S\| histogram (known answers: Fano 0, Fano−line −1, Pasch −2, edge −2). `results/n29/dense-check.txt`: 172 of 172 at 0. Paper says so, and §4/§5 now say the only link not checked by two codes for n = 29 is levels 1–28. Same for n = 27 (`results/n27/dense-check.txt`: 430 at 0, 132 at −1), added to the n = 27 paragraph. |
| SHOULD, n = 25 first-run hashes | Not recoverable (first run's level files gone; no hashes in the repo or the session index). Weakened: the two runs' logs agree on class counts and (m,τ) histograms at every level (diffed today), released hashes are the second run's, the first run's files were not kept. "byte-identical" removed from §4 and §5. |
| SHOULD, indep.cpp implements the same chain | Said in Controls and in §5: it checks the implementation, not the argument of §3.2. |
| SHOULD, n = 16 five extra classes | `results/n18-23/n16-dense-check.txt`: five classes at 0, the two min-chain ones at −1 (Fano minus a line). Paper: all seven excluded by (i) alone. |
| SHOULD, Erdős–Sós vs GL95 | erdosproblems.com/757 re-read with a browser user agent (200): "Erdős and Sós proved that c ≥ 1/2". Kept, with "[Tao] attributes a 2-colourability proof of this bound to [GL95]". |
| NIT, n = 18 log is the HY-free run | Rewritten: HY-free run (m ≤ 16, cap 9) has 41, 280, 250, 80, 3; capped run returns the same three. |
| NIT, Turcotte's inequality n ≤ 26 | "n ≤ 27 [Tu26, Tu27]". |
| NIT, other-middle forms in §3.3 | Added: they differ from x_a + x_c − 2x_b ∈ W by 3(x_b − x_a) or 3(x_b − x_c), so no separate test. (The review wrote "multiple of x_a − x_b" for both; the c-middle case is x_b − x_c.) |
| NIT, "J. SK" | "S. Suresh Kannan", as printed on the 5b page. |
| NIT, [Tu2026] scope | "census L004 and certificates L007–L014"; the README is no longer cited (f(26) sentence gone). |
| NIT, number-trace labels | Table 3 = n = 29, Table 4 = n = 27, Theorem 7 = n = 14; the 10⁹ rendering noted. |

Also: the reproducibility paragraph now says the new control files are on `main`, not yet in the
Zenodo archive. Build: tectonic, zero warnings (an overfull line in the n = 18 paragraph and one in
the reproducibility paragraph were fixed on the way).

Still open (not from this review): the Henning–Yeo full text was not read here (statement taken
from Ma–Tang Thm 5.3, as the paper now says); levels 1–28 at n = 29 have one implementation.

Round 2: `claude -p --model opus "$(cat docs/reviews/paper-review-brief.md)"` from the repo root writes `docs/reviews/paper-review-round2.md`.

## Round 2 fixes (6 Dec 2026)

Review: `docs/reviews/paper-review-round2.md` (2 BLOCKER, 6 SHOULD, 6 NIT, FAIL). All BLOCKERs and
SHOULDs fixed or turned into a stated exception; five of six NITs fixed. Priority facts re-read
through the GitHub API today (commits 9ea13d70, b923512e, e4954171 on Turcotte's unmerged branch
`claude/intelligent-pasteur-22z06m`, all 27 Oct 2026).

| Finding | What was done |
|---|---|
| BLOCKER, "settles the two sizes still open", "new results" | Every "new", "still open", "settles" about f(25), f(29) removed. Title no longer names the values: "an independent computer-assisted verification for all n ≤ 29". Abstract says Turcotte's repository records both (27 Oct). Prior-work paragraph has the review's sentence (branch, three commits, L023 unrefereed with one gap, n = 29 journal entry without certificate) plus "we learned of them only after our own runs (4–5 December)". Theorems 3 and 4 headed "(computed first by Turcotte [Tu2026c])"; Corollary 6 credits [Tu26, Tu27, Tu26c]; the contribution paragraph says all values of f(n) in Theorems 1–5 were obtained first by Turcotte. [Tu2026c] added to the bibliography. teorth credit: PR #570 (open) — not touched here. |
| BLOCKER, "no second method has been run" at n = 25, 29 | Replaced by the review's text, and the agreement was checked here: `code/l023_vs_n25.py` (networkx VF2, no nauty) → `results/n25/l023-vs-ours.txt`: X_0..X_5 are isomorphic one by one to our six classes with max e(S) − \|S\| = −2, bijection identical to the referee's. Turcotte's six classes copied with provenance to `results/n25/turcotte-L023-X.txt`. New paragraph "Comparison with L023" in §4; Discussion rewritten ("agree in outcome on every n ≤ 29 where HY allows a ratio below 4/7", n = 29 his result is a journal entry). |
| SHOULD, "every number comes from the released code and data" | (c) fixed: n = 18 capped and HY-free runs redone with `code/maxchain.cpp` at HEAD (`results/n18-23/n18-rerun-capped-vs-hyfree.txt`, both finals = committed `n18-final.txt`, same level counts); the push-down sentence was dropped. (a) and (b) not fixable today: the n = 29 rerun of levels 1–28 is ≈ 32 h on a rented 80-thread box, the n = 27 logs stayed on a destroyed rental. The sentence now reads "every number comes from logs and data in `results/`, except: …" with both listed and the wall times. |
| SHOULD, "full enumeration data released" | "top-level class lists, logs and level hashes released (the intermediate levels are not deposited)". |
| SHOULD, "whole risk for Theorem 4" | "the computational risk … computed once, mostly by a build whose source was not kept". |
| SHOULD, Tao page circular | The page sentence now says the f(25), f(29) entry was added by our own PR #557 (5 Dec) and credits only this work, and that the correction crediting Turcotte is proposed as PR #570 ([S2026c] retitled to the PR's title). |
| SHOULD, "run twice from scratch" | "run twice with the same code (the first run resumed once from its own stored level 21)" + "guards against lost workers and nondeterminism, not against a logic error shared by both runs" (`n25b.log` line 27). Discussion: one implementation below the top for both n = 25 and n = 29. |
| SHOULD, no explicit 29-point set | `results/n29/witness29.json`: Gill's 30-point set (from his ancillary verifier, rerun here: "All checks passed") minus 38,930,218; (4,5) on all 4-subsets and h = 17 by exact search (`witness29-check.txt`). Paper's upper bound now uses it. |
| NIT, f(30) = 17 needs HY | "so, with the Henning–Yeo bound, f(30) = 17". |
| NIT, [HY21, Thm 7] | Theorem number dropped: "Henning and Yeo [HY21], as stated in [MT26, Thm 5.3]". |
| NIT, τ = 11 / τ = 13 | "(τ ≥ 12 would need m ≥ 27 > 23)", "(τ ≥ 14 would need m ≥ 31 > 27)". |
| NIT, 3m_k ≤ dk | $3m_k\le d_k\,k$, and $m_{k-1}=m_k-d_k$. |
| NIT, non-edge middles | "for every triple {a,b,c} that is not an edge and each choice of middle b". |
| NIT, 32 hours | Kept, attributed to `results/n29/RESULTS.md` (run notes); the level log has no timings. |
| NIT, bibliography names | Names and commits taken from teorth's 5b references and marked "as listed in [Tao]": S. Suresh Kannan, C. Gilson, Ouahchi preprint commit c820c67 and Lean commit c7e4f67. Not verified against the repositories' own author files. |

README *(retracted in round 5: the title still read "for all n ≤ 29" and the v1.4/v1.5 paragraphs still used our n = 29 run as a proof; fixed in round 5)*: title and the "New: f(25)", "New: f(29)", "no earlier statement" lines corrected the same way (priority-correction paragraph; "byte-identical" n = 25 runs replaced by "same class count and (m,τ) histogram").

Build: tectonic, zero warnings (two overfull lines from long paths fixed with `\nolinkurl`).
Not done: n = 29 levels 1–28 rerun with d148fd8 (the review's preferred fix; prepare as a rental job),
deposit of parent levels on Zenodo, any external posting (no release, Zenodo, arXiv, PR, post or email).

Round 3: `claude -p --model opus "$(cat docs/reviews/paper-review-brief.md)"` from the repo root writes `docs/reviews/paper-review-round3.md`.

## Round 3 fixes (6 Dec 2026)

Review: `docs/reviews/paper-review-round3.md` (3 BLOCKER, 8 SHOULD, 5 NIT, FAIL). All three
BLOCKERs fixed as proposed (BLOCKER 3 by the wording option; the n = 29 rerun is not done), all
eight SHOULDs fixed, all five NITs fixed. Open Problems Lab commits read through the GitHub API
today: a9633e34 (29 Nov 15:51 UTC, claim 757-12, f(25) = 15), 7cd37ba9 (29 Nov 21:11 UTC, 757-13,
I11 for n ≤ 28), 5a622e36 (30 Nov 00:34 UTC, 757-14, I11 for n = 29, 30), 8f8a0ff8 (29 Nov, 757-5,
Lean f(20), f(22)); ledger statuses: 757-12 internal audit pending, 757-13/14 pass. L023 facts
re-read on Turcotte's branch (two referee files 10:39 and 10:50 UTC; not in `results/LEDGER.md`).

| Finding | What was done |
|---|---|
| BLOCKER, OPL credit missing | New bib entry [OPL26b] (ledger, claims 757-5/12/13/14, commits, dates, audit status). Abstract: OPL reported f(25) = 15 and I11 for n ≤ 30 (hence f(29) = 17) with its own code on 29–30 Nov. Prior work: a paragraph on OPL (engine reproduces Turcotte's 144 lists; six classes in (25,23,11); I11 n ≤ 28, n = 29, 30; Lean f(20), f(22)). Thm 3 "(computed first by Turcotte; independently [OPL26b])", Thm 4 the same "through 11τ ≤ 3n+2m at n = 29", Cor. 6 adds [OPL26b], contribution paragraph says f(25), f(29) were also obtained by OPL before our runs and ours is the third computation. PR #570 sentence: "it does not yet credit the Open Problems Lab" (the PR itself was not touched: no PR/post today). |
| BLOCKER, n = 18 "same level counts" | "same counts at k = 14, 15, 17, 18 (245 instead of 250 at k = 16)". |
| BLOCKER, "complete proofs with released data" | Abstract and prior work: "a third, independent computation with released data"; for n = 29 the abstract and §4 state what is released (top level, level log, sha256 of levels 23–29), that levels 1–26 came from a build whose source was not kept, and that a clean rerun with the committed code is planned. |
| SHOULD, Discussion n = 29 sentence | Review's text: computed once by a partly uncommitted build; agrees with two unrefereed computations of the other method (Turcotte 27 Oct, OPL 757-14 30 Nov), neither a published certificate. |
| SHOULD, "two independent methods" | "Three computations by two methods (Turcotte's and OPL's window-cell inductions, and our deletion chains) agree …", with which source covers which n. |
| SHOULD, L023 "unrefereed" | Prior work, Discussion and [Tu2026c]: two AI referee runs the same day (needs-work, accept-with-fixes), not in his ledger, declared gap = five Δ = 3 cell lists computed once, m = 21, 22 excluded through L013. Checked on the branch. |
| SHOULD, Table 4 "without filter" | Rows now "no filter from k = 24, on filtered k = 23", "no filter, the 47,807 dropped at k = 23" (–, 10,102, 131,935, 51,267, 137), "with filter"; caption: level 27 of the union is the same 562. Table labelled; the exceptions list refers to its third row. |
| SHOULD, n = 29 splits | 15 slowest c100 blocks as 1,500 one-task blocks, merged by a second helper while the first was killed (`split27b.sh/.log`); tmp + rename stated, scoped to maxchain8 (maxchain7 cannot be checked). |
| SHOULD, n = 20 split/merge control | Wording now matches the run notes ("same class count", not "identical levels") and the control is in the exceptions list (run notes only). |
| SHOULD, l023_vs_n25 command | Exact command in §4 and README (`cd code && python3 l023_vs_n25.py ../results/n25/turcotte-L023-X.txt ../results/n25/final.txt`, networkx, ~2 min); brief updated. |
| SHOULD, "level hashes released" | "…and, for n = 25 and for levels 23–29 of n = 29, level hashes". Exceptions list: levels 23–29 hashed (was 23–28). |
| NIT, control families | Six max-chain families (2,474,852) and four smaller min-chain ones (87,093). |
| NIT, Henning–Yeo source | "and formalised in Lean in [OPL26] (`Lab/HenningYeo/Theorem7.lean`)"; file and hypotheses (IsL3, F7Free) checked. |
| NIT, n = 25 repeated sentence | Merged into one sentence (19 classes, 2.6 M; 300 random, 25.4 M). |
| NIT, Table 1 caption | Says it is the HY-range run and points to the HY-free max-degree run. |
| NIT, F7 description | Edge list {012, 034, 056, 135, 246} as in Ma–Tang. |

README priority paragraph updated the same way (OPL credit, "third, independent computation",
n = 29 release scope, L023 referee status, rerun command). Number trace: n = 18, Table 4 rows,
control families, n = 29 split/tmp-rename/n = 20 rows, OPL priority table, L023 referee rows.

Build: tectonic, zero warnings (`\raggedbottom` added to silence an underfull vbox from the
float pages), 10 pages. Not done: the n = 29 rerun with the committed code (≈ 32 h on a rented
80-thread box), comparison of OPL's six (25,23,11) classes with ours, correction of PR #570; no
release, Zenodo, arXiv, PR, post or email.

Round 4: `claude -p --model opus "$(cat docs/reviews/paper-review-brief.md)"` from the repo root writes `docs/reviews/paper-review-round4.md`.


## Round 4 fixes (6 Dec 2026)

Review: `docs/reviews/paper-review-round4.md` (2 BLOCKER, 8 SHOULD, 5 NIT, FAIL). Both BLOCKERs
fixed (BLOCKER 2 by demotion; the clean n = 29 rerun is still not done), all eight SHOULDs, all five
NITs. Sources re-read through the GitHub API today; one correction to the review: the exported list
`lists/cell_29_27_13_D3.txt` is not on Turcotte's branch, only its `.json` count file and its sha256
in `lists_sha256.txt`, so the paper says "a count file and sha256 for the exported empty list".

| Finding | What was done |
|---|---|
| BLOCKER, Turcotte n = 29 "journal entry" | Abstract, prior work, Discussion and [Tu2026c] now describe an unrefereed computation released with data and provenance (folder `experiments/20261027-0340-induction-n28-n29-f25`, 03:10–11:10 UTC; I11 at n = 28, 29; top cell (29,27,13,3) empty; 192-cell closure, non-pruned validation, count file + sha256; no certificate). Bib adds commits 616de8aa, 9db8f29b. "with released data" dropped as a distinguishing phrase; §1 says "as Turcotte's experiment folders also do". README synced. |
| BLOCKER, Thm 4 unproven | New environment `computation` ("Computational result"); Thm 4 → Computational result 4, "partial independent check; f(29) = 17 was established first by Turcotte, and is implied by claim 757-14". New paragraph "What could be wrong at n = 29": maxchain7 blocks taken over unread (`maxchain.cpp:255`), `read_level` without count/checksum, 2,815 blocks, no second code for 26 → 27 → 28, link to the Remark, rerun plan. Title: "for n ≤ 27 and a partial check at n = 29". Abstract: f(29) = 17 rests on Turcotte and OPL. Cor. 6 proof: n = 29 from [Tu26c] and 757-14, ours supporting only. §4 upper-bound sentence: f(29) ≤ 17, equality from [Tu26c, OPL26b]. Not done: record-count header in block files (code change; belongs with the rerun). |
| SHOULD, 757-12 audit "pending" | Prior work and [OPL26b]: pass, conditional on Turcotte's I11 (PR #312), condition removed by 757-13 (PR #351), ledger entry still "pending"; 757-14 audit PR #835 added. |
| SHOULD, I11 alone does not settle n = 23 | Abstract and prior work: window-cell induction together with separate exclusions of the cells it leaves open; (23,21,10) by L014 (cell name checked in L014's README). |
| SHOULD, "three computations" overclaim at n = 23 | Discussion: three at n = 16–22, 25, 27; two at n = 23 (L014, ours); at n = 29 two plus our partial check. |
| SHOULD, I11 at n = 28 / L023's ≤ 28 conclusion uncredited | Line before Thm 3: "(and, unrefereed, for n = 28 and 29 on 27 October [Tu26c])"; prior work: "L023 already concludes that no (4,5)-set with at most 28 points has ratio below 4/7". |
| SHOULD, f(29) attributed to OPL as stated | "Claim 757-14 implies f(29) = 17 (11τ ≤ 141); the ledger does not state f(29) explicitly"; Comp. result header "is implied by claim 757-14". |
| SHOULD, HY-free n = 16 / 20 parameters | Rerun today with `code/maxchain.cpp` at HEAD: `maxchain 16 0 14 7 7`, `maxchain 20 0 18 9 9`; logs with command lines in `results/n18-23/n1{6,20}-hyfree-rerun.txt`; class counts identical at every level; cited in §4. |
| SHOULD, exceptions list incomplete | Added: n = 25 machines and splits, the four min-chain control families. (a) is covered by the reruns. |
| SHOULD, level hashes not checkable | §1 and §4: "the intermediate levels are not deposited, so these hashes serve only to compare a future rerun". |
| NIT, L014 dates | "submitted 17 October (n ≤ 22) and 18 October (n = 23, L014, merged 20 October)". |
| NIT, d_k ≤ cap in the window | §3.2: "and d_k at most the cap (since Δ(H_k) ≤ Δ(H))". |
| NIT, Table 4 "–" | 47,807. |
| NIT, `n14-types-vs-turcotte.txt` header | "Table 5 of the paper (tab:n14)". |
| NIT, 10^9 in the text layer | $1{,}000{,}000{,}000$; pdftotext checked. |

Build: tectonic, zero warnings. Theorem numbering unchanged (Computational result shares the
counter: Thm 1, Cor 2, Thm 3, Comp. result 4, Thm 5, Cor 6, Thm 7). Not done: the n = 29 clean
rerun (≈ 32 h, 80 threads), the block-file record-count header, OPL's six (25,23,11) classes vs
ours, PR #570; no release, Zenodo, arXiv, PR, post or email.

Round 5: `claude -p --model opus "$(cat docs/reviews/paper-review-brief.md)"` from the repo root writes `docs/reviews/paper-review-round5.md`.


## Round 5 fixes (6 Dec 2026)

Review: `docs/reviews/paper-review-round5.md` (2 BLOCKER, 7 SHOULD, 5 NIT, FAIL; both BLOCKERs outside
`main.tex`). Both BLOCKERs fixed in the repository; the archived Zenodo metadata of v1.5.0 still carries
the old title and abstract until a new version is cut (not done: no release in this round). All seven
SHOULDs and all five NITs done, two of them partly (see the table). Sources checked today: discovery-lab
history (n = 25 builds, original n = 20/22 logs), OPL `cell25/README.md` and `crosscheck_outside.log`
(GitHub API), PR #570 commits, Turcotte commits 5667c453 and 86811744.

| Finding | What was done |
|---|---|
| BLOCKER, CITATION.cff title/abstract | Title: "independent computer-assisted verification of f(n) for n ≤ 27 (f(25) = 15, f(27) = 16; first by Turcotte) and a partial check at n = 29". Abstract rewritten from the paper: f(25) third independent computation, f(27) Turcotte's L016 with our check, n = 29 partial check, f(29) = 17 rests on [Tu2026c, OPL26b], "exactly 30 points" conditional. Version 1.5.1 with a comment that a new archive version must carry it. The paper's Computation section now says the v1.5.0 archive metadata predates the correction and is superseded. |
| BLOCKER, README / results RESULTS.md | README title "… for n ≤ 27 and a partial check at n = 29"; v1.5 paragraph: "assuming f(29) = 17 (Turcotte; OPL 757-14; ours a partial check)", "every size below 30 checked here" removed; v1.4 paragraph prefixed "Superseded" plus "not a proof" note; v1.3 paragraph marked historical. `results/n29/RESULTS.md`: "Verdict: partial independent check, no class survives; not a proof until a clean rerun", credit to Turcotte/OPL. `results/n27/RESULTS.md`: f(29) cited to [Tu2026c, OPL26b], conclusion conditional. Grep of README, CITATION.cff, every `results/*/RESULTS.md` for "f(29) = 17", "all n ≤ 29", "below 30 checked", "New:": every remaining hit is credited, conditional or marked historical. |
| SHOULD, Cor. 6 unconditional | Header "[conditional on f(29) = 17 [Tu26c, OPL26b]; Turcotte; with Gill]", statement "If f(29) = 17, then …", a sentence before it naming both unrefereed computations; proof "assumes f(29) = 17". Abstract and Discussion: "assuming f(29) = 17 …". |
| SHOULD, Thm 5 evidence | New paragraph after Thm 5: levels 1–23 computed once, log on the rented machine, only the level-23 hash prefix d6967326… kept; the two runs share levels 1–23 and the extension code; the second generator never ran on the unfiltered run, so 26 → 27 of that run is unchecked by independent code; levels 24–26 not hashed. Same in README result 5 and `results/n27/RESULTS.md`. Partly: no n = 27 level hashes exist to release (the rented box is gone), and the 26 → 27 `indep.cpp` rerun needs the unfiltered level 26, which was not kept, so the step is stated as unchecked. |
| SHOULD, PR #570 "does not yet credit OPL" | "(pull request #570, opened 6 December 2026, which also credits the Open Problems Lab; not merged at the time of writing)"; bib adds commit f7ec7f67. Checked: PR open, commits 15f92871, f7ec7f67, cd803686. |
| SHOULD, n = 23 count | OPL `crosscheck_outside.log` (a9633e34): `SUMMARY equal=144 different=0`, incl. `(23, 21, 10, 3) outside 0 ours 0 EQUAL` and `(23, 21, 10, 4) 699 EQUAL`. Discussion: "three at n = 23 (L014; the OPL engine, which reproduces all 144 … cell lists …; ours)". |
| SHOULD, n = 25 "same code" | 1f61ada and the run-1 builds are in discovery-lab: run 1 levels 1–21 b4679d2 (n25.log), 22–25 53baa39 or 5ad108c (n25b.log, "resume from level 21"), run 2 1f61ada. Sources committed to `code/history/` with sha256 and a diff note: `build_windows`/`pick`/`extend_max` identical except the NP first-pair split (53baa39); `chain.cpp` differs only in `write_level` error checks. Paper §4 and Discussion: "same extension step", builds named. |
| SHOULD, n = 29 timings | §2: "`results/n29/n29d.log` shows level 27 merged 31.0 s after the resume"; §4: "`levels-n29.txt` has no timings, and `n29d.log`/`n29e.log` time only the resumed steps (31.0 s; 1.8 s; 908.0 s)". |
| SHOULD, exceptions list | (a) `code/controls14_types.py` + `results/n14-controls-types.txt`: SAT → type 6, EA2026 → type 8, both (4,5), h = 8, 12 APs; 9 table types pairwise non-isomorphic; cited in Controls. (b) builds in `code/history/`. (c) n = 20 and n = 22 capped runs rerun today with code at 4951476: class counts and histograms identical (n = 22 raw counts too; n = 20 raw at k = 18 442 vs 541); command, commit and result prepended to both logs; the header also records that the originals (discovery-lab c6e79c9, 20 Oct) predate the MAXE fix. Remark 8 cites them. Exceptions list adds the n = 27 level hashes. |
| NIT, line 255 | "(`code/maxchain.cpp` at d148fd8, line 206; line 255 at 4951476)"; checked with `git show`. |
| NIT, "three computations" at n = 16–22 | "At least three … (four at n = 16, 18, 20, 22 with Choi's code; also a Lean proof of f(20), f(22) in 757-5 and Clark's human proof of f(18), f(20), f(22))". |
| NIT, Tao f(17), f(19), f(21) | "(also recorded later in Turcotte's ledger, entries K66 and K70, 27 October)"; commits 5667c453 and 86811744 checked. |
| NIT, Theorem7.lean | "(`Lab/HenningYeo/Theorem6.lean`, `theorem6`, and `Theorem7.lean`; the Lean bound counts only non-isolated vertices, which is stronger)". |
| NIT, stale README v1.3 / n25 RESULTS | README v1.3 paragraph marked historical; `results/n25/RESULTS.md` gets a historical-header note (f(26) = 15 claim and "open: n = 29 only" superseded) and the 1f61ada source path. |

Build: tectonic, zero warnings, 12 pages. Theorem numbering unchanged. Not done: the clean n = 29
rerun (≈ 32 h, 80 threads), the block-file record-count header, a new Zenodo version carrying the
corrected CITATION.cff, comparison of OPL's six (25,23,11) classes with ours; no release, Zenodo,
arXiv, PR, post or email.

Round 6: `claude -p --model opus "$(cat docs/reviews/paper-review-brief.md)"` from the repo root writes `docs/reviews/paper-review-round6.md`.

## Round 6 fixes (6 Dec 2026)

Review: `docs/reviews/paper-review-round6.md` (2 BLOCKER, 8 SHOULD, 7 NIT, FAIL; both BLOCKERs outside
`main.tex`). Both BLOCKERs handled as far as the repository goes, all eight SHOULDs and all seven NITs done
(one SHOULD outside the repository, committed but not deployed). Sources read today: PR #570 (`gh pr view`,
`gh pr diff`, head 9e2cf08a), Turcotte's `experiments/20261027-0340-induction-n28-n29-f25/README.md` at
04580dbd, L023 (`results/proofs/L023-f25-equals-15.md`, `c25_construction.py` at b923512e), `vastai show
instance 63954108`.

| Finding | What was done |
|---|---|
| BLOCKER, PR #570 / live page | PR #570 updated outside this session (head 9e2cf08a, 17:40 UTC). Intro now describes it as it reads: #557 (merged) presents the n = 29 run as a proof ("settles n = 25 and n = 29") and derives the 30-point statement from it; #570 (open) credits Turcotte and OPL, says [S2026b] "verifies f(25)=15 independently" and gives "a partial independent check of f(29)=17 … a clean rerun is pending", adds f(27); it keeps the unconditional 30-point sentence right after our partial check; the paper quotes it and notes its n = 29 input can only be [Tu26c, OPL26b] and that the paper states it only conditionally. Disclosed: the PR *description* (body) still says "[S2026b] stays as the proof with released data". Bib [S2026c]: head commit, its message, read date. |
| BLOCKER, Zenodo preprint v3 | README "Paper and links": the write-up is not yet archived in this form; doi:10.5281/zenodo.24822088 resolves to v3 (5 Dec), which presents f(25), f(29) as new, n = 29 as proved and the 30-point statement as unconditional; superseded; a corrected v4 will be deposited there. Same disclosure in the paper's Computation section (record 24867307). Nothing deposited. |
| SHOULD, Turcotte validation rerun | "a non-pruned validation rerun of some final steps, which stopped before (27,20,11,3), so (28,24,12,3) was not rerun, with the twelve large chain cells computed once"; checked against his README lines 20 and 32. |
| SHOULD, block takeover concrete | "maxchain7 was killed while its level-27 workers were running (`split27.sh` l.15; `split27b.sh` l.24)". The targeted check (26 → 27 only, d148fd8, `START_K=26`, no block files, compare cf8b87ea…, block sizes multiple of the record size) is described. Status: `level26.bin` was not copied off; the rented machine (Vast 63954108, 80 threads, 125 GB) is **stopped, not destroyed**, disk 37 of 40 GB used; whether the files survive was not checked. This corrects the round-5 report's "the rented box is gone". |
| SHOULD, n = 27 build unnamed | Not recorded by commit, no binary hash; compiled from the working tree after d148fd8; `SPARSE_FROM`/`INTERLEAVE_FROM` first appear in 4951476 (sha256 38c5246c…, unchanged at HEAD), so presumably that source, stated as undocumented. |
| SHOULD, exceptions list | Added: the catch-up run (Table 4 row 2, 651 s; only `catchup-final.txt` released), the `realise_fast` verdicts and timings (1,046 s, 499 s). Rerun today and committed: rt on the 137 catch-up classes (`results/n27/rt-catchup.txt`, 12,937 exact checks, 0 false alarms, 137 U) and on the 10 pre-filter classes (`rt-prefilter.txt`, 5,472, 10 U), `dense_check.py` on the 10 (`dense-check-prefilter.txt`, all max e(S)−|S| = 0); the n = 14 type mapping now has a script and output (next row). |
| SHOULD, n25 "byte-identical" | `results/n25/RESULTS.md`: same counts and histograms at every level; final.txt identical (03e64fc6…); first-run level hashes not kept. |
| SHOULD, title "f(n) for n ≤ 27" | CITATION.cff and README l.1: "independent verification that no (4,5)-set with at most 27 points has Sidon ratio below 4/7 (f(25) = 15, f(27) = 16; first by Turcotte), and a partial check at n = 29". The paper's title already says "verification for n ≤ 27", which reads as the ratio statement; left. |
| SHOULD, brute.cpp direction | README: "every `brute.cpp` class appears in the max-chain level on six families …; the chain levels are supersets". |
| SHOULD, superduperai.co | `superduperai-site` `src/lib/home.ts` (en, es, ru, tr) and `src/lib/agents/catalog.ts` ("new, v1.3.0"): "an independent, third computation of f(25) = 15 (first by H. Turcotte, 27 Oct 2026, and the Open Problems Lab)". Committed there (6220355), **not pushed, not deployed** (outside this repo). |
| NIT, L023 Theorem 4 | "(the construction, with the same constants 10^9 and 7919, is that of Turcotte's L023, Theorem 4, which also notes f(25) ≤ f(14)+f(11) = 15 by subadditivity [MT26])". L023 cites Ma–Tang Thm 1.5/Lemma 3.6 for subadditivity, not Prop. 3.7, so no proposition number is given. |
| NIT, "established" | Computational result 4 head and the sentence before Cor. 6: "computed"; intro: "hence f(29)=17 by that (unrefereed) computation". README result 4: "computed by". |
| NIT, 757-14 date | "(claim 757-14, 30 November; ledger entry dated 29 November)". |
| NIT, maxresume path | `code/n23/maxresume.cpp`. |
| NIT, README v1.4 headline | v1.4 and v1.3 blocks moved to a "History (superseded release notes)" section at the end, headlines struck through. |
| NIT, README result 2 | "computed first by Turcotte, L023, and by the Open Problems Lab, claim 757-12; ours is a third computation". |
| NIT, n14 type mapping | `code/hyfree14_types.py`; the 61 classes rerun today (`results/n14-hyfree-final.txt`, rt output identical to `n14-hyfree-rt.txt`); output `results/n14-hyfree-types.txt`: R classes 50, 51, 53–59 → types 1–9, one each. |

Build: tectonic, zero warnings. Theorem numbering unchanged. Not done: the targeted 26 → 27 check and the
clean n = 29 rerun (need the stopped box started), Zenodo v4, a new GitHub release, editing the PR #570
description, deploying the site; no release, Zenodo, arXiv, PR, post or email.

Round 7: `claude -p --model opus "$(cat docs/reviews/paper-review-brief.md)"` from the repo root writes `docs/reviews/paper-review-round7.md`.

## Round 7 fixes (6 Dec 2026)

Review: `docs/reviews/paper-review-round7.md` (2 BLOCKER, 8 SHOULD, 6 NIT, FAIL; both BLOCKERs credit
or description errors about Turcotte's certificates). Both BLOCKERs, all eight SHOULDs as far as the
repository goes (two need a deploy or an outside edit, disclosed instead), all six NITs. Sources read
today with `gh api` / the Zenodo API before writing: Turcotte's L014 at 39b767e7 and 979a093 (C5(a),
C5(c), identical in both), PR #3 (merged 20 Oct 16:09 UTC, contains 39b767e7) and PR #4 (merge
979a093), L012 Theorem 3 and Step 6, L023 Theorem 4 (branch `claude/intelligent-pasteur-22z06m`);
OPL `explorer/erdos757/tight/TIGHT.md` (commit 25c9bc81, PR #1363 merged 30 Nov 04:09 UTC),
`ledger/audits.md` lines 2326 and 2374; Zenodo record 24888792 (v1.5.0, concept 23494596); PR #570
body and diff; superduperai.co and rustman.org live text.

| Finding | What was done |
|---|---|
| BLOCKER, Thm 7 credit | Header "Turcotte [Tu2026]: L007, and L014 C5(c) conditional on the completeness of census L004". The paragraph before it says both parts are Turcotte's; L014 C5(c) (submitted 18 Oct) already records that the 2,910 census sets, saturated by L007, occupy 9 of the 11 classes of cell(14,12,6,4); our enumeration gives the same 9 types without the census. Abstract: "two facts Turcotte recorded first". Controls paragraph, README "Priority" and result 3, CITATION.cff abstract, `results/RESULTS.md` by-product line: same credit. |
| BLOCKER, l.95 "(23,21,10) empty" | "his L012 shows that none of the 699 classes of the cell (23,21,10) with a degree-4 vertex is realisable, and L014 that the part with Δ ≤ 3 is empty" (checked: L012 Thm 3(a)/(b), L014 Thm 1 and C5(a)). |
| SHOULD, OPL at n = 23 | Discussion now counts OPL at n = 23 through the crosscheck log (lists) plus notes 757-15 (`TIGHT.md` row "(23,21,10) \| 699 \| 0 \| 699 \| Q8", 30 Nov, audit pass PR #1363); Turcotte's entry is "L012 and L014". Bib [OPL26b] adds notes 757-15 with commit and audit. |
| SHOULD, Zenodo v1.5.0 | Computation section: concept DOI resolves to v1.5.0 (record 24888792), whose description also states the 30-point corollary unconditionally (quoted) and calls the 9 types new; superseded by the paper and CITATION.cff 1.5.1 (not archived). No deposit. |
| SHOULD, PR #570 residue | Intro: the diff keeps the [S2026b] entry titled "f(25)=15, f(29)=17 and an independent verification for n ≤ 24" (context line, unchanged), and calls OPL's claims "both under internal audit" although the audits passed; the body credits OPL nowhere. Disclosed; PR not touched. |
| SHOULD, 757-14 audit scope | "(for 757-14 the auditor reran 13 of the 15 cells and accepted the two top cells, among them (29,27,13,3), which decides n = 29, from the committed trace)"; same in bib [OPL26b]. |
| SHOULD, superduperai.co | Still live with the uncredited f(25) sentence (fetched today). Disclosed in the Computation section; deploying `superduperai-site` 6220355 is outside this repo and was not done. |
| SHOULD, rustman.org link | Link dropped from README "Paper and links". The page's source (`~/startups/rustman-blog/src/content/wiki/math-autoresearch-competitions.md`, and its copies in `solopreneur/wiki` and `solopreneur/blog`) still says "classified into 9 types (new)"; not edited (outside this repo). |
| SHOULD, README v1.4 paragraph | Rewritten as "v1.4 claimed that … **Retracted:** partial check only; f(29) = 17 rests on Turcotte and OPL 757-14". |
| SHOULD, n27 RESULTS.md | Verdict: "independent check of Turcotte's f(27) = 16; see Limits (levels 1–23 computed once, build not recorded; the unfiltered step 26 → 27 was checked by no second code)"; "both runs are proofs given that lemma" → "both runs depend on that lemma (and on levels 1–23, computed once)". |
| NIT, L023 Thm 4 | "of the same form A ∪ (10^9 + 7919·B), with the same constants, as L023 Theorem 4, which uses the Ma–Tang set and a different 11-point set" (checked: A_base and B_11 from `small_records.json`). |
| NIT, 747b0db | "the n = 25 release (747b0db, whose extension step adds only a deduplication inside `pick` to that of the builds that ran n = 25)". |
| NIT, ORCID | `\urladdr{\url{…}}`. |
| NIT, [S2026c] title | "(comment only)" restored. |
| NIT, maxchain7 workers | "while at least one of its level-27 workers was running". |
| NIT, number-trace totals | 1,440,012 and 27,492 traced to `results/n25/verdicts.txt`, `results/n29/verdicts.txt`. New rows for L014 C5(c), OPL 757-15, the 757-14 audit scope and record 24888792. |

Build: tectonic, zero warnings. Theorem numbering unchanged. Not done (outside this repo or excluded): deploying
superduperai.co (6220355), editing the rustman.org wiki page, Zenodo v1.5.1 / preprint v4, a commit to PR #570
retitling the [S2026b] entry, the targeted 26 → 27 check and the clean n = 29 rerun.

Round 8: `claude -p --model opus "$(cat docs/reviews/paper-review-brief.md)"` from the repo root writes `docs/reviews/paper-review-round8.md`.

## Round 8 fixes (6 Dec 2026)

Review: `docs/reviews/paper-review-round8.md` (2 BLOCKER, 5 SHOULD, 5 NIT). Sources read with `gh api` before
writing: Turcotte `journal/LOG.md` at e4954171 (commit 27 Oct 10:55:53 UTC, entry "2026-10-27T10:55Z" quoted),
`results/proofs/L017-i11-minimal-counterexample-structure.md` and `kb/known_results.md` (K64) at e4954171,
L016 (`results/proofs/L016-i11-n27-f27-equals-16.md`, `experiments/prover/L016/c27_construction.py` and its
output) at a1f28cc8 (merge of PR #7).

One correction to the review: it calls L017 "a proof Turcotte himself marks unrefereed". That was its status at
submission (04:05 UTC); by 05:34 UTC, before the 10:55 entry, L017 was accepted by two AI referee runs in round 2
(05:25, 05:30 UTC) and recorded as K64 (Theorems 1–6; its computational corollaries excluded). The paper says
exactly that: a structural proof, accepted by two AI-agent referee runs, no other referee.

| Finding | What was done |
|---|---|
| BLOCKER, Cor. 6 attribution | After the f(29) sentence: his journal (e4954171, 27 Oct, 10:55 UTC) quoted, "no 29-point (4,5)-set beats 4/7" and "the first size at which a record is not excluded becomes n = 30"; "Corollary 6 is therefore his". Cor. 6 header: "Turcotte [Tu2026c], 27 Oct. 2026, unrefereed; conditional on f(29) = 17; with Gill for n = 30". Abstract, Discussion, README "New (v1.5)", CITATION.cff, `results/n27/RESULTS.md` credit him. [Tu2026c] adds the journal entry. |
| BLOCKER, "only cell with h ≤ 16" | Rewritten: h ≤ 16 at n = 29 means cells (29,26,13) and (29,27,13); the second (Δ = 3) empty by computation, the first void by L017 Thm 1(e) (slack −4 vs −1/−2), given I11 at 28; also rests on (29,15,11,2), (29,16,11,3), (29,22,12,3) and all n = 28 cells. L017 added to [Tu2026c], to the proof of Cor. 6 and to the Discussion ("empty cells (28,24,12,3) and (29,27,13,3), with (29,26,13) closed by his L017"). |
| SHOULD, Theorem 5 | Statement reduced to "No (4,5)-set has |A| = 27 and h ≤ 15. Hence f(27) = 16" under the Turcotte header; new paragraph: L016 rests on I11 and uses no realisability test (L016 "Not used: … any realizability test"); our independent check uses Ma–Tang, HY and the rank test and "is a check, not a second proof". Lead-in "We verify it … with the same method" → "We check it … with the method of Theorem 4". Discussion: n = 27 counts "two (L016; 757-13) plus our check, whose build and levels 1–23 are not recorded". |
| SHOULD, f(27) ≤ 16 not shipped | `results/n27/witness27.json` (C27 = A_base ∪ (10^9 + 7919·B13), B13 = A_base \ {1056}, identical to L016's printed C27) and `witness27-check.txt` (`(4,5) True h 16`). Paper l. ~585 and README cite them. |
| SHOULD, README "Every claimed number" | "Every number comes from logs and data in `results/`, except those listed in the paper's 'Computation and reproducibility' paragraph". |
| SHOULD, results/RESULTS.md | Historical header (superseded by `n18-23/` and the paper); "n = 18 is not settled (as of 20 Oct; superseded)"; `n18-log-partial.txt` was never committed (`git log --all` empty), the reference is replaced. |
| SHOULD, results/n25/RESULTS.md verdict | The f(26)/monotonicity argument and "at least 29 points … open: n = 29 only" struck through with inline notes (witness instead of f(26); at least 30 given f(29) = 17, Turcotte's conclusion). |
| NIT, val_output | "stopped while rerunning the cell (27,20,11,3)". |
| NIT, kill lines | "`split27b.sh`, line 25, executed at 13:56:00 per `split27b.log`; `split27.sh` never reached its kill". |
| NIT, Table 1 caption | "(`n16-log.txt`: 777 s to level 15, then a 142 s resume from level 14)"; the core count from the run notes dropped. |
| NIT, dates | "4–6 December 2026". |
| NIT, level hashes | "for n = 25 (second run) and for levels 23–29 of n = 29, level hashes". |

`docs/number-trace.md`: rows for C27, the 10:55Z journal entry, L017/K64, the n = 16 timings and the split27b kill.
Build: tectonic, zero warnings (one overfull box from the new Cor. 6 header fixed by "27 Oct."). Theorem numbering
unchanged. Not done (outside this repo or excluded): superduperai.co, Zenodo v1.5.1 / preprint v4, PR #570, the
targeted 26 → 27 check and the clean n = 29 rerun.

Round 9: `claude -p --model opus "$(cat docs/reviews/paper-review-brief.md)"` from the repo root writes `docs/reviews/paper-review-round9.md`.
