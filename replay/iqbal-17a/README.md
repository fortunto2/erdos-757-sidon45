# Independent replay of Iqbal's 17a bundle (diagonal Ramsey, C_17 <= 3.7589*)

What is replayed: R. Iqbal, `examples/ramsey_17a_asymmetric` in
[abdulrahimiqbal/verified-world-records @ a695c31](https://github.com/abdulrahimiqbal/verified-world-records/tree/a695c319b510efe2c93ae01a31a8d2c41b2223ea/examples/ramsey_17a_asymmetric)
(open PR #749 on Tao's optimization-constants repository, constant 17a): an exact-rational certificate that
exp(F_5(1)) <= 37589/10000 for the asymmetric book-descent functional, two verifiers (C11 and Python, no
floats), and Lean 4 modules on top of [snorin239/RamseyLean @ 90e87da](https://github.com/snorin239/RamseyLean/tree/90e87da214701dd6eb3d56a2c7121839d8269d14).
None of the proof is ours; this folder re-runs it and recomputes the endpoint with our own code.

## Result (13 Dec 2026)

| check | result |
|---|---|
| bundle `SHA256SUMS.txt` | 13/13 match |
| our `check_endpoint.py` (stdlib, Fraction coefficients, 60-digit Decimal exp): F_s(1) from each stage's coefficients vs the certificate | all 10 stages agree (< 1e-11); Track A exp(F(1)) = 3.758865085526685, Track B 3.760378563271497, both below the stated bounds |
| author's C11 verifier (`cc -O2 -Wall -Wextra -Werror -std=c11`) | PASS, 17.8 s: Track A 101,327 cells, exp(F(1)) in [3.758865085526, 3.758865085527] < 37589/10000; Track B <= 37604/10000; 10/10 tamper tests rejected |
| author's Python verifier (Python 3.11.9, stdlib) | PASS, CPU 699 s (wall clock longer, run throttled): same intervals for A and B; 14/14 tamper tests rejected |
| `lake build` of AsymBook, AsymDescent, AsymCertBridge (Lean v4.32.1, Mathlib v4.32.1 cache) | 3,418 jobs, 0 errors, 0 `sorry`, 78 s on an Apple M5 laptop |
| `AxiomAudit.lean` (`#print axioms`) | 19/19 theorems: `propext`, `Classical.choice`, `Quot.sound` |
| `leanchecker` (kernel replay of the .olean files) | OK on all three modules |
| `RamseyAsymCore.lean` (Lean 4.36.0, no Mathlib) | 0 errors; 25 prints, none uses `Classical.choice` |

Not run: a second kernel (`nanoda_bin`). The v4.32.1 toolchain ships no `lean4export`.

## What the Lean part proves, and what it does not

The Mathlib modules prove a conditional reduction: if F, D, M, Theta, X, Y on (0,1] satisfy the descent
hypotheses, then limsup R(k,k)^{1/k} <= exp F(1). `ramseyNumber` is the upstream Nat.find definition and is
faithful. The instance, that the certificate's piecewise functions satisfy those hypotheses with
exp F(1) <= 3.7589, is checked by the C and Python verifiers, not in Lean. `RamseyAsymCore.lean` compares
hard-coded coefficients with 37589/10000 by `decide`. So the number rests on the two verifiers (which we
re-ran and whose endpoint we recomputed), and the reduction rests on Lean.

## Files

- `replay.sh`: the whole run at the pinned commits (checksums, endpoint check, C, Python, Lean build,
  axioms, `leanchecker`, env, SHA256SUMS).
- `check_endpoint.py`: our endpoint recomputation (Python standard library).
- `results/`: `replay.log` (assembled from the steps, which ran separately on 13 Dec), `verify_c.txt`,
  `verify_py.txt`, `axioms.txt`, `env.txt`, `SHA256SUMS`.

Replay by R. Salavatov (SuperDuperAI Corp. (PBC), USA), run and written with Claude (Anthropic) agents.
