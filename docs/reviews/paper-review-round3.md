# Paper review, round 3 (hostile referee, 6 Dec 2026)

Read: `paper/main.pdf` (pdftotext), `paper/main.tex`, `results/`, `code/`, `docs/number-trace.md`.
Rounds 1–2 and the polish report were read only after this pass was written (last section).

Reruns done here (6 Dec 2026, Apple M5):
- `code/l023_vs_n25.py results/n25/turcotte-L023-X.txt results/n25/final.txt`: 119 s, output
  byte-identical to `results/n25/l023-vs-ours.txt` (the paper's "~80 s" invocation without arguments
  crashes with IndexError: it needs both paths).
- `results/n25/witness_check.py` on `witness29.json` and `witness25.json`: both (4,5), h = 17 and 15.
- `code/dense_check.py results/n29/final.txt`: 172 of 172 with e(S) = |S|, as stated.
- Table 5 sets, the SAT set, the EA280 set, the Ma–Tang set: each 14 points, (4,5), 12 progressions,
  h = 8; h(B) = 7 for B = A14 \ {454, 500, 526}.
- Sums recomputed: n = 23 DFS nodes 61,863,808 (86,094 U); `sample200` 11,838,299; `rf-special` 19 rows
  2,590,904; `rf-sample300` 25,399,141; `rf29` 172 rows 140,090,802, 0 realisable; n = 23 top level
  152 (m = 20) + 85,942 (m = 21). All match the paper.
- Henning–Yeo arithmetic (shape table, m ranges, every degree cap, n = 24/26/28 cases): recomputed by
  hand, all correct. Window lines in every log are consistent with the stated caps (n = 23: cap 6,
  window k = 22 starts at 19 − 6 = 13; n = 25: cap 6; n = 29: cap 5; n = 20/22: cap 4).
- Ma–Tang v2 (arXiv HTML) re-read: Lemmas 2.3, 2.4, 2.5, 5.2 and Thm 5.3 say what Section 2 says;
  Thm 5.3 hypotheses are exactly "3-uniform, linear, no subhypergraph isomorphic to F7"; Thm 1.5 gives
  c = inf f(n)/n. Henning–Yeo original not read (paywalled); its Thm 7 with these hypotheses is
  formalised in Lean in open-problems-lab (`Lab/HenningYeo/Theorem7.lean`).

## Findings

SEVERITY | where | what is wrong | exact fix
---|---|---|---
BLOCKER | abstract (main.tex 28–39), Prior and parallel work (69–93), Thm 3/Thm 4 headers, Cor. 6 (141), Discussion (485–496) | Credit missing for a third, dated, independent claim of f(25) and of the n = 29 case. Open Problems Lab (GitHub kyleglsn22-spec/open-problems-lab, the repository the paper already cites as [OPL26]) committed `a9633e34` (29 Nov 2026 15:51 UTC) "cell (25,23,11) is empty, so f(25) = 15 (claim 757-12)": own window-cell engine, 6 classes of (25,23,11), Δ ≤ 4, none realisable; `7cd37ba9` (29 Nov 21:11 UTC) claim 757-13, I11 on class C for all n ≤ 28 by its own engine; `5a622e36` (30 Nov 00:34 UTC) claim 757-14, I11 for n = 29, 30, "Conjecture A (9τ ≤ 3n + m) holds for every (4,5)-set with at most 30 points", which gives h ≥ 17 at n = 29, i.e. f(29) = 17 with Gill and the full content of Cor. 6. All three predate our runs (4–5 Dec). The same repository also has a Lean proof of f(20) = 12 and f(22) = 13 (`8f8a0ff8`, 29 Nov, claim 757-5). The paper cites commit 83a4440 of that repository (29 Nov 18:58 UTC, three hours after a9633e34) only for 9001/17000 and 5/9 | Add a bib entry [OPL26b] (ledger `ledger/erdos-757.md`, claims 757-5, 757-12, 757-13, 757-14, commits a9633e34, 7cd37ba9, 5a622e36, 29–30 Nov 2026, "internal audit" status as stated there). Abstract: "…f(25) = 15 and f(29) = 17 (27 October 2026); the Open Problems Lab reported f(25) = 15 and the inequality I11 for n ≤ 30 with its own code on 29–30 November." Thm 3 header: "computed first by Turcotte [Tu26c]; independently [OPL26b]". Thm 4 header: same, noting OPL's route is I11 at n = 29. Cor. 6 attribution: add [OPL26b]. Prior work: add the Lean proof of f(20), f(22). Discussion: "three computations" (see the Discussion line below). Also correct PR #570 on the 5b page, which credits only Turcotte |
BLOCKER | main.tex 277–279 (p. 5, n = 18) | "the capped run (m = 16, Δ ≤ 4) has the same level counts" is false. `results/n18-23/n18-rerun-capped-vs-hyfree.txt`: k = 16 has 250 classes without HY (m10/t6: 244) and 245 capped (m10/t6: 239); k = 14, 15, 17, 18 agree. The finals agree (sha256 f6d9d03d…) | "the capped run (m = 16, Δ ≤ 4) has the same counts at k = 14, 15, 17, 18 (245 instead of 250 at k = 16) and returns the same three classes" |
BLOCKER | abstract (main.tex 35) and 87 | "For n = 25 and n = 29 we give complete proofs with released data" / "give complete proofs, with data". For n = 29 the released data are the top level, the level log and hashes of levels 23–29; the levels themselves are not deposited (line 95), levels 1–26 and the level-27 blocks other than block 0 were written by a build (`maxchain7`) whose source was not kept and whose binary was not hashed, and no rerun with the committed code exists (lines 380–383, 505–508). A reader cannot check, or regenerate with the code that produced them, the levels on which Theorem 4's completeness rests. The phrase is unsupported as written | Either rerun n = 29 with `code/maxchain.cpp` at a fixed commit (~32 h on 80 threads) and release the level files or their hashes from that run, or change both places to "computer-assisted proofs; for n = 29, levels 1–26 come from an uncommitted build (Section 4)" and drop "complete … with released data" |
SHOULD | main.tex 494–495 (Discussion) | "At n = 29 the levels below the top remain the one link checked by neither a second code nor a published certificate of the other method." OPL's claim 757-14 (30 Nov) is a second, separate code that finds the n = 29 negative-slack I11 cells empty (Turcotte's journal entry of 27 Oct likewise). It is not a certificate and not our levels, but the sentence reads as if no other computation covers n = 29 | "At n = 29 our levels below the top were computed once (by a partly uncommitted build); the outcome agrees with two unrefereed computations of the other method (Turcotte's journal, 27 Oct; Open Problems Lab claim 757-14, 30 Nov), neither of which is a published certificate" |
SHOULD | main.tex 485–486 | "Two independent methods, Turcotte's and ours, now agree" omits the OPL engine (which, by its own description, reproduces Turcotte's 144 published cell lists, so it is a second implementation of his method) | "Three computations by two methods (Turcotte's and the Open Problems Lab's window-cell inductions, and our deletion chains) agree…" |
SHOULD | main.tex 85, 491, 533 ([Tu2026c]) | L023 is called "unrefereed". The branch holds two referee runs on it, 27 Oct 10:39 UTC (NEEDS-WORK) and 10:50 UTC (ACCEPT WITH FIXES, stating f(25) = 15 "must not be recorded as [verified]" until the gap is recomputed); L023 never entered the ledger. The "one declared gap" is not described: 5 cell lists in the max-degree-3 subtree computed once by unrefereed runs. L023 also rests on L013 (I11 for n ≤ 26) to exclude m = 21, 22 | "(submitted 27 Oct; two AI referee runs the same day, one needs-work, one accept-with-fixes; not in his ledger; declared gap: five cell lists of the Δ = 3 subtree computed once; m = 21, 22 excluded via L013)" |
SHOULD | Table 4 (main.tex 406) and 393–398 | Row "without filter" is not a run without the filter: its k = 23 entry 21,056,040 is the filtered level 23 (the unfiltered one has 21,103,847), and its k = 24–26 entries are descendants of the filtered level only. The true filter-free counts at k = 24–26 (union with the 47,807-class catch-up) are not given anywhere | Label the row "filter off from level 24 (from the filtered level 23)", add a row "catch-up from the 47,807 dropped at k = 23: –, 10,102, 131,935, 51,267, 137", and say in the caption that level 27 of the union is 562 |
SHOULD | main.tex 376–378 (n = 29 splits) | The description omits that the 15 slowest level-27 c100 blocks were split a second time into 1,500 one-task blocks (`split27b.sh`, `split27b.log`: "blocks 0..1500 of level 27 written to out29/ck27_np16_c1") and merged back by a second helper while the first helper was killed mid-run. This is the part of the run most exposed to a lost block | "…block 0 of level 27 as 1,000 blocks, of which the 15 slowest again as 1,500 one-task blocks; …" and state that block files are written by tmp + rename (they are: `maxchain.cpp` at d148fd8 lines 135–136, 218–219), so a killed helper cannot leave a truncated block |
SHOULD | main.tex 378 and 505–513 | "after the same procedure gave identical levels on a known case (n = 20)": no log of this n = 20 split/merge test is in `results/` (only the claim in `results/n29/RESULTS.md`). The reproducibility exceptions list (505–513) is therefore incomplete | Commit the n = 20 split/merge log, or add "the n = 20 split/merge control (run notes only)" to the exceptions list |
SHOULD | main.tex 342–347 and the brief "~80 s" | `code/l023_vs_n25.py` needs both input paths; the docstring says `uv run --with networkx python code/l023_vs_n25.py L023.md results/n25/final.txt`; run from the repo root the `from dense_check import` fails unless `code/` is on the path. Rerun here: 119 s, identical output | Give the exact command in the paper or the README: `cd code && python3 l023_vs_n25.py ../results/n25/turcotte-L023-X.txt ../results/n25/final.txt` |
SHOULD | main.tex 95 | "the top-level class lists, logs and level hashes released": n = 27 has no level hashes in `results/n27/`, and n = 29 has hashes only for levels 23–29 | "…and, for n = 25 and levels 23–29 of n = 29, level hashes" |
NIT | main.tex 460–464 (Controls) | "four families for the minimum-degree chain and six for the maximum-degree chain (up to 13 points and 11 edges, 2,474,852 generator classes, none missing)": 2,474,852 is the total of the six max-chain families (`maxchain-vs-brute.txt`); the four min-chain families (87,093 classes, `results/RESULTS.md`, Oct 2026) are separate, and one of them is a subset check (83,549 ⊆ 83,554) | "six families for the maximum-degree chain (… 2,474,852 generator classes, none missing) and four smaller ones (87,093 classes) for the minimum-degree chain" |
NIT | main.tex 184 | The Henning–Yeo statement is taken second-hand ("as stated in [MT2026, Thm 5.3]"); the original was not checked here (paywalled). A machine-checked statement with the same hypotheses exists | Add "and formalised in Lean in [OPL26] (`Lab/HenningYeo/Theorem7.lean`)" |
NIT | main.tex 325–327 | "For the remaining 6 classes, the exhaustive enumeration … gives the same verdict …, as it does on all 19 classes with m = 22 or without such a set": the 6 are among the 19, so the sentence says the same thing twice | "The exhaustive enumeration gives the same verdict on all 19 classes with m = 22 or without such a set (2.6 million assignments) and on 300 random classes (25.4 million)" |
NIT | Table 1 caption (main.tex 264) | Table 1 is the HY-dependent run (13 ≤ m ≤ 14 comes from Henning–Yeo), while the abstract says n = 16 does not use Henning–Yeo; the HY-free proof is the 7-class max-chain run in the text | Caption: "…for n = 16 with the Henning–Yeo range 13 ≤ m ≤ 14; the Henning–Yeo-free proof is the maximum-degree run below" |
NIT | main.tex 179 | "AG(2,3) minus two points" is not Ma–Tang's wording (they give the edge list {012, 034, 056, 135, 246}); it is correct (the third point of the deleted pair's line has degree 3, the rest degree 2) | Give the edge list once, as in [MT2026] |

**Count: BLOCKER 3, SHOULD 8, NIT 5. Verdict: FAIL.**

What I checked and found sound (no finding): Section 2 reduction (each cited lemma says what is used;
fact (i) is Lemma 2.4 applied to the sub-(4,5)-set; HY applies to H − v since linear and F7-free are
hereditary; the degree cap 3d ≤ s + 12 and every listed cap); completeness of the minimum-degree chain
(a vertex of degree ≤ 2 exists, deletion keeps every filter) and of the maximum-degree chain (d_k ≥
Δ(H_{k−1}), d_k ≥ 3m_k/k, the window, the exact τ test, NP and interleaved task splits cover every
parent and every first pair); Section 3.3 in both directions (coincidences among four points are
either a progression or a sum relation; generic point of the solution space); modular screen errs
only toward not pruning, every prune exact; Hadamard bound (2·6^24 > 2^63, so 128-bit is needed and
used); upper-bound witnesses; Cor. 6 arithmetic.

## Strongest argument that Theorem 4 (f(29) = 17) is unproven

The top level dies three times over, so Theorem 4 can fail only through a class missing from level 29
because a parent was lost lower down. This project has had that failure once: the n = 23 run silently
reported an empty top level after an edge-array overflow for m > 18 (Remark 8), and no log flagged it.
For n = 29, levels 1–26 and most of level 27 come from `maxchain7`, a build whose source was not kept
and whose binary was not hashed; it has not been rerun and the levels are not deposited. The second
generator checks only the step 28 → 29 from that stored level. The chain-versus-generator control stops
at 13 points and 11 edges, below m ≥ 19, the cap and the block/merge paths. Turcotte and the Open
Problems Lab agree only in outcome, unrefereed.

## Do the round-2 fixes hold?

Read after the pass above (round 1, round 2, `docs/paper-polish-report.md`); checked against main.tex at HEAD (b53afaa).

- **Held**, BLOCKER 1 (novelty words, credit to Turcotte's branch): no "new", "still open", "settles" or
  "to our knowledge" left (grep of main.tex); title says "independent … verification"; abstract 30–33
  names Turcotte's 27 Oct derivations; Prior work 83–87 has the branch, three commits, L023 status;
  Thm 3/4 headers 117, 126 "computed first by Turcotte"; [Tu2026c] at 533. Only the teorth part is
  **partly held**: PR #570 is open, the 5b page still credits only this work (line 64 says so).
  The credit fix is now itself incomplete: it names Turcotte but not the Open Problems Lab (my BLOCKER 1).
- **Held**, BLOCKER 2 (Discussion "no second method"): 489–493 now states L023 = our six (i)-respecting
  classes; `code/l023_vs_n25.py` and `results/n25/l023-vs-ours.txt` committed, and my rerun reproduces
  the output byte for byte. 494–495 needs the OPL qualification (my SHOULD).
- **Partly held**, SHOULD "every number comes from released code and data": 505–513 now lists exceptions
  (n = 29 maxchain7 levels, n = 27 levels 1–23 and filtered run, wall times), and the n = 18 checks are in
  `results/n18-23/n18-rerun-capped-vs-hyfree.txt`. But the rerun of n = 29 with committed code asked for
  was not done, the n = 20 split/merge control is missing from the list, and the new n = 18 file
  contradicts the sentence it was added to support (k = 16: 250 vs 245; my BLOCKER 2).
- **Held**, SHOULD "full enumeration data released" → 94–96 "top-level class lists, logs and level hashes
  released (the intermediate levels are not deposited)"; parents of the top steps still not deposited, and
  "level hashes" overstates for n = 27 (my SHOULD).
- **Held**, SHOULD "whole risk" → "computational risk … computed once, mostly by a build whose source was
  not kept" (PDF p. 6, n = 29 paragraph).
- **Held**, SHOULD Tao page circularity: line 63–66 says the entry came from PR #557 and credits only this work.
- **Held**, SHOULD "run twice from scratch" → 328–333 "run twice with the same code (the first run resumed
  once from its own stored level 21)"; logs agree level by level (n25.log + n25b.log vs r25.log).
- **Held**, SHOULD 29-point witness: `results/n29/witness29.json`, rechecked here ((4,5), h = 17).
- **Held**, NITs: "with the Henning–Yeo bound" (90); HY cited via [MT2026, Thm 5.3] (184); τ ≥ 12 / τ ≥ 14
  remarks (PDF p. 5–6); 3m_k ≤ d_k k (Section 3.2); "each choice of middle b" (Section 3.3); 32 h "from the
  run notes" (PDF p. 7). **Partly held**: bibliography names are now "as listed in [Tao]" for [SK2026],
  [OPL26], [Ou2026]; the Ouahchi Lean commit is still cited "as listed in [Tao]" rather than located.
- **Failed** (carried from round 2's own lesson): the round-2 priority search scanned every branch of
  Turcotte's repository but not the other repositories on the topic. The polish report (lines 61–62) still
  says no one else stated f(25) = 15 or f(29) = 17 before 4 Dec; Open Problems Lab did on 29–30 Nov in a
  repository the paper already cites. Lesson for round 4: for every repository cited in the bibliography,
  read its commit history on the topic, not only the commit cited.
