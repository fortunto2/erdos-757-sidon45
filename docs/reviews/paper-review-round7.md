# Referee report, round 7 (hostile pass), 6 Dec 2026

Scope: `paper/main.pdf` (built from `main.tex` at 9c987d9), `README.md`, `CITATION.cff`,
`results/*/RESULTS.md`, `code/history/README.md`, `docs/number-trace.md`, and the outside records:
teorth PR #570 (`gh pr view`, `gh pr diff`, head 9e2cf08a), the live 5b page, Zenodo 24867307 /
24822088 / 23494596 (all versions of both concepts), Turcotte's repository (both branches, ledger on
each, L014 history, L023 and its reviews, the n = 28/29 folder at 04580dbd), the OPL ledger, audits,
cell25 README, `crosscheck_outside.log`, `tight/TIGHT.md`, arXiv 2602.23282v2 (TeX source),
erdosproblems.com/757, superduperai.co, rustman.org (linked from the README), GitHub/Zenodo searches.
My own pass was written before I read rounds 1-6 and the polish report.

## What I reran (all matched)

- `maxchain 16 0 14 7 7`, `maxchain 20 0 18 9 9`, `maxchain 20 18 18 9 4`, `maxchain 22 20 20 10 4`
  (HEAD, sha256 38c5246c…, nauty 2.9.3): class counts and (m,τ) histograms identical at every level to
  `n16-hyfree-rerun.txt`, `n20-hyfree-rerun.txt`, `n20-maxchain-log.txt`, `n22-maxchain-log.txt`.
- `l023_vs_n25.py`: output identical to `results/n25/l023-vs-ours.txt`; the six X_i of
  `turcotte-L023-X.txt` equal, edge for edge, Turcotte's `experiments/prover/L023/six_classes_25_23_11_D4.json`.
- `witness_check.py`: witness29 (h = 17), witness25 (h = 15, and equal to the construction in the text);
  Gill's 30 points (witness29 ∪ {38,930,218}) is (4,5) with h = 17; all nine Table 5 rows, the SAT set and
  the EA2026 set are (4,5), h = 8, 12 APs; h(B) = 7.
- `controls14_types.py`, `hyfree14_types.py`: identical to `n14-controls-types.txt`, `n14-hyfree-types.txt`
  (header lines aside).
- `rt` on `catchup-final.txt` (12,937 checks, 137 U) and `indep27-prefilter.txt` (5,472, 10 U): identical
  to `rt-catchup.txt`, `rt-prefilter.txt`.
- `dense_check.py`: n = 29 172/172 (all 0), n = 27 562/562 (−1: 132, 0: 430), catch-up 137/137, pre-filter
  10/10, as stated.
- `code/history/`: extension step identical across the four builds except the NP line; 747b0db adds the
  in-pick dedup; d148fd8 sha256 a0f62188…, takeover at l.206 (d148fd8) / l.255 (HEAD). Claim holds.
- Sums and arithmetic: Tables 2-4 against `r25.log`, `levels-n29.txt`, `summary.txt`; n = 23 DFS nodes
  61,863,808 over 86,094 classes, 0 survivors; brute total 2,474,852; 47,807/21,103,847 = 0.23%;
  ⌈17,597,849·16/10^5⌉ = 2,816; HY shape table for every n ≤ 30, degree caps, Bareiss bounds, Cor. 6
  ratios. Ma–Tang Lemmas 2.3/2.4/2.5, Lemma 5.2, Thm 5.3 checked against the TeX source.
- Proofs: min-degree and max-degree chain completeness (including the exact τ rule, the window DP and
  `d ≥ Δ(parent)` in `extend_max`), both directions of the rank criterion (an additive quadruple gives two
  coincidences, so forbidding all of them is correct), the degree cap, Cor. 6's case split. I found no gap
  in the arguments as written; the weak points are provenance, not logic.

## Findings

BLOCKER | main.tex l.258-270 (p. 5, Theorem 7 and the paragraph before it); README "Priority"; CITATION.cff abstract | Theorem 7 credits Turcotte only for its "first part", and the paper says the 9 types "can be read off from Turcotte's list". Turcotte stated it himself: L014 C5(c), in the file as submitted on 18 Oct 2026 00:29 UTC (commit 39b767e7; on main via PR #3, 20 Oct; inside [Tu2026] at 979a093): "the AP hypergraphs of all 2,910 saturated extremal 14-point classes (L004) lie in `cell(14,12,6,4)` (9 of its 11 classes occur)". With L007 (every 14-point set with h = 8 has m = 12, so it is saturated) that is the second part of Theorem 7, conditional on L004's completeness. It predates our v1.0.0 (20 Oct). | Header: "Theorem 7 (Turcotte [Tu2026]: L007, and L014 C5(c) conditional on the completeness of census L004)". Replace l.262-264 with: "Turcotte's L014 (C5(c), 18 Oct 2026) already records that the 2,910 census sets occupy exactly 9 of the 11 classes of cell(14,12,6,4); our enumeration gives the same 9 types without relying on the census". Same in README "Priority" and the CITATION.cff abstract.

BLOCKER | main.tex l.95 (p. 2) | "L014 shows the cell (23,21,10) empty" is false. Turcotte's cell (23,21,10) holds 699 classes with a degree-4 vertex. L012 Thm 3(a) shows none of them is realisable, and L014 C5(a) recomputes them. L014 shows only that the part with Δ ≤ 3 is empty. The paper itself says "the empty (23,21,10,3) and the 699-class (23,21,10,4)" at l.631. | "…at n = 23 it allows τ = 10 with m = 21: L012 shows that none of the 699 classes of (23,21,10) with a degree-4 vertex is realisable, and L014 that the part with Δ ≤ 3 is empty".

SHOULD | main.tex l.628-632 (p. 11, Discussion) | "three at n = 23 (… the Open Problems Lab's engine, which reproduces all 144 of Turcotte's published cell lists … in `crosscheck_outside.log`; ours)". Reproducing the lists does not exclude n = 23. The 699 Δ = 4 classes also have to be shown non-realisable, and the cited log does not do that. OPL did it elsewhere: notes 757-15, `explorer/erdos757/tight/TIGHT.md` (30 Nov; table row "(23,21,10) \| 699 \| 0 \| 699 \| Q8"; audit PR 1363). | Cite TIGHT.md / notes 757-15 (and their audit) for the realisability of the 699 classes next to the crosscheck log, or count OPL at n = 23 as a list reproduction only.

SHOULD | main.tex l.654-662 (p. 11-12, Computation) | The paper says it is "archived at doi:10.5281/zenodo.23494596". That concept DOI now resolves to v1.5.0 (record 24888792, 6 Dec). Besides presenting f(25), f(29) as new and n = 29 as proved, its description says "confirms H. Turcotte's f(27) = 16, so the smallest such set has exactly 30 points" with no condition, and "Every 14-point (4,5)-set with h = 8 has one of 9 progression-hypergraph types (new here)", which contradicts the first BLOCKER. The disclosure names only the first two items. | Add to the disclosure: "…and states the 30-point corollary unconditionally and the 9 types as new (record 24888792)". Better: deposit v1.5.1 with the corrected CITATION.cff metadata.

SHOULD | main.tex l.73-82 (p. 2), bib [S2026c] | The paper's description of PR #570 leaves out two things in its current diff. (1) It keeps the reference entry "[S2026b] … *f(25)=15, f(29)=17 and an independent verification for n ≤ 24*", a title that presents f(29) = 17 as [S2026b]'s result. (2) It calls the OPL claims "both under internal audit", while the paper says the audits passed. The PR body credits OPL nowhere (only a later comment does). | Disclose the retained [S2026b] title and the "under internal audit" wording, or push a commit to #570 that retitles the [S2026b] entry ("…f(25) = 15, a partial check at n = 29…") and says "internal audit passed".

SHOULD | main.tex l.120-125, bib [OPL26b] | "757-14 … with internal audit passed". `ledger/audits.md` (PR #835) records "13 of 15 cells rerun … top cells (29,27,13,3), (30,26,13,3) accepted from committed trace". The one cell that decides n = 29 was not rerun by the auditor. Corollary 6 is conditional on exactly this claim, and on Turcotte's run, whose validation never reached (28,24,12,3). | Add: "(the audit reran 13 of the 15 cells and accepted the top cell (29,27,13,3) from the committed trace)".

SHOULD | superduperai.co, section "03 · Erdős #757" (the paper's affiliation) | Live today: "…an independent check of a result H. Turcotte reached first. Then the first value past it: f(25) = 15." This is the round-6 finding. The polish report says the fix was committed in the site repo (6220355) but not deployed. | Deploy 6220355, or list the page among the records the paper discloses.

SHOULD | README.md "Paper and links" → rustman.org/wiki/math-autoresearch-competitions/ | The page the README sends readers to says "14-point h=8 sets classified into 9 types (new)". The paper withdrew that claim, and Turcotte's L014 C5(c) predates it (first BLOCKER). | Change the page to "the 9 types also recorded by Turcotte (L014 C5(c))", or drop the link.

SHOULD | README.md, "History (superseded release notes)", v1.4 paragraph | Only the headline is struck through. "No 29-point (4,5)-set has h = 16 … So no (4,5)-set with at most 26 points, or with 28 or 29 points, has Sidon ratio below 4/7" still stands as an unconditional statement, and only a trailing parenthesis qualifies it. A reader who skims sees the retracted proof of n = 29. | Strike the whole paragraph, or rewrite it as "v1.4 claimed that … (retracted: partial check only)".

SHOULD | results/n27/RESULTS.md l.3, l.57 | "Verdict: f(27) = 16, independently verified" and "so both runs are proofs given that lemma" say more than the paper. The paper calls this evidence weaker than for Theorem 3: levels 1–23 were computed once by an unrecorded build, with no log and no level hash, and the unfiltered 26 → 27 step was checked by no second code. | "Verdict: independent check of Turcotte's f(27) = 16; see Limits (levels 1–23 computed once, build not recorded)"; drop "both runs are proofs".

NIT | main.tex l.453-457 (p. 7) | "the construction, with the same constants 10^9 and 7919, is that of Turcotte's L023, Theorem 4". L023 uses A_base (the Ma–Tang set) and an 11-point record B_11 from `small_records.json`, not the type-1 set and A14 \ {454, 500, 526}. | "of the same form A ∪ (10^9 + 7919·B), with the same constants, as L023 Theorem 4 (which uses A_base and a different 11-point set)".

NIT | main.tex l.518 (p. 9) | "the n = 25 code (747b0db)": 747b0db is the release. It adds an in-pick dedup that none of the four builds that ran n = 25 has. | "the n = 25 release (747b0db, whose extension step adds only a dedup inside `pick` to that of the run builds)".

NIT | main.tex l.19 (p. 13) | `\urladdr{ORCID: \url{…}}` renders as "URL: ORCID: https://orcid.org/…". | `\urladdr{\url{https://orcid.org/0009-0002-1620-1897}}`, or put ORCID in `\thanks`.

NIT | main.tex l.704 (bib [S2026c]) | The PR title ends "(comment only)"; the bib entry drops it. | Quote the title in full.

NIT | main.tex l.189 (p. 3) | "maxchain7 was killed while its level-27 workers were running". `split27.sh` l.14-17 kills one worker (W=206) and waits for the master (M=205). How many workers were still alive is not recorded. | "while at least one of its level-27 workers was running".

NIT | docs/number-trace.md l.82, l.120 | The totals 1,440,012 and 27,492 are traced to `rt-n25.txt` / `rt-n29.txt`. They are in `verdicts.txt`; the rt files hold only per-class lines. | Point to `results/n25/verdicts.txt`, `results/n29/verdicts.txt`.

**Count: BLOCKER 2, SHOULD 8, NIT 6. Verdict: FAIL.**

Both BLOCKERs are credit and description errors about Turcotte's certificates, and the fixes are one
sentence each. I found no wrong number in the paper, and every rerun matched.

## Strongest argument that Theorem 5 (f(27) = 16) is unproven by this paper

At n = 27 the top-level agreement with Turcotte and OPL does not discriminate. Their cell is empty and all
562 of our classes violate fact (i). An incomplete search would print exactly the same "nothing realisable".
At n = 25 the six (i)-respecting classes matched L023 one by one, and that match is a positive check on
completeness. Nothing comparable exists at n = 27. What remains is the levels below 24: computed once, by a
build recorded by no commit or hash, with no log and one hash prefix, checked by no second generator. Both
runs of Table 4 inherit them, and the second generator only matched a count of 10 at the last filtered
step. Remark 8 shows that a single silent defect once emptied a top level. Theorem 5 therefore rests on
L016 and OPL 757-13, and this paper adds one computation that cannot be reproduced.

## Do the round-6 fixes hold?

Read after my own pass; checked against HEAD 9c987d9 and the outside records on 6 Dec.

- **Held, with residue.** BLOCKER 1, PR #570 / live page. main.tex l.73-82 describes #557 as a proof of
  n = 29 and #570 as it reads at 9e2cf08a, quotes the unconditional 30-point sentence, and says the
  paper states it only conditionally. Checked against `gh pr diff 570` and the live page. Residue: the
  retained [S2026b] title, "under internal audit" (my SHOULD).
- **Held as a disclosure.** BLOCKER 2, Zenodo preprint v3. README "Paper and links" and main.tex l.654-658
  disclose 24822088 v3 (record 24867307, which I read: title "f(25) = 15, f(29) = 17 …", "settles", "New in
  v3"). v4 is not deposited. Same class of problem remains for 23494596 v1.5.0 (my SHOULD).
- **Held.** SHOULD, validation rerun. l.110-113 "some final steps, which stopped before (27,20,11,3), so
  (28,24,12,3) was not rerun, … twelve large chain cells computed once" matches Turcotte's README.
- **Held.** SHOULD, block takeover concrete. l.183-205 cite `split27.sh` l.15, `split27b.sh` l.24, the 31.0 s
  merge in `n29d.log` (checked) and the targeted 26 → 27 check (not done). Wording residue (my NIT).
- **Held.** SHOULD, n = 27 build. l.224-230: not recorded, presumably 4951476 (sha256 38c5246c…, which I
  confirmed equals HEAD).
- **Held.** SHOULD, exceptions list. The catch-up run, the realise_fast verdicts and timings are listed. My
  reruns of `rt-catchup.txt`, `rt-prefilter.txt`, `dense-check-prefilter.txt` and `n14-hyfree-types.txt`
  match. I found nothing missing from the list.
- **Held.** SHOULD, n25 "byte-identical". `results/n25/RESULTS.md` l.85-88 now say counts and histograms,
  final.txt only byte-compared.
- **Partly held.** SHOULD, title. CITATION.cff and README l.1 read "no (4,5)-set with at most 27 points
  has Sidon ratio below 4/7 …". The paper's title ("verification for n ≤ 27") was left as is on purpose.
  Acceptable.
- **Held.** SHOULD, brute direction. README Controls: "every `brute.cpp` class appears in the max-chain
  level … supersets".
- **Failed.** SHOULD, superduperai.co. The live page still reads "Then the first value past it: f(25) =
  15" (fetched today; the fix was committed in the site repo and never deployed).
- **Held.** NIT, L023 Theorem 4 credit (l.456). The wording "is that of" overstates it, since the sets
  differ (my NIT).
- **Held.** NIT, "established". No hit in main.tex except l.90 (Turcotte's n ≤ 23, correct).
- **Held.** NIT, 757-14 ledger date (l.123-124).
- **Held.** NIT, maxresume path (README l.120, `code/n23/maxresume.cpp`).
- **Partly held.** NIT, README v1.4 headline. The headline is moved to History and struck through, but the
  body still asserts the retracted n = 29 consequence (my SHOULD).
- **Held.** NIT, README result 2 credits OPL 757-12.
- **Held.** NIT, n = 14 type mapping. `code/hyfree14_types.py` exists and my rerun matches
  `results/n14-hyfree-types.txt`.

Earlier rounds did not raise either of this round's BLOCKERs. Round 1 (SHOULD, l.42) and the polish report
only noted that the 9 types are derivable from Turcotte's census; nobody opened L014 C5(c). Round 5's
n = 23 count was accepted on the strength of `crosscheck_outside.log`, which reproduces lists but tests no
realisability.
