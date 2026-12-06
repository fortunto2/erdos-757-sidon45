# Referee report, round 6 (hostile pass), 6 Dec 2026

Scope: `paper/main.pdf` (built from `main.tex` at 81c5a38), `README.md`, `CITATION.cff`,
`results/*/RESULTS.md`, `code/history/README.md`, the public sources (Turcotte both branches,
OPL ledger and commits, teorth PRs #557/#570 and the live `constants/5b.md`, Zenodo records
23494596 and 24822088, arXiv 2602.23282v2, GitHub/Zenodo/arXiv searches). My own pass was written
before reading rounds 1-5 and the polish report.

## What I reran (all matched)

- `maxchain 16 0 14 7 7`, `maxchain 20 0 18 9 9` (HY-free), `maxchain 20 18 18 9 4`, `maxchain 22 20 20 10 4`
  built from `code/maxchain.cpp` (sha256 38c5246c…) against nauty 2.9.3: class counts and (m,τ)
  histograms identical at every level to `n16-hyfree-rerun.txt`, `n20-hyfree-rerun.txt`,
  `n20-maxchain-log.txt`, `n22-maxchain-log.txt` (7 classes at n = 16; 0 at n = 20, 22).
- `l023_vs_n25.py`: output identical to `results/n25/l023-vs-ours.txt` (1 min 48 s). The six X_i in
  `turcotte-L023-X.txt` are verbatim substrings of L023 on the branch.
- `witness_check.py` on `witness29.json` (h = 17, 5 s) and `witness25.json` (h = 15); all nine rows of
  Table 5 are (4,5)-sets with h = 8 and 12 progressions; h(B) = 7.
- `dense_check.py results/n27/final.txt`: 562/562 dense, histogram −1: 132, 0: 430 (as in the paper).
- `controls14_types.py`: SAT ≅ type 6, EA2026 ≅ type 8, as in `n14-controls-types.txt`.
- `code/history/`: with comments stripped, `build_windows`/`pick`/`extend_max` are identical in
  b4679d2, 53baa39, 5ad108c, 1f61ada except the one NP first-pair line added in 53baa39; 747b0db adds
  only the dedup inside `pick`; d148fd8 equals 747b0db there; HEAD adds the sparse filter and the stack
  buffer. The claim holds. sha256 of d148fd8 `maxchain.cpp` = a0f62188… as stated; the skip is at line
  206 (d148fd8) and 255 (4951476, HEAD).
- Sums: n = 23 DFS nodes 61,863,808; n = 25 1,440,012 exact checks, 4,562 dense + 6; n = 29 27,492
  checks; the 137 catch-up classes are a textual subset of the 562; block count ⌈17,597,849·16/10^5⌉ =
  2,816; HY range, degree caps (4/5/6 at n = 23, 25, 27; 4/5 at n = 29), n = 26/28/29 ratios, the
  8/15 consequences, 11τ ≤ 141 ⇒ τ ≤ 12 all recomputed.
- Proof checks: the max-degree chain step (d ≥ Δ(parent), disjoint uncovered pairs, the exact τ rule),
  the min-degree chain, and both directions of the rank criterion are correct as written (an additive
  quadruple gives two coincidences, so forbidding all of them is right). Ma-Tang Lemmas 2.3, 2.4, 2.5,
  5.2, Thm 5.3 are numbered and stated as cited.

## Findings

BLOCKER | main.tex l.73-78 (p. 2), and the outside record | The "correction" the paper cites as [S2026c] (teorth PR #570, head cd803686, read 6 Dec) still contains, verbatim, "[S2026b] proves both with released data …: no 25-point (4,5)-set has h=14 and no 29-point (4,5)-set has h=16, so f(25)=15 and f(29)=17 … with f(27)=16 [Tu2026b] the smallest such set has exactly 30 points" (unconditional, n = 29 as a proof). The live merged page (#557) says "[S2026b] settles n=25 and n=29". So the public record the paper points to relies on n = 29 as a proof and states the 30-point corollary without its condition; the paper says only that #557 "credits only this work" | Push a commit to #570 replacing that sentence with: "[S2026b] gives a third computation of f(25)=15 and, at n=29, a partial check (172 top classes, none realisable; lower levels from a build whose source was not kept); assuming f(29)=17 [Tu2026c, OPL26b], the smallest such set has exactly 30 points". Then in main.tex l.74-75 add: "that entry also presents our n=29 run as a proof and the 30-point statement as unconditional; #570 withdraws both".

BLOCKER | README.md l.161 ("archived as a preprint: doi:10.5281/zenodo.24822088"); main.tex l.627-631 | The preprint DOI the README sends readers to resolves to Zenodo record 24867307 (v3, 5 Dec 2026), titled "Small (4,5)-sets with few Sidon elements: f(25) = 15, f(29) = 17 and an independent verification for n ≤ 24", abstract "The same method settles the first size left open … New in v3: no 29-point (4,5)-set has h = 16, so f(29) = 17 … the smallest such set has exactly 30 points". Novelty of f(25), proof of f(29) and the unconditional corollary, all retracted in the paper. The paper's disclaimer covers only the software record v1.5.0 | Upload the current `main.pdf` as v4 of 24822088 with title and abstract copied from `main.tex`; until then add to the README link and to main.tex l.629: "the preprint record doi:10.5281/zenodo.24822088 (v3, 5 Dec 2026) likewise predates the correction and presents f(25), f(29) as new and n=29 as proved".

SHOULD | main.tex l.102-104 (p. 3) | "a non-pruned validation rerun of the final steps" overstates Turcotte's folder: its README says the validation "stopped at (27,20,11,3) when asked to free the CPU; the non-pruned check of (28,24,12,3) was not run", and lists twelve large chain cells as "not independently recomputed". Corollary 6 is conditional on exactly this computation, so its evidence must not be inflated | Write "a non-pruned validation rerun of some final steps (stopped before (27,20,11,3); (28,24,12,3) not rerun), with the large chain cells computed once".

SHOULD | main.tex l.172-185 (p. 5) and l.481-489 | The block-takeover risk is described as hypothetical, but `results/n29/split27.sh` l.15 and `split27b.sh` l.24 kill the running `maxchain7` while its level-27 workers were active; a block being written at that moment is the concrete failure. The only remedy offered is a 32-hour rerun of all levels, although a targeted check exists | State "maxchain7 was killed mid-level 27 (split27.sh l.15)". Add, if `level26.bin` (sha 584dac26…) is still kept: rerun only step 26→27 with code at d148fd8, `START_K=26`, no existing block files, and compare with `level-sha-n29.txt` (cf8b87ea…); and report whether every surviving `blk*.bin` has size a multiple of sizeof(G). If level 26 is gone, say so.

SHOULD | main.tex l.191-204, l.501-537 (Theorem 5, Table 4) | The build that computed n = 27 levels 1–23 and both runs of levels 24–27 is not named (no commit, no sha256). The text only says "the current file adds the options used for n=27". With no log and no level hash, the reader cannot tell which code produced the levels that Theorem 5 rests on | Name the commit and sha256 of the binary source used for n = 27 (presumably 4951476, 38c5246c…), or say it was not recorded.

SHOULD | main.tex l.632-647 (exception list) | The list of numbers with no log in `results/` is incomplete. Missing: the catch-up run of the 47,807 classes (10,102 / 131,935 / 51,267 at k = 24-26, 651 s, 12,937 exact checks, the realise_fast verdict on the 137; only `catchup-final.txt` is released); the 5,472 exact checks and the networkx max-flow on the 10 pre-filter classes (no output file); the 1,046 s and 499 s FLINT timings; the type mapping of the nine realisable n = 14 classes (a hand comment in `n14-hyfree-rt.txt`, no script named) | Add these to the list, or commit the logs.

SHOULD | results/n25/RESULTS.md l.83-86 | Still says the rerun's "levels 21, 22, 23, 24 and final.txt are byte-identical" to the first run. The paper dropped this ("the first run's level files were not kept") and `results/` holds no hash of any first-run level except final.txt | Replace with "same class counts and (m,τ) histograms at every level (n25.log, n25b.log vs r25.log); final.txt identical (03e64fc6…); first-run level hashes were not kept".

SHOULD | CITATION.cff `title`; README.md l.1 | "independent computer-assisted verification of f(n) for n ≤ 27" claims exact values for every n ≤ 27. Neither the paper nor its sources determine f(24) (14 or 15), f(26) (15 or 16) or f(28), and n ≤ 15, 17, 19, 21 are not computed here | Title: "…: independent verification that no (4,5)-set with at most 27 points has Sidon ratio below 4/7 (f(25) = 15, f(27) = 16; first by Turcotte), and a partial check at n = 29"; same in README l.1.

SHOULD | README.md l.132-134 | "`brute.cpp` contains every max-chain class on six families" reverses the control: the chain levels are supersets (77 ⊇ 73, …, 358,805 ⊇ 332,157 in `maxchain-vs-brute.txt`) | "every `brute.cpp` class appears in the max-chain level on six families (chain levels are supersets)".

SHOULD | superduperai.co home page, section "03 · Erdős #757" (the paper's affiliation) | "…an independent check of a result H. Turcotte reached first. Then the first value past it: f(25) = 15." reads as a new result of this work; f(25) = 15 is Turcotte's (L023, 27 Oct) and OPL's (757-12, 29 Nov) | "…Then an independent, third computation of f(25) = 15 (first by H. Turcotte, 27 Oct 2026, and the Open Problems Lab)".

NIT | main.tex l.427-432 (p. 13) | The template credit to Turcotte's 27-point witness is accurate (L016 uses the same 10^9 + 7919 template), but the 25-point case itself is not credited. L023 Theorem 4 (27 Oct, b923512e) already gives an explicit 25-point witness C25 = A_base ∪ (10^9 + 7919·B11) with the same constants 10^9, 7919 and h = 15, and notes f(25) ≤ f(14)+f(11) by Ma-Tang Prop. 3.7 | Replace the parenthesis by: "(the construction, with the same constants, is that of Turcotte's L023 Theorem 4 [Tu26c]; f(25) ≤ f(14)+f(11) = 15 also follows from [MT26, Prop. 3.7])".

NIT | main.tex l.106, l.161, l.206 | Intro ends "so f(29)=17" flatly, and the headings say "established" while Corollary 6 treats f(29) = 17 as an assumption | "computed" for "established"; l.106 "…gives τ ≤ 12, hence f(29)=17 by that (unrefereed) computation".

NIT | main.tex l.114 and bib OPL26b | 757-14 is dated 30 Nov (commit 5a622e36, 00:34 UTC) while the ledger files it under "2026-11-29" | Add "(ledger entry dated 29 Nov)".

NIT | README.md l.132 | `code/maxresume.cpp` does not exist; it is `code/n23/maxresume.cpp` | Fix the path.

NIT | README.md l.25-29 | The superseded v1.4 block still opens with bold "**v1.4, 2026-12-05: f(29) = 17.**" and "the smallest (4,5)-set below 4/7 has exactly 30 points" | Strike it through or move it under a "History" heading below the correction.

NIT | README.md l.80, l.88 | Result 2 header credits only Turcotte (not OPL 757-12); Result 4 says "established by Turcotte's 27 Oct computation" | Add "and OPL 757-12"; "computed by".

NIT | results/n18-23/n14-hyfree-rt.txt l.66 | The line "isomorphism check (networkx …) → types [1..9]" names no script or command | Name the script and command, or commit one.

**Count: BLOCKER 2, SHOULD 8, NIT 7. Verdict: FAIL.**

Both BLOCKERs concern records outside `main.tex` that the paper and README point to. The mathematics
and the numbers of the paper itself survived every check I could run.

## Strongest argument against Theorem 5 (f(27) = 16) as proved by this paper

Theorem 5 rests on levels 1–23 of n = 27, computed once by a build the paper does not name, with no
log, no level hash (one prefix only) and no second code on any level. Both runs in Table 4 start from
that stored level 23. The unfiltered run carries the "562 classes, none realisable" claim, and its
step 26→27 was checked by no independent generator; its levels 24–26 were not hashed. A completeness
defect below level 23 would affect both runs alike, and nothing released would detect it. Remark 7
records a defect of exactly this kind, which once emptied a top level. So f(27) = 16 stands on
Turcotte's L016 and OPL 757-13; this paper adds one unreproducible computation. Theorem 3 is better
supported: it has two runs, a hash for every level of run 2, an independent last step, and an exact
match with L023.

## Do the round-5 fixes hold?

Read after my own pass; checked against HEAD 81c5a38 and the outside records on 6 Dec.

- **Partly held.** BLOCKER 1, CITATION.cff / Zenodo. `CITATION.cff` title and abstract are corrected
  (version 1.5.1, conditional corollary, Turcotte/OPL credited), and main.tex l.627-631 discloses that
  the v1.5.0 archive metadata predates the correction. No new Zenodo version exists yet (record 24888792
  still reads "New: … f(29) = 17"). The preprint record 24822088 (v3) is neither corrected nor disclosed
  (my BLOCKER 2). The new title's "verification of f(n) for n ≤ 27" was proposed in round 5, and it
  overclaims (my SHOULD).
- **Held.** BLOCKER 2, README / RESULTS. README l.1 says "n ≤ 27 and a partial check at n = 29".
  l.19-21 is conditional on f(29) = 17. The v1.4 paragraph is prefixed "Superseded" and ends "Not a
  proof". `results/n29/RESULTS.md` l.3 reads "partial independent check … not a proof". `results/n27/RESULTS.md`
  l.6-9 cites f(29) to Tu2026c/OPL and says "assuming f(29) = 17". Residue: the bold v1.4 headline (NIT).
- **Held.** SHOULD, Cor. 6 conditional. Abstract l.47-49, the sentence before the corollary (l.206), the
  corollary head and statement (l.209-210), its proof (l.216-219) and the Discussion (l.619-621) all carry
  "if/assuming f(29) = 17". I grepped every "exactly 30" and "smallest possible" in main.tex, README,
  CITATION.cff and the RESULTS files: each is conditional or marked superseded. The exception is teorth
  PR #570 and the live 5b page (my BLOCKER 1).
- **Partly held.** SHOULD, Theorem 5 limits. l.196-204 now say that levels 1–23 were computed once and
  that step 26→27 of the unfiltered run is unchecked. The proposed remedies (level-sha for n = 27 levels
  23–27, `indep.cpp` on the unfiltered 26→27) were not done, and the n = 27 build is still unnamed (my SHOULD).
- **Held.** SHOULD, PR #570 and OPL. l.76-78: "which also credits the Open Problems Lab … not merged";
  PR commit f7ec7f67 confirmed. But the same PR still presents n = 29 as proved (my BLOCKER 1).
- **Held.** SHOULD, n = 23 count. The Discussion counts three at n = 23 (L014, OPL engine with
  `crosscheck_outside.log`, ours).
- **Held.** SHOULD, "same code". Now reads "same extension step" with the builds in `code/history/`. My
  diff confirms that the only difference is the NP first-pair line, plus the dedup in 747b0db.
- **Held.** SHOULD, 31 s. l.180-181 names `n29d.log`; l.493-495 says `levels-n29.txt` has no timings
  and gives the three resumed-step times, which match the logs.
- **Held.** SHOULD, exception list (a)-(c). `n14-controls-types.txt` and `controls14_types.py` are
  committed (my rerun matches). 1f61ada is in `code/history/`. The n20/n22 log headers give the command
  and commit, and my reruns match line for line. Still incomplete for other items (my SHOULD).
- **Held.** NITs: line 206/255 (l.179); "at least three … four with Choi" (Discussion); K66/K70 (l.71-72);
  Theorem6.lean + Theorem7.lean (l.258-259).
- **Partly held.** NIT, stale README v1.3 and n25 RESULTS. Both are now marked historical, but
  `results/n25/RESULTS.md` l.85 still says "byte-identical", which round 1 had removed from the paper
  (my SHOULD).
- **New in this round.** Rounds 1–5 checked the repository's own files. This round checked the outside
  records those files point to: the teorth PR text (not only its title and commit list), the live 5b
  page, the preprint DOI linked from the README, and the affiliation's web page. All four still carry
  the retracted n = 29 claim or the uncredited f(25). Lesson for round 7: for every DOI, PR or URL the
  paper or README cites, open the current text.
