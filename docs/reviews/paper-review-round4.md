# Paper review, round 4 (hostile referee, 6 Dec 2026)

Read: `paper/main.pdf` (pdftotext), `paper/main.tex` (HEAD f7dd4ab), `results/`, `code/`, `docs/number-trace.md`.
Rounds 1–3 and the polish report were read only after this pass was written (last section).

Reruns done here (6 Dec 2026, Apple M5):
- `cd code && python3 l023_vs_n25.py ../results/n25/turcotte-L023-X.txt ../results/n25/final.txt`: exit 0,
  output identical to `results/n25/l023-vs-ours.txt` (X0..X5 ↔ lines 4146, 4147, 4145, 4252, 3773, 3772).
- `results/n25/witness_check.py` on `witness29.json` / `witness25.json`: (4,5) True, h = 17 / 15.
- `code/dense_check.py results/n29/final.txt`: 172 of 172 with max e(S) − |S| = 0, as stated.
- Table 5, the SAT set and the EA2026 set: each 14 points, (4,5), 12 progressions, h = 8; the nine
  Table 5 hypergraphs are pairwise non-isomorphic (networkx); SAT set = type 6, EA2026 set = type 8.
- Recomputed sums: n = 23 DFS nodes 61,863,808 over 86,094 U; 152 + 85,942 at k = 23; `sample200` 200 rows,
  11,838,299; `rf-special` 19 rows, 2,590,904; `rf-sample300` 300 rows, 25,399,141; `rf29` 172 rows,
  140,090,802, 0 realisable, all agree. n = 25: first-run (`n25.log` + `n25b.log`) and second-run
  (`r25.log`) level lines identical at all 25 levels (raw counts and times stripped). Tables 1–4, the
  n = 16/18/20/22 level counts and the n = 18 capped-vs-HY-free counts match the logs.
- Henning–Yeo arithmetic by hand: shape table for n ≤ 24, m ranges, every degree cap (3d ≤ s + 12),
  n = 25/27/29 ranges, n = 26/28, 8/15 consequences, F7 and 5/9 arithmetic: all correct.
- Code read: `chain.cpp` (has_f7 = F7 as a subhypergraph, SDR by Kuhn, `mt_rec` returns every minimum
  transversal, nauty on the incidence graph with two cells) and `maxchain.cpp` (window DP, d ≥ Δ(parent),
  touched-vertex rule, exact τ rule, NP split on the first pair, CHUNK blocks). Section 3.2 is implemented
  as written.
- Public sources (GitHub API, 6 Dec 2026): Turcotte's two branches, OPL ledger and `ledger/audits.md`,
  teorth 5b history, Zenodo records of Gill, Choi, Clark; Ma–Tang v2 Thm 5.3 and Lemmas 2.3–2.5, 5.2.

## Findings

SEVERITY | where | what is wrong | exact fix
---|---|---|---
BLOCKER | main.tex 92, 524–528, 535–537, 579 ([Tu2026c]); abstract 31–33 | Turcotte's n = 29 work is described as "journal entry, no certificate" / "his journal entry, without a certificate" / "Turcotte's journal". On the same branch, `experiments/20261027-0340-induction-n28-n29-f25/` (27 Oct 2026, 03:10–11:10 UTC) is a documented computation with released data: README "I11 holds on C for n = 29: YES … every 29-point (4,5)-set has h ≥ 17", `PROVENANCE_29.md`, `needed_cells.json`/`results.json` (closure of 192 cells with counts and provenance), exported list `lists/cell_29_27_13_D3.txt` (0 classes, sha256 in `lists_sha256.txt`), a non-pruned validation re-run (`validate/val_output.txt`). It is labelled "UNREFEREED computation", and an L029 certificate was planned but never written. Calling it a journal entry understates Turcotte's priority evidence. Together with "ours is a third, independent computation with released data" (38, 101–102, 178), it suggests that only this paper released data | Replace "journal entry, no certificate" with "an unrefereed computation with its data and provenance (`experiments/20261027-0340-induction-n28-n29-f25/`, I11 on C at n = 28 and 29, top cell (29,27,13,3) empty; no certificate)". Add that folder and its commit to [Tu2026c]. Drop "with released data" as a distinguishing phrase, or say "as do Turcotte's experiment folders" |
BLOCKER | Thm 4 (main.tex 141–148), Cor. 6 proof, title (12–13), abstract 38–42 | Theorem 4 is stated as a theorem with a proof. Its completeness rests on levels 1–26 and on all level-27 blocks but block 0, written by `maxchain7`, whose source and binary are gone. There is also a concrete mechanism nobody has checked. `maxchain8` took over maxchain7's block files in `out29/ck27_np16_c100000/` on existence alone (`maxchain.cpp:255`, `if (access(f, R_OK) == 0) continue;`). `read_level` (`chain.cpp:305–312`) reads records up to EOF, with no count, header or checksum, so it accepts a truncated block without a sound. `n29d.log` shows level 27 merged in 31 s, so every one of the ≈2,816 blocks except block 0 came from maxchain7 unread. Nothing shows that maxchain7 used the same task → block map (t = parent·NP + part, block = t / CHUNK), the same first-pair split, or the tmp + rename write. The paper says only that "the behaviour of maxchain7 cannot be checked"; this is the specific way a parent can be lost silently. No second code covers levels 26 → 27 → 28, which is not what "verification for all n ≤ 29" (title) promises | Run the planned clean rerun with `code/maxchain.cpp` at a fixed commit before submission (≈32 h, 80 threads) and compare its level counts and sha256 with `levels-n29.txt` / `level-sha-n29.txt`. Until then, state Theorem 4 as "Computational result (pending a rerun with released code)". In Cor. 6, cite n = 29 to Turcotte and [OPL26b] with this paper as supporting evidence only. Add a length/record-count header to block files so `read_level` rejects truncation |
SHOULD | main.tex 96, 572 ([OPL26b]) | "claim 757-12 … internal audit pending". `ledger/audits.md` (OPL, 29 Nov) has "Claim 757-12 … **pass, conditional on the outside I11** (PR #312, 5f6acf9)". The 757-13 audit (PR #351, pass) then removes the outside dependency. Only the claim entry in `ledger/erdos-757.md` still says "pending" | "internal audit: pass, conditional on Turcotte's I11 (PR #312), the condition removed by claim 757-13 (PR #351); the ledger entry itself still reads 'pending'" |
SHOULD | abstract 30–31, main.tex 78 | "All five were first ruled out … through an induction on the inequality 11τ ≤ 3n + 2m". At (n, m) = (23, 21), I11 allows τ = 10 (11·10 = 110 ≤ 69 + 42 = 111), i.e. h = 13 < 4/7·23. So I11 alone does not exclude (23,13); Turcotte's L014 needed separate cells, as L023 does at (25,23,11). The sentence makes I11 carry n = 23 | "…through a window-cell induction on 11τ ≤ 3n + 2m together with separate exclusions of the cells it leaves open ((23,21,10) in L014)". Check the L014 cell name against L014 before printing |
SHOULD | main.tex 524–527 (Discussion) | "Three computations by two methods … agree in outcome on every size n ≤ 29 where Henning–Yeo allows a ratio below 4/7". The parenthesis names only Turcotte for n ≤ 24 and n = 27. OPL's 757-13 (I11 for n ≤ 28) settles n = 16–22 and 27, but not n = 23 (see the previous line), and the paper cites no OPL n = 23 cell claim. At n = 23 only two computations are documented | "agree in outcome on every such size: three computations at n = 16–22, 25, 27, 29 (Turcotte, OPL 757-13/12/14, ours), two at n = 23 (Turcotte L014, ours)", or drop "three" |
SHOULD | main.tex 128, 100 (Prior work) | "Turcotte's inequality, proved for n ≤ 27": the same branch also has I11 at n = 28 (`616de8aa`, 27 Oct 05:52 UTC, unrefereed, in the experiment folder above). L023 itself concludes that no (4,5)-set with at most 28 points beats 4/7, and that the first sizes not excluded are n = 29, 30. Neither fact is credited | Add "(and, unrefereed, n = 28 and 29 on 27 Oct [Tu2026c])"; in Prior work: "L023 already concludes that no (4,5)-set with ≤ 28 points has ratio below 4/7" |
SHOULD | Thm 4 header (main.tex 141–142), abstract 33 | "independently, through 11τ ≤ 3n + 2m at n = 29, [OPL26b]": the OPL ledger never states f(29) = 17. Claim 757-14 states I11 for n = 29, 30 and "Conjecture A for every (4,5)-set with at most 30 points". f(29) = 17 is this paper's inference (correct: 11τ ≤ 141 ⇒ τ ≤ 12) | "independently implied by claim 757-14 of [OPL26b] (I11 at n = 29; the ledger does not state f(29) explicitly)" |
SHOULD | abstract 37, main.tex 291, 307; main.tex 549–556 (exceptions) | "n = 16, 18 and 20 do not use the Henning–Yeo bound" rests on HY-free runs with "trivial cap". `results/n18-23/n16-maxchain-log.txt` and `n20-hyfree-log.txt` hold no command line, so `results/` does not show the degree cap used (only `docs/reviews/maxchain-review.md` says DCAP 9 for n = 20; nothing gives one for n = 16). The window lines show MMIN = 0, but a cap of 5 would give the same window. The n = 18 rerun file does record its command. The exceptions list omits this | Rerun both (seconds) with `code/maxchain.cpp` at HEAD, printing the command line (`maxchain 16 0 14 7 7`, `maxchain 20 0 18 9 9`), commit the logs and cite them. Otherwise add them to the exceptions list |
SHOULD | main.tex 549–556 (exceptions) | The list of numbers without a log is still incomplete. (a) The HY-free n = 16 / n = 20 parameters (line above). (b) n = 25 "on different machines with different splits of the work … the second time with every worker's exit status checked": `n25.log`, `n25b.log` and `r25.log` record neither NP/CHUNK nor the machine. (c) The four min-degree-chain control families (87,093 classes) exist only as a table in `results/RESULTS.md` (Oct 2026), with no raw output | Add (a)–(c) to the list, or commit the logs |
SHOULD | main.tex 40, 111, 551–552 | "sha256 hashes of levels 23–29" (n = 29) are hashes of files nobody else holds. A reader cannot check them; they only let a future rerun be compared | Say once: "(the level files are not deposited, so these hashes serve only to compare a future rerun)" |
NIT | main.tex 76–77 | "dated 17 October 2026 (n ≤ 22) and 20 October 2026 (n = 23)": L014 was submitted 18 Oct 00:29 UTC and merged (PR #4) 20 Oct 19:14 UTC | "submitted 17 Oct (n ≤ 22) and 18 Oct (n = 23; merged 20 Oct)" |
NIT | main.tex 249–251 (§3.2) | The window rule lists m_{k−1} = m_k − d_k, 3m_k ≤ d_k k, m_k ≤ k − 2 but not d_k ≤ cap, which the code uses (`build_windows`) and which completeness needs (Δ(H_k) ≤ Δ(H)) | Add "d_k ≤ the cap" |
NIT | Table 4, row 2 (main.tex 443) | k = 23 entry "–": the row starts from the 47,807 classes dropped at k = 23 | Put 47,807 in that cell |
NIT | `results/n14-types-vs-turcotte.txt` header | "the 9 types of Table 3 of the paper": it is Table 5 | Fix the header |
NIT | PDF p. 6 (witness 25) | pdftotext renders 10⁹ + 7919B as "109 + 7919B", so anyone reading the text layer gets a wrong set | Write $1{,}000{,}000{,}000$ |

**Count: BLOCKER 2, SHOULD 8, NIT 5. Verdict: FAIL.**

Checked and sound (no finding):
- **Section 2.** Lemmas 2.3/2.4/2.5/5.2 and Thm 5.3 of Ma–Tang say what is used. Thm 5.3's hypotheses are exactly "3-uniform, linear, no subhypergraph F7", and `has_f7` tests F7 as a subhypergraph, so the filter is sound. Fact (i), the degree cap and every cap value are correct, and c = inf f(n)/n is Ma–Tang Thm 1.5.
- **Completeness of both chains as arguments.**
- **Section 3.3, both directions.** Coincidences among four points come only from a progression or a + d = b + c. The edge forms with the other middles are in W ± 3(x_b − x_a). A generic point of the solution space works for the converse.
- **Rank test.** The mod p screen errs only toward not pruning, and every prune is checked exactly. The Hadamard bounds hold.
- **Upper-bound witnesses; Cor. 6 arithmetic.**

## Strongest argument that Theorem 4 (f(29) = 17) is unproven

The top level dies three times over, so Theorem 4 fails only if a class is missing from level 29. Such a class would have to be missing from level 27 or below, and those levels come from a binary that no longer exists. The released code does not make the gap safe: when maxchain8 resumed, it took over every level-27 block file maxchain7 had left in `ck27_np16_c100000/` because the file existed (`access()`, `maxchain.cpp:255`). `read_level` then reads records up to EOF, so a truncated block, or one built from a different task → block map, merges silently. This is the failure mode of Remark 8: an earlier empty n = 23 top level came from a silent code defect. The independent generator checks only 28 → 29. Turcotte (27 Oct) and OPL (30 Nov) agree only in outcome, with unrefereed computations of a different method. That makes the result plausible, not proven by this paper.

## Do the round-3 fixes hold?

Read after the pass above; checked against main.tex at HEAD (f7dd4ab).

- **Partly held.** BLOCKER, OPL credit missing. [OPL26b] exists (572) with claims 757-5/12/13/14, commits and UTC times. It is in the abstract (33–34), Prior work (93–100), the Thm 3/4 headers (132, 141–142), Cor. 6 (157) and the Discussion (524). Two new defects:
  - The 757-12 audit status is misreported as "pending" (my SHOULD).
  - The f(29) inference is attributed to OPL as if stated there (my SHOULD).
  - PR #570 still does not credit OPL, and the paper says so (71–72).
- **Held.** BLOCKER, n = 18 counts. Lines 296–299 now read "same counts at k = 14, 15, 17, 18 (245 instead of 250 at k = 16)". This matches `n18-rerun-capped-vs-hyfree.txt`, rechecked here.
- **Partly held.** BLOCKER, "complete proofs with released data". The phrase is gone. Abstract 38–42 and §4 (412–419) state the release scope and that no rerun exists. But Theorem 4 is still a theorem, the title still says "verification for all n ≤ 29", and the rerun was not done. My BLOCKER 2 adds the unverified block import.
- **Held.** SHOULD, Discussion n = 29 sentence. Lines 535–538 carry the round-3 wording ("two unrefereed computations…"). It now inherits the "journal" mischaracterisation (my BLOCKER 1).
- **Partly held.** SHOULD, "Three computations by two methods". Lines 524–525 adopted the text, but it overclaims at n = 23 (my SHOULD).
- **Held.** SHOULD, L023 status. Lines 90–92 and [Tu2026c] 579 give the two referee runs, the ledger absence, the declared gap and the L013 dependence.
- **Held.** SHOULD, Table 4 rows. Lines 441–443 and the caption 448 are fixed. Remaining: the "–" (NIT).
- **Held.** SHOULD, n = 29 splits. Lines 401–411 cover split27b, the killed helper, tmp + rename scoped to maxchain8, and maxchain7 unknown. Not covered: the existence-only import of maxchain7's blocks (my BLOCKER 2).
- **Held.** SHOULD, n = 20 split/merge control in the exceptions list (553).
- **Held.** SHOULD, l023 command (347–349). The rerun here reproduces the output.
- **Held.** SHOULD, "level hashes" scope (111). See my SHOULD on what those hashes can show.
- **Held.** NITs:
  - controls families (500–503);
  - HY Lean reference (203–204);
  - the 19-class sentence (345–347);
  - Table 1 caption;
  - F7 edge list (199).
- **Lesson carried forward.** Round 3 found OPL by reading every cited repository's history. Round 4 found that reading only commit messages and the ledger is not enough: Turcotte's n = 29 evidence sits in an experiment folder whose commit message says "journal". For every claim credited to someone, open the files the commit touched, not only its message.
