# Paper review, round 5 (hostile referee, 6 Dec 2026)

Read: `paper/main.pdf` (pdftotext), `paper/main.tex` (HEAD 2dd0907), `results/`, `code/`, `docs/number-trace.md`,
`README.md`, `CITATION.cff`. Rounds 1–4 and `docs/paper-polish-report.md` were read only after the findings below
were written down (last section).

Reruns and recomputations done here (6 Dec 2026, Apple M5, Homebrew nauty 2.9.3):
- `code/maxchain.cpp` (HEAD) built with `g++ -O2 -std=c++17 … -lnauty`. `maxchain 16 0 14 7 7 OUT 4`: level lines identical to
  `results/n18-23/n16-hyfree-rerun.txt` (7 classes, m14/t7). `maxchain 20 0 18 9 9 OUT 4`: class counts and (m,τ) histograms
  identical to `n20-hyfree-rerun.txt`, level 20 empty; only the raw count at k = 18 differs (484 here, 452 there, 541 in the
  original log; raw depends on the worker split). Capped runs `maxchain 22 20 20 10 4` and `maxchain 20 18 18 9 4`: identical
  to `n22-maxchain-log.txt` and `n20-maxchain-log.txt` (raw and times stripped), so Remark 8's "reproduced with the fixed code"
  is now checked.
- `cd code && python3 l023_vs_n25.py ../results/n25/turcotte-L023-X.txt ../results/n25/final.txt`: byte-identical to
  `results/n25/l023-vs-ours.txt`. `turcotte-L023-X.txt` checked against Turcotte's commit b923512e (fetched via the GitHub API):
  sha256 of `L023-f25-equals-15.md` = 434452d5…, as in the header, and all six `X_i FOUND` lines are verbatim.
- `witness_check.py` on `witness29.json` and `witness25.json`: (4,5) true, h = 17 and 15. `dense_check.py` on the n = 16, 18,
  25, 27, 29 finals: 2/2, 3/3, 4,562/6 (histogram −2:6, −1:1,017, 0:3,545), 562 (−1:132, 0:430), 172 (0:172). All as stated.
- Table 5, the SAT set and the EA2026 set, recomputed directly: 14 points, (4,5), 12 progressions, h = 8 each; the nine types
  are pairwise non-isomorphic; SAT = type 6, EA2026 = type 8 (networkx).
- The backward m-window recomputed by an independent DP (with and without monotone d): equal to the `window k=` lines of
  `n29d.log` at every k. ⌈17,597,849·16/100,000⌉ = 2,816; 2·6^24 < 2^64; 2·6^28 < 2^127. Sums: n = 23 DFS nodes 61,863,808
  over 86,094 U; `sample200` 11,838,299; `rf29` 140,090,802; exact checks 1,440,012 (n25 `verdicts.txt`), 27,492 (n29), 122,801 (n27).
  Tables 1–4 match `n16-log.txt`, `n25.log`/`n25b.log`/`r25.log`, `levels-n29.txt`, `n27/summary.txt` + `n27/RESULTS.md`.
- Henning–Yeo arithmetic by hand: shape table n ≤ 24, m ranges, every degree cap (3d ≤ s + 12), n = 25/27/29 ranges, n = 26/28,
  Cor. 6 ratios, I11 at n = 29 (11τ ≤ 141). All correct.
- Code read: `maxchain.cpp` `build_windows`, `extend_max`, `pick` (d ≥ Δ(parent), touched-vertex rule, exact τ rule, NP split on
  the first pair, CHUNK/INTERLEAVE block maps, tmp + rename, abort on a missing block), `chain.cpp` `read_level`. Line 255 at HEAD
  is the existence-only skip; at d148fd8 (maxchain8) the same line is 206.
- External (GitHub API, web, 6 Dec 2026): Turcotte's two branches (`main`, `claude/intelligent-pasteur-22z06m`; the latter last
  pushed 27 Oct 11:04 UTC, no later commits); OPL ledger, `ledger/audits.md`, cell25 README, all 271 branches; OPL
  `Lab/HenningYeo/Theorem7.lean` (`theorem7_of_theorem6`) and `Theorem6.lean` (`theorem6`, no `sorry`) at 83a4440; teorth PR #557
  and PR #570 (commits and comments); Zenodo records of Gill, Choi, Clark; erdosproblems.com/757; Ma–Tang v2. No computation of
  f(25), f(27) or f(29) dated before 4 Dec 2026 other than Turcotte's (27 Oct) and OPL's (29–30 Nov) was found. Gill (24 Nov) and
  Choi (29 Nov) prove f(30) = 17 only and do not claim that 30 is the minimum size.

## Findings

SEVERITY | page or main.tex line | what is wrong | exact fix
---|---|---|---
BLOCKER | `CITATION.cff` lines 3–11 (release v1.5.0, which is the metadata of the Zenodo archive doi:10.5281/zenodo.23494596 cited at main.tex 596–597) | The title is "f(25) = 15, f(29) = 17, and independent verifications of f(27) = 16 …". The abstract opens "New: no 29-point (4,5)-set has a largest Sidon subset of only 16 points, so f(29) = 17", says f(25) = 15 is ours, and concludes "so the smallest such set has exactly 30 points". This makes two errors the paper has retracted: novelty for f(25)/f(29) (Turcotte 27 Oct, OPL 29–30 Nov) and n = 29 presented as proved by this repository. The paper points readers to this archive | Rewrite the title as "Erdős Problem #757: independent computer-assisted verification of f(n) for n ≤ 27 (f(25) = 15, f(27) = 16; first by Turcotte) and a partial check at n = 29". Replace "New: …" with the paper's own wording: f(25) is a third, independent computation; n = 29 is a partial check, and f(29) = 17 rests on [Tu2026c, OPL26b]. Then cut a new Zenodo version so the archived metadata changes as well |
BLOCKER | `README.md` line 1; lines 19–20; lines 24–28; `results/n29/RESULTS.md` line 3; `results/n27/RESULTS.md` lines 5–8 | Line 1: "an independent computer-assisted verification of f(n) for all n ≤ 29". Lines 19–20: "with f(25) = 15 and f(29) = 17, **the smallest (4,5)-set with Sidon ratio below 4/7 has exactly 30 points**, now with every size below 30 checked here". The v1.4 paragraph (24–28) still asserts "f(29) = 17. No 29-point (4,5)-set has h = 16" with no qualifier. `results/n29/RESULTS.md` says "**Verdict: f(29) = 17.**" `results/n27/RESULTS.md` derives "exactly 30 points" from "f(29) = 17 (`../n29/`)". Each of these uses our n = 29 run as a proof, which contradicts Computational result 4 and the README's own correction (lines 46–52). The polish report (line 203) says the README title was corrected; it was not | README line 1 → "… verification for n ≤ 27 and a partial check at n = 29". Lines 19–20 → "with f(29) = 17 (Turcotte [27 Oct], OPL 757-14; our run is a partial check), the smallest … has exactly 30 points". Prefix the v1.4 paragraph with "Superseded, see the correction below:". `results/n29/RESULTS.md` → "Verdict: partial independent check, no class survives; not a proof until a clean rerun". In `results/n27/RESULTS.md`, cite f(29) to [Tu2026c, OPL26b] |
SHOULD | main.tex 193–196 (Cor. 6), 47–48 (abstract), 588–590 (Discussion) | Corollary 6 is stated without conditions, and its proof (197–205) rests at n = 29 on two unrefereed computations: Turcotte's planned certificate L029 was never written, and the OPL ledger never states f(29). The abstract ("With f(27) = 16 and f(29) = 17, the smallest … has exactly 30 points") and the Discussion ("… and the 30-point sets of Gill and Choi have the smallest possible size") state the conclusion as fact. The proof is honest, but the statement is not | Write "Corollary 6 (conditional on f(29) = 17, established by the unrefereed computations [Tu2026c] and claim 757-14 of [OPL26b])". In the abstract and the Discussion, write "assuming f(29) = 17 [Tu2026c, OPL26b], …" |
SHOULD | main.tex 184–190 (Thm 5), 486–516 (n = 27), 603–606 (exceptions) | Theorem 5 is called an independent verification. Its levels 1–23 (21,103,847 classes at k = 23) were computed once, with no log in `results/` and no released hash (only the prefix d6967326… in `results/n27/RESULTS.md`). The second generator was never run on any level of the 562-class run; it only reproduced "in number" the 10 pre-filter classes of the filtered branch. The two n = 27 runs share levels 1–23 and the extension code. That is weaker evidence than n = 25 (two full runs plus a second generator at the last step), and the gap to n = 29 is mainly that the source was committed. The caveat appears only in the exception list | Say next to Theorem 5 that levels 1–23 were computed once, with no released log or hash, and that no second code checked any level of the unfiltered run. Release `level-sha` for n = 27 levels 23–27, and either rerun 26 → 27 with `indep.cpp` from the stored unfiltered level 26 or say this step is unchecked |
SHOULD | main.tex 74–76 (and [S2026c], ref list) | "[PR #570] … it does not yet credit the Open Problems Lab [OPL26b]" is false at the date of the paper. PR #570 has commit f7ec7f67 "5b: credit Open Problems Lab for f(25)=15 and I11 for n<=30" (6 Dec 2026, 16:10 UTC), a comment saying "The page now cites it as [OPL26b] next to [Tu2026c]", and commit cd803686 (16:27 UTC) | "… proposed as [S2026c] (pull request #570, opened 6 Dec 2026, which also credits the Open Problems Lab; not merged at the time of writing)" |
SHOULD | main.tex 573–575 (Discussion) | "… two at n = 23 (Turcotte's L014 and ours)". OPL's cell25 README says its engine "reproduces all 144 published outside cell lists", including the n = 23 cell (23,21,10,3) found empty. Either OPL's engine is a third computation at n = 23, or the paper has to say why it is not counted (for example, that it covers only the Δ = 3 sub-cell). As written, the count is unsupported either way | Read the OPL cell25 README and the list of 144 keys. If every (23,21,10,Δ) key is among them, write "three at n = 23 (L014, the OPL engine's reproduction of its cell lists, ours)". Otherwise write "two at n = 23 (OPL reproduced only the Δ = 3 sub-cell)" |
SHOULD | main.tex 396–397, 577 | "The chain was run twice with the same code" and "(at n = 25 twice, with the same code)". According to `results/n25/RESULTS.md` ("Rerun for completeness"), the second run used "maxchain commit 1f61ada (aborts on a failed worker or missing shard)". That commit is not in this repository (`git log -- code/maxchain.cpp` has 747b0db, d148fd8, 4951476 only), and the paper itself says the exit-status check was new. A reader cannot check that the two builds share the extension step | "twice, with the same extension code (the second build, commit 1f61ada of the working repository, adds the worker exit-status check)". Add 1f61ada to the exception list, or commit its `maxchain.cpp` |
SHOULD | main.tex 177–178 vs 470–471 | Lines 177–178 say "the level log shows it merged 31 seconds after the resume". Line 471 says "the level log has no timings". Both refer to n = 29. `levels-n29.txt` has no timings, but `n29d.log` (k = 27, t = 31.0 s) and `n29e.log` (k = 28, 1.8 s; k = 29, 908.0 s) do | Name the files: "`n29d.log` shows level 27 merged 31.0 s after the resume". At 471: "`levels-n29.txt` has no timings; `n29d.log`/`n29e.log` time only the resumed steps" |
SHOULD | main.tex 598–611 (exceptions) | The list of numbers without a log in `results/` is still incomplete. (a) The type matches "SAT set = type 6" (Controls, ~545) and "EA2026 set ≅ type 8" (563–565): no file in `results/` or `code/` holds the EA2026 set or either match. They are only in `docs/reviews/paper-referee.md`. Both are true; I recomputed them. (b) The n = 25 second-run build 1f61ada (previous line). (c) `n22-maxchain-log.txt` and `n20-maxchain-log.txt` record neither the command nor the code version. Rerun here, they match, but the paper cites them as fixed-code runs (368–369) | Commit a short `results/n14-controls-types.txt` (SAT → 6, EA2026 → 8, with its script). Add (b). Add the command and commit lines to the n = 20 and n = 22 logs (the reruns take seconds) |
NIT | main.tex 172 | "`code/maxchain.cpp`, line 255" is the line at HEAD (4951476). maxchain8 is d148fd8, where the existence-only skip is line 206 | "(`code/maxchain.cpp` at d148fd8, line 206; line 255 at HEAD)" |
NIT | main.tex 572–574 | "Three computations are documented at n = 16–22" undercounts: Choi [Ch2026] reproduces f(16), f(18), f(20), f(22) "with separate code" (121–122), OPL 757-5 is a Lean proof of f(20), f(22), and Clark gives a human proof of f(18), f(20), f(22) | "at least three (four with Choi's code at n = 16, 18, 20, 22; plus Lean and human proofs of n = 18–22)" or drop the count |
NIT | main.tex 69–71 | Tao's page lists f(n) for n = 17, 19, 21 from [SK2026] (23 Oct). Turcotte also recorded f(21) = 12 (K66, 5667c453) and f(19) = 11 (K70, 86811744) on 27 Oct. They are later, so there is no priority issue, but a reader comparing with his ledger may wonder | Optional: "(also in Turcotte's ledger, K66/K70, 27 Oct)" |
NIT | main.tex 243–245 ([OPL26] Lean) | `Theorem7.lean` proves `theorem7_of_theorem6` (Theorem 7 from Theorem 6 as a hypothesis). The unconditional `theorem6` is in `Theorem6.lean`, and the bound is stated with `verts E` (non-isolated vertices), which is stronger than the n used here, so it is fine. Citing only Theorem7.lean suggests a conditional result | "(Lab/HenningYeo/Theorem6.lean and Theorem7.lean)" |
NIT | `README.md` 30–34; `results/n25/RESULTS.md` 5–9 | These are stale. The README's v1.3 paragraph has "L016, not independently reproduced" and "only n = 29 is open". `results/n25/RESULTS.md` has "Open: n = 29 only" and "f(26) = 15 (… Turcotte)", a claim round 1 removed from the paper | Mark them as historical, or update |

**Count: BLOCKER 2, SHOULD 7, NIT 5. Verdict: FAIL** (both BLOCKERs are outside `main.tex`: the release metadata and README
still claim what the paper retracted. `main.tex` alone has 0 BLOCKER).

Checked and sound (no finding):
- Section 2. Ma–Tang Lemmas 2.3, 2.4, 2.5, 5.2 and Thm 5.3 say what is used. Thm 5.3 is "linear, 3-uniform, no F7
  subhypergraph ⇒ 17τ ≤ 5n + 3m", with no degree or connectivity hypothesis. Facts (i) and (ii), the degree cap 3d ≤ s + 12
  and every cap value are correct.
- Completeness of the minimum-degree chain (a vertex of degree ≤ 2 exists by (i)) and of the maximum-degree chain: every filter
  is a necessary, isomorphism-invariant property of H_k, and the exact τ rule is correct in both directions. Implementation:
  the window DP matches the text, and the NP split partitions the choices of first pair. Every progression hypergraph of a real
  set with the target parameters therefore reaches the top level, given correct code and complete levels. That proviso is the
  open point at n = 27 (single unlogged pass for levels 1–23) and at n = 29 (lost build).
- Section 3.3, both directions. Coincidences among four points arise only from a progression or from a + d = b + c, and the
  other-middle edge forms lie in W ± 3(x_b − x_a). Injectivity of μ is implied by the forbidden forms, so restricting to SDRs
  loses nothing. The mod-p screen errs only toward not pruning, and the Hadamard/Bareiss bounds hold.
- Upper bounds: the 25-point witness and the 29-point witness (Gill minus 38,930,218) pass; f(27) ≤ 16 is cited to Turcotte.
- Priority in `main.tex`: every date, commit and status for Turcotte (L004, L007–L014, L016 / PR #7, L023, the experiment folder,
  616de8aa, 9ea13d70, b923512e, e4954171, 9db8f29b) and OPL (757-5/12/13/14, PR #312/#351/#835, "pending") matches the sources.
  No novelty word ("new", "first", "to our knowledge") about any f(n) remains in `main.tex`, and the title and abstract do not
  imply a new value. No sentence in `main.tex` uses Computational result 4 as a proof.

## Strongest argument that Corollary 6 is unsupported

Corollary 6 is printed as a corollary, so as a proved statement, but at n = 29 nothing it cites is a proof. Turcotte's
27 October n = 29 work is an unrefereed experiment folder; the certificate L029 his journal "commissioned" was never written,
and the branch has had no commits since 27 Oct. OPL's claim 757-14 is internally audited only, never states f(29), and comes
from an engine built to reproduce Turcotte's cell lists, so it may share his method's blind spots. This paper's own run is
demoted to "evidence, not a proof": its levels 1–26 came from a lost build, and maxchain8 took over 2,815 level-27 blocks
without reading them. So "the smallest set below 4/7 has exactly 30 points" rests on two unrefereed computations of one
method. It should be stated as conditional.

## Do the round-4 fixes hold?

Read after the pass above; checked against `main.tex` at HEAD 2dd0907, the README and the code.

- **Held.** BLOCKER 1, Turcotte's n = 29 called "journal entry". main.tex 96–104 and [Tu2026c] (ref list) now describe
  `experiments/20261027-0340-induction-n28-n29-f25` (192-cell closure, non-pruned validation, count file + sha256, no
  certificate) and cite 616de8aa and 9db8f29b. The abstract (35–36) says "unrefereed computation released with its data and
  provenance". I opened the folder's files through the agent pass and the L023 file myself.
- **Partly held.** BLOCKER 2, Theorem 4 unproven. In main.tex it now reads "Computational result 4" (159–164), with the
  block-takeover mechanism stated (168–182). The title (13–15) says "partial check at n = 29", and Cor. 6 cites Turcotte and OPL
  with CR4 as "supporting evidence only" (200–202). Not done: the clean rerun, and the record-count header in `read_level`
  (`chain.cpp` 305–312 still reads to EOF). Failed outside the paper: CITATION.cff and README still present f(29) = 17 as
  ours and proved (my BLOCKERs 1–2), and Cor. 6 is still stated without conditions (my SHOULD).
- **Held.** SHOULD, 757-12 audit status. main.tex 108–110: "internal audit: pass, conditional on Turcotte's inequality, PR #312,
  … removed by claim 757-13, PR #351; the ledger entry itself still reads 'pending'". Matches `ledger/audits.md`.
- **Held.** SHOULD, I11 alone does not settle n = 23. Abstract 31–33 and main.tex 81–83 now speak of a window-cell induction
  with separate exclusions, naming (23,21,10).
- **Partly held.** SHOULD, "three computations". main.tex 573–575 adopted "two at n = 23". But OPL's engine reproduces Turcotte's
  n = 23 cell lists (my SHOULD).
- **Held.** SHOULD, n ≤ 27 and n = 28 credit. main.tex 145–146 ("and, unrefereed, for n = 28 and 29 on 27 October") and 103
  ("L023 already concludes that no (4,5)-set with at most 28 points …"). Matches L023 Corollary 5.
- **Held.** SHOULD, f(29) inferred from OPL. Header of CR4 (159–160): "is implied by claim 757-14", and main.tex 112–113: "the
  ledger does not state f(29) explicitly".
- **Held.** SHOULD, HY-free command lines. `n16-hyfree-rerun.txt` and `n20-hyfree-rerun.txt` record the command, commit and
  build, and main.tex 334 and 351 cite them. Rerun here: same class counts.
- **Partly held.** SHOULD, exception list (a)–(c). n = 25 splits and the 87,093 control families are now listed (606–610).
  Still missing: build 1f61ada and the EA2026/SAT type matches (my SHOULD).
- **Held.** SHOULD, hashes only for comparing a rerun. main.tex 126–127 and 463–465.
- **Held.** NITs. L014 dates (main.tex 80–81: "17 October … 18 October … merged 20 October"); "d_k at most the cap" in §3.2
  (main.tex 290); Table 4 row 2 starts with 47,807 (main.tex 490); `n14-types-vs-turcotte.txt` header says Table 5;
  witness written as 1,000,000,000 (main.tex 404).
- **New in this round.** Previous rounds checked the paper, not the release metadata. `CITATION.cff` was never corrected,
  although the paper cites the archive it feeds. Lesson carried forward: grep every file the paper or the archive ships
  (README, CITATION.cff, every `results/*/RESULTS.md`) for each retracted claim, not only `main.tex`.
