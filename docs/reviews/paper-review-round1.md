# Referee report, round 1: `paper/main.tex` (v of 6 Dec 2026)

Hostile pass, written before reading `docs/reviews/`. Format: `SEVERITY | where | what is wrong | exact fix`.

What was checked and held (so the findings below are the complete list):

- **Reduction.** Ma–Tang Lemma 2.3 (h = α), Lemma 2.4 (injective middles, m ≤ n − 2), Lemma 2.5
  (linear) and Lemma 5.2 (F7 = {012,034,056,135,246}, from GL95 Prop. 2.6) match the paper's
  citations (arXiv HTML v2). Ma–Tang Thm 5.3 states Henning–Yeo (their [6, Thm 7]) for linear F7-free
  3-graphs with no other hypothesis. Fact (i) and the degree cap 3d ≤ s + 12 were re-derived.
  `has_f7` tests F7 as a non-induced subhypergraph.
- **Henning–Yeo arithmetic**, recomputed by hand for every n ≤ 29: the shapes, the m ranges, the
  caps, n = 24/26/28, and the 8/15 consequences all match.
- **Chains.** Minimum-degree completeness; maximum-degree completeness (generation rule, window
  DP in `build_windows`, the τ update rule against `extend_max`, d ≥ Δ(parent)); atomic block
  writes (tmp + rename) and worker exit checks in `maxchain.cpp`.
- **Realisability criterion**, both directions, plus the soundness of the modular screen (a prune is
  only ever taken after an exact confirmation, and no leaf survived).
- **Table 5.** All 9 sets, the SAT set and the EA280 set: (4,5), m = 12, h = 8, 9 pairwise
  non-isomorphic types; SAT ≅ type 6, EA280 ≅ type 8. The n = 25 witness: (4,5), h = 15, h(B) = 7.
  All recomputed with my own code (`/tmp/ref`, not in repo).
- **Numbers in the text and tables** against the logs. Every level count in Tables 1–4 and in the
  n = 18/20/22/23 text; 152/85,942; 61,863,808 DFS nodes (summed); 11,838,299; 253,440; 13/4,555;
  1,440,012; 4,562/6/19 (my own max-closure gives the same: 6 classes with max e(S) − |S| = −2);
  2,590,904; 25,399,141; 4/558; 122,801; 47,807/21,103,847 = 0.23%; 172; 27,492; 140,090,802 (summed);
  the 61 → 9 R run at n = 14; 141–569 per type. The sha256 of the final lists match RESULTS.md.
- **My own recomputation on n = 29** `final.txt` (172 classes): τ = 13, linear, F7-free, an SDR
  exists, Δ ≤ 4.
- **Priority.** Turcotte's ledger and PR #7 (dates 17/20/21 Oct; L016 = f(27) = 16; no f(25) or
  f(29) anywhere). The 5b page credits f(25) and f(29) to this work. The Zenodo abstracts of Choi,
  Gill and Clark claim nothing at n = 25 or 29.

## Findings

BLOCKER | main.tex 169–172 (p. 3, §2) | "The n ≤ 18 shape table was first posted by the agent EVO-harishsg … (19 Oct 2026)". Turcotte's certificates L008–L011, public and dated 17 Oct 2026, exclude exactly (16,9), (18,10), (20,11) and (22,12). His ledger row "small-f" (13 Oct, `e757/fn_bounds.py`) already derives every f(n) that Henning–Yeo + m ≤ n − 2 settles. The table is also immediate from Ma–Tang Thm 5.3. "First" is contradicted by dated sources. | Replace with "The same shape table was posted independently by the agent EVO-harishsg on the EinsteinArena forum [EA2026], who also …". Drop "first".
BLOCKER | main.tex 401–402 (p. 6, Controls) | "six for the maximum-degree chain (up to 13 points and 11 edges, 332,157 generator classes, none missing)". This number is not in `results/` or `code/`. Only `docs/reviews/maxchain-review.md` N2 records it, and `docs/number-trace.md` admits as much. | Add the brute-force-vs-maxchain comparison log for the six families to `results/` (one line per family: (k, m, τ), generator count, chain count, missing 0). Otherwise drop the number and say "six families up to 13 points and 11 edges, none missing (review notes)".
SHOULD | main.tex 165 (p. 2, §2) | Henning–Yeo is used for the m range at n = 22, 23, 25, 27, 29 and for every degree cap. The paper never states the theorem it uses: which theorem, and under which hypotheses. Ma–Tang Thm 5.3 cites HY Thm 7 for linear F7-free 3-graphs. Clark (Zenodo 24571312) uses HY Thm 6 "including its strict clause for hypergraphs without exceptional vertices", so the HY paper has more than one statement with different clauses. A reader cannot check the hypotheses from the text. | Write: "Henning and Yeo [HY2021, Thm 7] (as stated in [MT2026, Thm 5.3]): every linear 3-uniform hypergraph with no subhypergraph isomorphic to F7 satisfies 17τ ≤ 5n + 3m. It applies to every subhypergraph of H(A), in particular to H − v." Add one sentence: F7 itself has 17·3 = 51 > 50, which is why the hypothesis is needed.
SHOULD | main.tex 206 (p. 3, §3.2) | "if the parent already meets its bound nothing changes". The parent's own bound is τN − (N − k + 1). Meeting it does not imply that the child meets τN − (N − k). Read literally, the rule is wrong. The code (`extend_max`: `need = !tau_ge(g, tl)` with tl the child's bound) is right. | Write: "if τ(parent) ≥ τN − (N − k), the child's bound holds automatically; if τ(parent) = τN − (N − k) − 1, the child meets it iff no minimum transversal of the parent meets all d new pairs (a transversal of the child that avoids the new vertex must meet every new pair)."
SHOULD | main.tex 85–91 (p. 2, Theorem 1) | The theorem is credited to Turcotte, but its second and third sentences describe what *our* proof uses (the n = 16, 18, 20 runs are HY-free). Turcotte's I11 induction has different dependencies. The theorem statement therefore attributes our proof's dependencies to his result. | Keep only the first sentence and the last ("Combined with Henning–Yeo …") in the theorem. Move the dependency sentences after it: "Our proof of the cases n = 16, 18, 20 uses only …; for n = 22, 23 it also uses …".
SHOULD | main.tex 67 and 136 (pp. 1–2) | "each checked by independent referee runs" / "accepted by three referee runs". Per Turcotte's ledger and PR #7, the referees are Claude-model subagent runs inside his own pipeline. "Independent" suggests human or third-party referees. | Write "each accepted by three AI-agent referee runs recorded in his ledger (including full recomputations for L016)".
SHOULD | main.tex 148–152 (p. 3, Theorem 7) | Theorems 1 and 5 carry "(Turcotte)" in the header; Theorem 7 does not. Its first claim (exactly 12 progressions) is Turcotte's L007 (17 Oct 2026). It is credited only in the paragraph above. | Header: "Theorem 7 (first part: Turcotte [Tu2026, L007])", or split the theorem into the 12-progression statement (credited) and the 9-type classification.
SHOULD | main.tex 69–70 (p. 2) | "lists all 2,910 such sets up to affine equivalence". Turcotte's ledger (L004) says the census was "re-checked by sampling plus consistency checks, not by a second full enumeration". The 9-types-from-his-list remark at 144–146 inherits the same caveat. | Add "(census L004, checked by sampling, not by a second enumeration)". Note that Theorem 7 itself rests on our enumeration, not on the census.
SHOULD | main.tex 306 (p. 5) | "This upper bound also follows from f(26) = 15 [Tu2026]". In Turcotte's repo, f(26) = 15 is a "[derived-here]" line in the README / `fn_bounds.py`. It is not one of the certificates L007–L014 that [Tu2026] names, and no explicit 26-point set appears on the pages cited. | Either cite the exact file and commit for the 26-point set, or delete the sentence: the 25-point witness already proves f(25) ≤ 15.
SHOULD | main.tex 318–333 (p. 5, n = 29) | The n = 29 levels came from a run that was killed and restarted twice (`split27.sh`, `split27b.sh`, `split28.sh`, `n29d.log` "worker 7687 failed … EXIT 4"). Level 27 is a union of blocks from two binaries: `maxchain7` before the 13:56 restart, `mc8/maxchain8` after it. The paper says only "three slow blocks were recomputed", and it gives no commit or sha for either binary. A reader cannot tell which code produced Theorem 4's levels, or whether the released `code/maxchain.cpp` is that code. | Add: "Levels 1–26 and part of level 27 were produced by build X (sha …), the rest by build Y (sha …), which differs only in …; the released maxchain.cpp is Y." Also give the per-level task counts that show every block of levels 27 and 28 was present at merge (1000/1000 c100 blocks, 2000/2000 c10 blocks).
SHOULD | main.tex 322–327 (p. 5, n = 29) | The paper does not say that every one of the 172 top classes contains a vertex set S with e(S) = |S|. I measured this with my own max-closure (networkx, max e(S) − |S| = 0 on all 172). So Theorem 4 needs no linear algebra at all: Ma–Tang Lemma 2.4 kills every class. This matters for judging the proof, because it moves all remaining risk onto the completeness of the enumeration. The same holds at n = 27: all 562 classes have max e(S) − |S| ≥ −1 (430 with 0, 132 with −1). | Add after "None is realisable": "Independently, each of the 172 classes contains a set S of vertices spanning |S| edges, so it violates (i) directly (checked by a max-closure computation)." Add the script output to `results/n29/`. Say plainly in §5 that the only unverified-by-two-codes link for n = 29 is levels 1–28.
SHOULD | main.tex 296–299 (p. 5, n = 25) | "the stored levels 21–24 and the final list are byte-identical". `results/n25/r25.sha` holds only the second run's hashes. The first run's level hashes appear nowhere in `results/`; RESULTS.md only asserts the equality. The final list's sha (03e64fc6…) does match the file in the repo. | Add the first run's sha256 for levels 21–24 (e.g. `results/n25/n25.sha`), so the byte-identity can be checked from released data.
SHOULD | main.tex 401–412 and 423–427 (pp. 6–7) | "a second generator that shares no code with the chain" is accurate, but the paper never says that `indep.cpp` implements *the same chain*: the same deletion rule, window, τ rule and caps. It checks the implementation, not the completeness argument of §3.2. Section 5 counts it toward independence. | In Controls, add: "it implements the same maximum-degree chain (same filters, window and degree cap), so it cross-checks the implementation, not the argument of §3.2". Mirror that phrase in §5.
SHOULD | main.tex 236–239 (p. 4, n = 16) | "The five extra classes contain a subset spanning more than |S| − 2 progressions". This rests only on the review notes; there is no data file. I verified it: my max-closure gives max e(S) − |S| = 0 on the 5, and −1 on the 2 (Fano minus a line, 6 = 7 − 1). | Add the check output to `results/n18-23/` next to `n16-maxchain-realise.json`.
SHOULD | main.tex 48–49 (p. 1) | "Erdős and Sós proved c ≥ 1/2 (as recorded in [Bl])". I could not load erdosproblems.com (HTTP 403). The 5b page credits c ≥ 1/2 to [GL95] ("a short 2-colorability argument"), and Ma–Tang mention Sós only for the weak Sidon problem. The two sources disagree. | Re-read the problem page. If it says Erdős–Sós, write "Erdős and Sós proved c ≥ 1/2 (as recorded in [Bl]; [Tao] attributes a 2-colourability proof to [GL95])". Otherwise credit GL95.
NIT | main.tex 246 (p. 4, n = 18) | "keeps the levels small (41/280/250/80/3 …)". `n18-maxchain-log.txt` is the HY-free run (window 0..16 at k = 18), not the capped one. The next sentence then contrasts the capped run with "the run without Henning–Yeo". | Write "The maximum-degree chain without Henning–Yeo (all m ≤ 16, cap 9) has 41/280/250/80/3 classes for k = 14..18; the capped run (Δ ≤ 4) returns the same three classes."
NIT | main.tex 97–98 (p. 2) | "Turcotte's inequality, proved for n ≤ 26". L016 (21 Oct) extends I11 on his class to n ≤ 27. | "proved for n ≤ 27 [Tu2026, Tu2026b]".
NIT | main.tex 212–216 (p. 4, §3.3) | "x_a + x_c − 2x_b (non-edges)". This leaves out triples that are edges with a different middle. They are harmless, because they reduce to x_u − x_v, but a reader has to work that out. | Add: "(for an edge with μ(e) = b, a form with a or c as middle differs from a member of W by a multiple of x_a − x_b, so it needs no separate test)".
NIT | main.tex 455 (refs) | [SK2026] "J. SK". The 5b page gives a full author name for GitHub JeetuSK0808. | Use the name as printed in the repository or on the 5b page.
NIT | main.tex 457 (refs) | [Tu2026] names "certificates L007–L014, commit 979a093". The paper also cites it for the L004 census (2,910 sets) and for f(26) = 15 (README), which are not certificates L007–L014. | "H. Turcotte, … repository hturcotte1/Erdos-757 (certificates L004–L014, README "Exact values"), commit …".
NIT | `docs/number-trace.md` | The trace calls the n = 27 table "Table 3" and the n = 29 table "Table 4", and the n = 14 theorem "Theorem 6". The PDF has Table 4 (n = 27), Table 3 (n = 29) and Theorem 7. The witness is written 10^9 + 7919, which `pdftotext` renders as "109 + 7919". | Fix the labels in the trace. In the PDF the superscript is fine.

## Count

BLOCKER 2 · SHOULD 13 · NIT 6

**FAIL** (2 BLOCKER). Both are fixable without new computation: drop "first" at line 170, and
release or drop the 332,157 control. No mathematical step of Theorems 3–5 was found false.

## Strongest argument that a main theorem is unproven (f(29) = 17)

Theorem 4 stands or falls on one claim: maxchain's level 28 (10,258 classes) contains the
max-degree-deletion image of every possible counterexample. Realisability is not the risk. All
172 top classes die twice: by the rank test, and, by my recount, each contains an S with e(S) = |S|.
A *missing* class is the risk. Levels 1–28 were produced once, by one nauty-based implementation.
That run was killed and restarted twice, and it spliced hand-split blocks from two different binaries
into level 27. The independent generator only redid 28 → 29, starting from maxchain's own level 28.
The only independent re-enumeration of intermediate steps stops at m ≤ 21 (n = 23), so levels 26–28
at n = 29 were never re-derived. The same code once returned a silently empty level (Remark 8),
and a near-empty top level is exactly what such a bug produces.
