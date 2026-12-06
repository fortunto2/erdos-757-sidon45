# Referee report, round 9 (hostile; written before reading rounds 1-8 and the polish report)

Read: `paper/main.pdf` / `main.tex` (748 lines, 6 Dec 2026), README.md, CITATION.cff, every
`results/**/RESULTS.md`, `code/history/README.md`, `docs/number-trace.md` (spot-checked, not trusted).
Outside: hturcotte1/Erdos-757 (both branches, fresh clone: journal at e4954171, L017, L023 and its
referee/scout files, L012/L014/L016, `results/LEDGER.md`, experiment folder
`20261027-0340-induction-n28-n29-f25` incl. README, PROVENANCE_29.md, needed_cells.json,
val_output.txt); kyleglsn22-spec/open-problems-lab (ledger, audits, crosscheck_outside.log, TIGHT.md,
verify_i11_n3_27.log); teorth PR #570 (`gh pr view`, `gh pr diff`, body and comments), PR #557, live
5b page; Zenodo 24867307, 24822088, 24888792, 23494596 (API); Choi, Gill, Clark records;
erdosproblems.com/757; superduperai.co.

## Reruns (all on this Mac, 6 Dec 2026)

| What | Result |
|---|---|
| `l023_vs_n25.py` | identical to `results/n25/l023-vs-ours.txt` ("RESULT EQUAL", same bijection) |
| `witness_check.py` on witness25/27/29 | (4,5) True, h = 15 / 16 / 17 |
| `maxchain 16 0 14 7 7` | level lines identical to `n16-hyfree-rerun.txt` (7 classes, m14/t7) |
| `maxchain 20 0 18 9 9` | class counts and (m,τ) histograms identical to `n20-hyfree-rerun.txt`; raw at k=18 434 vs 452 (raw is split-dependent) |
| `maxchain 20 18 18 9 4` | 47/528/2712/282/17/0, histograms identical to log; raw at k=18 433 (log 541, header 442) |
| `maxchain 22 20 20 10 4` | every level line identical to `n22-maxchain-log.txt`, raw included |
| `maxchain 18 0 16 8 8`, `18 16 16 8 4` | 41/280/250/80/3 and 41/280/245/80/3, as in the text |
| `controls14_types.py`, `hyfree14_types.py` | identical to `n14-controls-types.txt`, `n14-hyfree-types.txt` (61 classes, 9 realisable, one per type) |
| `rt` on `catchup-final.txt`, `indep27-prefilter.txt` | identical per-class lines; 12,937 and 5,472 exact checks, 0 false alarms |
| `dense_check.py` on n25/n27/n29 final, prefilter, catch-up | 4562+6 (hist −2:6, −1:1017, 0:3545); 562 (−1:132, 0:430); 172 (0:172); 10 (0:10); 137 (−1:62, 0:75) |
| `code/history/` extension step | `build_windows`, `extend_max` identical in all four builds; `pick` differs only by the NP first-pair line from 53baa39 on. Claim holds |
| sums | rt-n23 col. 3 = 61,863,808; FLINT n29 = 140,090,802; n25 special 2,590,904 (19), sample 25,399,141 (300); n23 sample 11,838,299 (200) |
| HY shape table and degree caps | recomputed for n ≤ 30: exactly the shapes and caps of §2, §4 |

## Findings

SHOULD | main.tex 117-122, 261-264, 670-671; README.md l. 24-25; CITATION.cff l. 17-18; results/n27/RESULTS.md l. 10-11 | The paper says Turcotte's n = 29 computation closes the cell (29,26,13) "by his L017, Theorem 1(e)", a lemma with two AI referee runs, and the proof of Cor. 6 repeats this. The computation's own provenance, which [Tu26c] cites, says otherwise. `PROVENANCE_29.md` l. 8 reads "(29,26,13) -4 are excluded by the counting bound 3m <= dmax*n (dmax = floor((s+8)/2) = … 2 …; e.g. (29,26,13): 78 > 58)". It attributes the bound to `arith_base.py` = "L016/L013 arithmetic", and README l. 10 of the folder agrees. Only the journal entry at e4954171 names L017. Two routes are in Turcotte's record, and the paper reports only the weaker-refereed one as "how" the cell is closed. | Write: "the first is excluded in the computation's provenance by the counting bound $3m\le d_{\max}n$ of his L013/L016 arithmetic ($d_{\max}=2$, $78>58$); his journal closes it instead by L017, Theorem 1(e) (two AI referee runs, K64); both need the inequality at $n=28$". Make the same change in Cor. 6's proof, the Discussion, README, CITATION.cff and n27 RESULTS.md.

SHOULD | main.tex 656-657 (Discussion, "at $n=27$ two (Turcotte's L016; claim 757-13)") | OPL never states f(27) = 16. Its LITERATURE.md lists "f(27) = 16 (same repo)" as Turcotte's result, and the 757-13 ledger entry states only I11 for n ≤ 28. The exclusion at n = 27 does follow: `verify_i11_n3_27.log` shows "I11 VERIFIED n=27 (7 negative cells, all empty)", and τ = 12 needs m ≥ 26 > 25. It is an inference, though, and the paper flags the same situation for f(29) (l. 141-142) but not here. | Add: "(757-13 implies $f(27)=16$ through $11\tau\le 3n+2m$ at $n=27$; the ledger does not state it)".

SHOULD | main.tex 685-691 ("Code, level data and controls … archived at doi:10.5281/zenodo.23494596"; "The max-closure outputs and the generator-versus-chain control … not yet in the archive") | The concept DOI resolves to v1.5.0 (record 24888792). Its 118 files equal `git ls-tree v1.5.0`. `git diff --stat v1.5.0 HEAD -- results code` shows 42 files the paper cites that are not in it, not only the two named. The missing files include `l023_vs_n25.py`, `turcotte-L023-X.txt` and `l023-vs-ours.txt` (the comparison of §4), `witness27.json` with its check, `witness29.json` with its check, `rt-catchup.txt`, `rt-prefilter.txt`, `dense-check-prefilter.txt`, the HY-free n = 16/18/20 reruns, the n20/n22 rerun headers, the three n = 14 type files with their scripts, and all of `code/history/`. A reader who follows the DOI cannot rerun most of the checks the paper names. | Cut release v1.5.1 (the CITATION.cff version) before submission and cite that record. Otherwise replace the sentence with "files added after v1.5.0 (listed in `git diff --stat v1.5.0`) are on the main branch only", and name the main ones.

NIT | main.tex 74-75 ("for $n=17,19,21$ … (also recorded later in Turcotte's ledger, entries K66 and K70, 27 October)") | K66 is f(21) = 12 and K70 is f(19) = 11. Neither covers n = 17. Turcotte's START_HERE gives f(17) = 10 with no K number. Turcotte's journal (l. 653) also notes that a 21-point set with ratio 4/7 was posted in V3R1T4S PR #406, dated "18 or 25 Oct" there, which may precede [SK26] (23 Oct). | Write "for $n=19,21$ (entries K70, K66)", and check the date of V3R1T4S PR #406; cite it if it is 18 Oct.

NIT | main.tex 121-122 ("accepted by two AI-agent referee runs on 27 October (ledger entry K64) and has no other referee") | L017's STATUS line reads "round 2: two referees ACCEPT, 05:25 and 05:30 UTC; round 1: NEEDS-WORK + ACCEPT WITH FIXES, editorial only; scout …". There were four AI referee runs, and the paper means that none was human. | Write "accepted in round 2 by two AI-agent referee runs after an editorial round 1 (ledger K64); no human referee".

NIT | main.tex 125-126 ("with the twelve large chain cells computed once") | The folder README lists twelve items, one of which is "(21,19,9,3/4)", i.e. two cells. So there are 13 cells, and (26,18,10,3) was finished by hand after its driver was killed. | Write "with the large chain cells listed in its README (twelve items, thirteen cells) computed once".

NIT | results/n25/rf-special.jsonl, rf-sample300.jsonl (cited at main.tex 460-462) | Every record has `"rt": null, "agree": true`, so the per-record "agree" field compares nothing. The paper's "same verdict as the rank test" holds only by reading `rt-n25.txt`, where all 4,568 lines are U. | Either say so in `results/n25/RESULTS.md`, or regenerate with the rt verdict filled in.

Checked and found to match (no finding):
- Every "exactly 30 points" (main.tex 49, 256, 678-680; README 21; CITATION 18; n25/n27 RESULTS) carries the condition f(29) = 17. Line 85 quotes PR #570's unconditional sentence and line 694 quotes Zenodo v1.5.0; both are labelled as theirs.
- No sentence uses Computational result 4 as a proof. No "new", "first" or "to our knowledge" claims any f(n) for this work.
- PR #570 matches in title, head 9e2cf08a, open, body without OPL, "the proof with released data", the f7ec7f67 OPL credit, "both under internal audit", and the unchanged [S2026b] v1.4.0 line.
- PR #557 was merged 5 Dec 16:40Z, and the live 5b page still says "settles n=25 and n=29".
- Zenodo v3 24867307 and v1.5.0 24888792 descriptions are as stated, with no v4 or v1.5.1 yet.
- The OPL shas, times, audits and the "pending" line match. crosscheck_outside.log has (23,21,10,3) 0 and (23,21,10,4) 699. TIGHT.md has 699/0 realisable.
- L023: STATUS, the gap, the 10:39/10:50 verdicts, Theorem 4 $A_{\rm base}\cup(10^9+7919B_{11})$, the subadditivity remark (proof of Thm 4: "K1 … gives f(25) ≤ f(14)+f(11)") and Cor. 5 "at most 28 points" all match.
- L014 C5(c) ("9 of its 11 classes occur"), L012 (699 degree-4 classes, none realised), and L016 (no realisability test, C27 = witness27.json) match.
- The journal entry at 10:55Z states f(29) = 17 and n = 30.
- The superduperai.co text matches the paper's description.

## Count

BLOCKER 0 · SHOULD 3 · NIT 4 → **PASS**

## Strongest argument against the paper

Theorem 3 is stated as this paper's proof (and Cor. 6 leans on it), yet levels 1-24 of n = 25 come
from one implementation. Both runs share `build_windows`/`pick`/`extend_max` (`code/history/`), so a
logic error there is invisible to the "two runs". The second generator checked only 24 → 25; the
edge-by-edge generator reaches only 13 points/11 edges, nowhere near level 20-24. The external
agreement is narrow: L023's six classes match our six (i)-respecting classes, but that is Turcotte's
cell with Δ ≤ 4 inside his class C, a different search over a smaller space. A class with Δ ∈ {5,6}
that our chain dropped at a lower level would never be compared. Nor would a (i)-respecting class
with a different (m,τ) path. What makes f(25) = 15 true is Turcotte's L023 and OPL 757-12. Our
computation adds a third, implementation-dependent confirmation, not a free-standing proof.

## Do the round-8 fixes hold?

- BLOCKER (Cor. 6 is Turcotte's): **held**. main.tex 129-131 quotes e4954171 and says "Corollary 6 is therefore his". The Cor. 6 header (254), abstract 50, README 21-23, CITATION 18-19 and n27 RESULTS 9-10 agree.
- BLOCKER ((29,26,13) and (29,27,13) described): **partly held**. Lines 117-122 now name both cells and say how each is closed per the journal. The experiment's provenance closes (29,26,13) by the L013/L016 counting bound, not L017 (my first SHOULD).
- SHOULD (Thm 5 as Turcotte's, ours a check): **held**. Line 229 "[Turcotte]", lines 233-236 "it is a check, not a second proof".
- SHOULD (witness27 shipped): **held**. `results/n27/witness27.json` matches L016's C27, and the rerun gives h = 16 (main.tex 588-590). It is not in the archived v1.5.0 (my third SHOULD).
- SHOULD (README "How this was made"): **held**, README l. 186-189.
- SHOULD (results/RESULTS.md historical, missing n18-log-partial): **held**, l. 3-6.
- SHOULD (n25 RESULTS superseded verdict): **held**. l. 9-14 strike the f(26) argument and "at least 29".
- NIT (val rerun "stopped while rerunning"): **held**, main.tex 124.
- NIT (split27b.sh l. 25, 13:56:00): **held**, main.tex 206. Verified: the kill line of split27b.sh, and split27b.log.
- NIT (Table 1 caption timings): **held**, main.tex 390 (777 s + 142 s resume; n16-log.txt shows 776.9 s and 142.2 s).
- NIT (4-6 Dec): **held**, main.tex 143.
- NIT (n = 25 level hashes of the second run): **held**, main.tex 155.

Earlier rounds, spot-checked: the block-takeover lines (d148fd8:206, 4951476:255) are correct. The
maxchain.cpp sha256 values a0f62188… (d148fd8) and 38c5246c… (4951476 = HEAD) are correct. The
title's "verification for n ≤ 27" was left on purpose (round 7), and the body now calls the n = 27
part a check, so I do not raise it again.
