# Referee report, round 8 (6 Dec 2026)

Paper: `paper/main.tex` / `paper/main.pdf` at 6c0a6ba (PDF regenerated 21:06, matches the source).
Own pass written before reading rounds 1-7 and the polish report; the last section was added afterwards.

## What I reran (all match the committed outputs)

- `maxchain 16 0 14 7 7`, `maxchain 20 0 18 9 9` (HY-free), `maxchain 20 18 18 9 4`, `maxchain 22 20 20 10 4`
  (capped), built from `code/maxchain.cpp` (sha256 38c5246c…) against nauty 2.9.3 with 4 workers. Class counts and
  (m,τ) histograms are identical at every level to `n16-hyfree-rerun.txt`, `n20-hyfree-rerun.txt`,
  `n20-maxchain-log.txt` and `n22-maxchain-log.txt`. Only raw counts and timings differ.
- `rt` on `results/n27/catchup-final.txt` (137 U, 12,937 exact checks, 0 false alarms) and on `indep27-prefilter.txt`
  (10 U, 5,472). Both are identical line for line to `rt-catchup.txt` and `rt-prefilter.txt`.
- `l023_vs_n25.py`: "RESULT EQUAL", the same bijection as `results/n25/l023-vs-ours.txt` (diff empty).
- `controls14_types.py` and `hyfree14_types.py`: identical to the committed outputs apart from the comment header
  and a uv warning. The 9 realisable HY-free classes map one to one onto the 9 types.
- `witness_check.py` on `witness29.json` (h = 17, (4,5) true) and on `witness25.json` (h = 15). I also confirmed that
  `witness25.json` is exactly A14 ∪ (10^9 + 7919·B) with B = A14 \ {454, 500, 526}.
- `dense_check.py` on n = 25 gives 4,562 dense and 6 not dense, histogram −2:6, −1:1017, 0:3545. On n = 27 it gives
  562 dense.
- All 11 explicit 14-point sets in the paper (Table 5, the SAT set and the EA280 set) have 14 points, are (4,5), have
  12 APs and h = 8 (my own brute-force script).
- The `code/history/` claim holds. With comments stripped, `build_windows`, `pick` and `extend_max` are identical in
  b4679d2, 53baa39, 5ad108c and 1f61ada, except for the one NP line in `pick`. HEAD additionally has the SPARSE hook,
  the dedup threshold and the stack buffer.
- Sums. The n = 23 DFS nodes sum to 61,863,808 over 86,094 U. The FLINT SDR totals are 140,090,802 for n = 29 (172
  classes, 0 realisable), 2,590,904 for the 19 special n = 25 classes, and 25,399,141 for the 300 random ones. The
  2,816 blocks are ⌈17,597,849·16/10^5⌉. The HY shape table, the degree caps and the n = 25/27/29 windows were
  recomputed with a script, and the table, captions and text values match the logs.
- Ma-Tang arXiv:2602.23282v2: Lemmas 2.3, 2.4 and 2.5, Lemma 5.2 and Thm 5.3 (F7-free, 17τ ≤ 5n + 3m) say what
  Section 2 says they say.

Proof checks that passed: the max-degree chain's τ rule (a child keeps τ(parent)+1 iff no minimum transversal of the
parent meets all new pairs), the window recurrence, the min-degree completeness, the degree cap 3d ≤ s + 12, and both
directions of the realisability criterion (an additive quadruple gives two coincident differences, so it is
forbidden; one AP gives one coincidence, so it is allowed).

## Findings

BLOCKER | main.tex 109-122, 242-245 (Cor. 6 attribution), 660-662 | Turcotte stated the conclusion of Corollary 6 himself on 27 Oct, and the paper credits him only with the input f(29) = 17. His `journal/LOG.md` entry "2026-10-27T10:55Z" (branch `claude/intelligent-pasteur-22z06m`, the journal commit e4954171 that the paper cites) reads: "no 29-point (4,5)-set beats 4/7 … with f(25) = 15 (L023, under referee) the first size at which a record is not excluded becomes n = 30". The paper says only that L023 "concludes that no (4,5)-set with at most 28 points has ratio below 4/7" and that the n = 29 inequality "gives f(29)=17". The Discussion's "Assuming f(29)=17 …, the smallest (4,5)-set … has exactly 30 points" is presented uncredited. | Add after l. 122: "His journal (e4954171, 27 Oct, 10:55 UTC) draws the consequence itself: no $(4,5)$-set with at most $29$ points has ratio below $4/7$, so the first size not excluded is $30$." Attribute Cor. 6 as "[Turcotte~\cite{Tu26c} (27 Oct, unrefereed, conditional on L023); with Gill~\cite{Gi26} for $n=30$]". Make the same change in the abstract sentence at l. 47-49, in README "New (v1.5)", in CITATION.cff and in `results/n27/RESULTS.md` l. 6-9.
BLOCKER | main.tex 115-117 ("where the only cell with $h\le 16$, $(n,m,\tau,\Delta)=(29,27,13,3)$, is empty") | This misdescribes what Turcotte's n = 29 computation shows. h ≤ 16 at n = 29 is τ = 13 with m ∈ {26, 27}, which is two violator cells. The journal entry (10:55Z) disposes of (29,26,13) "void by slack −4 (L017 Theorem 1(e), K64, given I11 at 28)", and L017 is a proof Turcotte himself marks "unrefereed". It is not an empty cell list. The n = 29 inequality also rests on the other n = 29 cells (29,15,11,2), (29,16,11,3) and (29,22,12,3) and on all the n = 28 cells. So the input the paper rests Cor. 6 on depends on an unrefereed human-style lemma (L017) that the paper never names. | Replace with: "where $h\le 16$ means the cells $(29,26,13)$ and $(29,27,13)$: the second, with $\Delta=3$, is empty by computation, and the first is void by his L017, Theorem 1(e) (unrefereed), given $11\tau\le 3n+2m$ at $n=28$". Add L017 to [Tu26c] and to the list of unrefereed dependencies in the proof of Cor. 6 (l. 249-251).
SHOULD | main.tex 219-223, 225-237 (Theorem 5 "The proof uses …") | Theorem 5 is stated as a theorem whose "proof uses the Ma-Tang reduction, the Henning-Yeo bound … and the rank test", that is, as this paper's proof. By the paper's own account the run has the same defect that demoted n = 29 to a "computational result". The build that computed levels 1-23 and levels 24-27 "was not recorded by commit, and no binary was hashed" ("presumably" 4951476). Levels 1-23 have no log in the repository and no hash except a prefix, and no second code checked any step of the unfiltered run. The theorem itself is true on L016 (which, per its own text, uses no realisability test: the inequality alone decides n = 27). | Restate it as "Theorem 5 (Turcotte, L016). … Our independent check (Section 4) uses …", or apply the n = 29 standard and call our part a check. Drop "three" for n = 27 in the Discussion (l. 640-641), or qualify our member as "a check whose build and levels 1-23 are not recorded".
SHOULD | main.tex 220, 574-575 ("Hence $f(27)=16$"; "upper bound … is Turcotte's 27-point set") | The upper bound f(27) ≤ 16 is neither shipped nor checked. `results/` has a witness and a check for n = 25 and n = 29, but none for n = 27. | Add `results/n27/witness27.json` (Turcotte's $C_{27}$ from L016) and the `witness_check.py` output, or say "(not rechecked here)".
SHOULD | README.md "How this was made" ("Every claimed number comes from the code in this repository and the platform verifier") | This contradicts the paper's own exceptions list (main.tex 682-698): run-note numbers, n = 27 levels 1-23, the n = 20 split control, and the wall times. | Replace with "Every number comes from logs and data in `results/` except those listed in the paper's 'Computation and reproducibility' paragraph".
SHOULD | results/RESULTS.md l. 1-17 (shipped in the archive) | The file is dated 2026-10-20 and still says "**n = 18 is not settled**". It also points to `n18-log-partial.txt`, which is not in the repository. | Add a historical header like the one in `results/n25/RESULTS.md` (superseded by `results/n18-23/`), and drop or restore the missing file.
SHOULD | results/n25/RESULTS.md l. 9-11 (historical header) | The "historical" note supersedes "f(26)=15" and "open: n = 29". The verdict block below still argues f(25) = 15 from "f(26) = 15 … Erdős Problem a Day, Turcotte" and "f non-decreasing", and says "**at least 29 points**". A reader of the archive sees an argument the paper no longer uses. | Strike the superseded sentences, or quote the note inline at each one.
NIT | main.tex 118-119 ("stopped before the cell (27,20,11,3)") | `validate/val_output.txt` ends with the header "=== 27,20,11,3" and nothing after it, and the README there says it "stopped at (27,20,11,3)". The run started that cell and did not finish it. | Write "stopped while rerunning the cell $(27,20,11,3)$".
NIT | main.tex 196-197 ("split27.sh, line 15; split27b.sh, line 24") | Those are the `if` tests; the `kill $W` lines are 16 and 25. `split27.log` ends at "12:50:07 split start", so split27.sh never reached its kill. The kill that ran is split27b.sh l. 25 ("13:56:00 old run stopped (worker 206)" in `split27b.log`). | Cite "`split27b.sh`, line 25, executed at 13:56:00 per `split27b.log`".
NIT | main.tex 376-377 (Table 1 caption, "about 5 minutes on 6 cores") | `results/n16-log.txt` shows t = 776.9 s at level 15 in the first pass, then a resume from level 14 taking 2 min 25 s wall. | Write "about 13 minutes plus a 2.5-minute resume (n16-log.txt)", or cite the run notes as the source.
NIT | main.tex 134 ("only after our own runs (4–5 December 2026)") | The n = 27 run was committed 6 Dec 11:27 (4951476), and OPL was first credited in f7dd4ab (6 Dec 19:15). | Write "4–6 December 2026".
NIT | main.tex 145-147 ("level hashes" for n = 25) | This is correct (`r25.sha` covers all 25 levels of the second run), but the sentence reads as if the first run were hashed too. | Write "level hashes of the second run".

Externals checked against the paper and found to match: PR #570 (open, head 9e2cf08a, the unconditional "Hence …" sentence, the unchanged [S2026b] v1.4.0 entry, "both under internal audit", a body without OPL, OPL added only in a later comment, and f7ec7f67); PR #557 (merged 5 Dec 16:40Z, "settles $n=25$ and $n=29$"); Zenodo 24867307 = v3, the latest of concept 24822088 (no v4); 24888792 = v1.5.0, the latest of 23494596 (unconditional 30-point text, "9 … types (new here)"); L012, L014 C5(a)/(c), L016 PR #7 and L023 (referee verdicts, the one gap, Theorem 4's form); K66 and K70 (27 Oct); OPL commit times, the audits of 757-12/13/14 (13 of 15 cells), TIGHT.md (699 non-realisable) and `crosscheck_outside.log` (144 equal); superduperai.co ("Then the first value past it: f(25) = 15", disclosed). No uncited f(25), f(27) or f(29) work dated before 4 Dec was found. Not disclosed, but not a paper error: the live 5b page still shows the #557 text, and OPL's `LITERATURE.md` (29 Nov) already lists this repository for n ≤ 23.

**Count: 2 BLOCKER, 5 SHOULD, 5 NIT. FAIL.**

## Strongest argument against Theorem 3 / Theorem 5 / Corollary 6

Corollary 6 is unsupported as attributed and less supported than stated. Its only input at n = 29, f(29) = 17, is
said to rest on "the only cell with h ≤ 16, (29,27,13,3), being empty". Turcotte's own journal shows two cells. One is
empty by an unvalidated large-chain computation (the validation rerun stopped during (27,20,11,3), and (28,24,12,3) was
never rerun). The other is closed by L017, a structural lemma that nobody refereed. OPL's 757-14 accepted the two top
cells "from the committed trace" without rerunning them. Our own n = 29 run rests on blocks that were taken over
unread from a lost build. So no rerun has checked the n = 29 decision, and one input is an unrefereed proof that the
paper never names. The conclusion itself, "first size not excluded is 30", was already written by Turcotte on 27 Oct.

## Do the round-7 fixes hold?

Neither round-8 BLOCKER was raised in rounds 1-7. Round 4 raised I11 at n = 28 (616de8aa) and the experiment folder, but neither L017 nor the 10:55Z journal line. The polish report does not mention them either.

- B1 (Thm 7 credited to L014 C5(c)): **held**. main.tex 269-276 and 276 (theorem header), README "Priority", CITATION.cff abstract, results/RESULTS.md l. 20.
- B2 ((23,21,10): L012 for the 699 degree-4 classes, L014 for Δ ≤ 3 empty): **held**. main.tex 100-101; the agent confirmed it against L012 Thm 3 and L014 C5(a) and Step 3.3.
- S (OPL at n = 23 counted through a list reproduction): **held**. main.tex 642-646 now cites TIGHT.md (699 non-realisable, PR #1363), which the source confirms.
- S (concept DOI resolves to v1.5.0): **held**, disclosed at main.tex 673-678. Record 24888792 is still the latest version (11 versions); 1.5.1 is not archived, as stated.
- S (PR #570: the v1.4.0 reference title and "under internal audit"): **held**. main.tex 86-92 matches the current diff and body (head 9e2cf08a, still open).
- S (757-14 audit scope): **held**. main.tex 131-132 and the [OPL26b] bib entry ("13 of 15 cells rerun … accepted from the committed trace").
- S (superduperai.co): **partly held**. It is disclosed at main.tex 679-680, but the live page still reads "Then the first value past it: f(25) = 15." (curl, 6 Dec).
- S (rustman.org link): **held**. No "rustman" in README.md.
- S (README v1.4 paragraph): **held**. README l. 158-163 is now a "Retracted" block that states the retraction in the same sentence.
- S (results/n27/RESULTS.md verdict): **held**. l. 3 is scoped, and "both runs are proofs given that lemma" is gone. My new SHOULD on Theorem 5 is the paper-side counterpart.
- NIT (L023 Thm 4 form): **held**, main.tex 465-466 ("of the same form … with the same constants").
- NIT (747b0db): **held**, main.tex 528-529.
- NIT (ORCID): **held**, main.tex 19.
- NIT (PR #570 title "(comment only)"): **held**, main.tex 722.
- NIT ("at least one" maxchain7 worker): **held**, main.tex 196. The line numbers cited there are off; see the new NIT.
- NIT (number-trace totals in verdicts.txt): **held**, docs/number-trace.md l. 82 and 120.
