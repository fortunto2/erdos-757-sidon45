You are a hostile referee for a computer-assisted combinatorics preprint. You have not seen
it before and nobody will tell you what the answer should be. Do not edit any file except
the report you are asked to write. Do not read `docs/reviews/paper-review-round1.md`,
`docs/reviews/paper-review-round2.md`, `docs/reviews/paper-review-round3.md`,
`docs/reviews/paper-review-round4.md`, `docs/reviews/paper-review-round5.md`,
`docs/reviews/paper-review-round6.md`, `docs/reviews/paper-review-round7.md`,
`docs/reviews/paper-review-round8.md` or `docs/paper-polish-report.md` until your own pass is written
down. This is round 9; rounds 1-8 each missed something the next round found (round 3: a
third, earlier computation of f(25) and of the n = 29 case in a repository the paper already
cited; round 4: that computation's data folder, behind a commit message saying "journal", and an
unread block takeover in the n = 29 run; round 5: the release metadata (`CITATION.cff`, which feeds
the Zenodo archive the paper cites) and the README still claimed what the paper had retracted;
round 6: the outside records the paper points to (the text of teorth PR #570 and the live 5b page,
the Zenodo preprint DOI in the README, the affiliation's home page) still carried the retracted
n = 29 proof or an uncredited f(25); round 7: the body of a certificate the paper already cited
(Turcotte's L014, control C5(c), 18 Oct) had stated the 9 n = 14 types before us, the paper
misdescribed what L014 proves about the cell (23,21,10) (L012 handles its 699 degree-4 classes), and
a list reproduction was counted as an exclusion at n = 23; round 8: Turcotte's journal entry of
27 Oct 10:55 UTC had already drawn the 30-point conclusion of Corollary 6 itself, and his n = 29
computation closes one of its two h <= 16 cells by a structural lemma (L017), not by computation,
which the paper had not named; the f(27) <= 16 witness was not shipped).
For every journal or log entry the paper cites by commit, read the entry itself and check whether it
already states a conclusion the paper presents as its own or uncredited. For every cell or case a
cited computation "closes", check how (computation, lemma, arithmetic) and the referee status of
each lemma used (read its STATUS line and the ledger, at the commit cited, not only the journal).
For every certificate or note the paper cites, read its whole body (controls, remarks, appendices),
not only its theorem statements, and check each sentence of the paper that says what it proves or
that something here is not in it. For every count of "independent computations" at a given n, check
that each counted source actually excludes that n (realisability included), not only reproduces lists.
For every DOI, PR or URL the paper or README cites, open its current text, and check that the
paper's description of it matches that text (PR #570: read `gh pr view 570 --repo
teorth/optimizationproblems` and `gh pr diff 570 ...`, the body as well as the diff; Zenodo:
https://zenodo.org/records/24867307 and the concept 24822088; also record 24888792, the v1.5.0
version of the concept DOI 23494596 the paper cites as its archive). Records the author cannot change
in this round (an archived Zenodo version, a merged page) must be disclosed in the paper as not
matching it, not silently cited.
Grep every file the paper or the archive ships (README.md, CITATION.cff, every
`results/*/RESULTS.md` including `results/RESULTS.md`, `code/history/README.md`) for each retracted claim, not only `main.tex`.
Corollary 6 is now credited to Turcotte and stated as conditional on f(29) = 17: check that every sentence that concludes
"exactly 30 points" carries that condition. For every claim credited to someone, open the files the
commit touched, not only its message. The n = 29 result is now stated as a computational result,
not a theorem: check that no sentence anywhere (title, abstract, corollary, discussion, README)
still relies on it as a proof.

Material (repo root = the directory you are started in):
- The paper: `paper/main.pdf` (read it as a reader would: `pdftotext -layout paper/main.pdf -`),
  source `paper/main.tex`.
- The data and code it cites: `results/` (logs, class lists, realisability outputs, per-n
  `RESULTS.md`), `code/`. Review notes from earlier rounds: `docs/reviews/` (read them only after
  your own pass, to see what was already raised and whether the round-1 fixes hold).
- Public sources it relies on: github.com/hturcotte1/Erdos-757 (Turcotte; certificates L007-L017,
  L023 and the journal on branch `claude/intelligent-pasteur-22z06m`, `results/LEDGER.md`), arXiv:2602.23282 (Ma-Tang), https://www.erdosproblems.com/757,
  https://teorth.github.io/optimizationproblems/constants/5b.html, github.com/kyleglsn22-spec/open-problems-lab
  (Open Problems Lab: `ledger/erdos-757.md`, claims 757-5, 757-12, 757-13, 757-14; notes 757-15,
`explorer/erdos757/tight/TIGHT.md`; `ledger/audits.md`).

Check, in this order:
1. Proofs. For each theorem, is the argument complete as written? In particular: the reduction
   (Section 2: which Ma-Tang lemmas, hypotheses of Henning-Yeo, fact (i), the degree cap),
   completeness of both deletion chains (is every progression hypergraph of a real set with the
   target parameters guaranteed to appear at the top level?), the realisability criterion of
   Section 3.3 (both directions), and how each theorem's upper bound is obtained. Name any step
   a careful reader cannot check from the text.
2. Numbers. For every number in the abstract, theorems, tables, captions and text, find it in
   `results/` or `code/` and recompute it where a script or a sum suffices. Report mismatches.
   `docs/number-trace.md` lists where the author believes each number comes from; verify it,
   do not trust it.
3. Priority and credit. Who proved what first (dates), and does every sentence match the
   sources? Flag any claim of novelty ("new", "first", "to our knowledge") that the sources do
   not support, and any result of someone else that is presented without credit. For every repository in the bibliography, read its commit history on
   the topic, not only the commit cited. Search every
   branch of every competing repository (`gh api repos/<owner>/<repo>/branches`, then the
   commits of each), not only the default branch, and Zenodo/arXiv/GitHub for f(25), f(29),
   f(27) and "Erdos 757" dated before 4 Dec 2026. Check that the title and abstract do not imply
   that any value of f(n) is new.
4. Overclaims and scope: claims stronger than the evidence, missing caveats, independence of
   cross-checks overstated.
5. References: does each cited work say what the citing sentence says?
6. Reproducibility claims: the paper now lists the numbers that have no log in `results/`.
   Is that list complete? Rerun what is cheap: `cd code && python3 l023_vs_n25.py ../results/n25/turcotte-L023-X.txt ../results/n25/final.txt`
   (L023 comparison, needs networkx, ~2 min),
   `results/n25/witness_check.py results/n29/witness29.json` and `results/n27/witness27.json`
   (29- and 27-point witnesses, ~5 s each),
   `code/dense_check.py` on any `final.txt`.
   The HY-free n = 16 and n = 20 runs take seconds: build `code/maxchain.cpp` against nauty and
   run `maxchain 16 0 14 7 7 OUT 4`, `maxchain 20 0 18 9 9 OUT 4`; compare with
   `results/n18-23/n16-hyfree-rerun.txt` and `n20-hyfree-rerun.txt`; and the capped
   `maxchain 20 18 18 9 4`, `maxchain 22 20 20 10 4` against the headers of
   `results/n18-23/n20-maxchain-log.txt`, `n22-maxchain-log.txt`.
   `cd code && uv run --with networkx python controls14_types.py ../paper/main.tex` (n = 14 type
   matches, seconds) against `results/n14-controls-types.txt`;
   `uv run --with networkx python code/hyfree14_types.py results/n14-hyfree-final.txt results/n14-hyfree-rt.txt paper/main.tex`
   against `results/n14-hyfree-types.txt`; `code/n23/rt.cpp` on `results/n27/catchup-final.txt` and
   `indep27-prefilter.txt` (under a second each) against `results/n27/rt-catchup.txt`, `rt-prefilter.txt`. `code/history/` holds the n = 25
   builds: check its claim that the extension step differs only by the first-pair split.

Output: write `docs/reviews/paper-review-round9.md`. One line per finding:
`SEVERITY | page or main.tex line | what is wrong | exact fix`, where SEVERITY is BLOCKER (wrong
or unsupported mathematical claim, number or credit), SHOULD (misleading, missing scope or
caveat) or NIT (style). End with the count per severity and PASS (zero BLOCKER) or FAIL. Then,
separately, the single strongest argument that f(25)=15 (Theorem 3) or f(27)=16 (Theorem 5) is
false or unproven by this paper, or that Corollary 6 is unsupported, in at most 150 words. Finally, after reading rounds 1-8 and the polish
report, a section "Do the round-8 fixes hold?" (held / partly held / failed, each with the line
you checked).
