# Independent replay of Ouahchi's Lean proof of C_5b >= 8/15 (Erdős #757)

What is replayed: A. Ouahchi, *Sidon subsets of (4,5)-sets: the constant is at least 8/15*, Lean 4
formalization at
[aminouahchiao-lab/erdos757-eight-fifteenths @ c7e4f67](https://github.com/aminouahchiao-lab/erdos757-eight-fifteenths/tree/c7e4f6785ac09c1636f9aaa63546f5990e16d8a7)
(`[Ou2026]` on the 5b page of Tao's optimization-constants repository, Palomar entry
PALOMAR-2026-12-05-000021 v1). The theorem is
`Erdos757EightFifteenths.eight_fifteenths_le_sSup : (8 / 15 : ℝ) ≤ sSup {c : ℝ | IsAdmissible c}`, and the
hypergraph inequality behind it is `E757.main_ineq` (15τ ≤ 3n + 4m + 2c for linear 3-uniform F7-free
hypergraphs). None of the proof is ours; this folder only re-runs and re-checks it with separate tools.

## Result (13 Dec 2026)

| check | result |
|---|---|
| statement: `IsAdmissible`, `IsSidon` bodies in `Challenge.lean` and in `Solution.lean` (which restates them in the theorem's namespace) vs Formal Conjectures `FormalConjectures/ErdosProblems/757.lean` and `FormalConjecturesForMathlib/Combinatorics/Basic.lean` @ `f606af16` | equal (after collapsing whitespace) |
| source scan of `Solution.lean`: `axiom`, `#eval`, `run_cmd`, `native_decide`, `sorry`, `IO.`, `extern` | none |
| `lake build` (Lean v4.37.0-rc2, Mathlib v4.37.0-rc2 = `0c200c9b`) | 18,361 jobs, 0 errors, 0 `sorry` outside the statement file `Challenge.lean`, 34 s on an Apple M5 laptop (Mathlib from cache; 36 s on an earlier run) |
| `#print axioms` for the theorem and `E757.main_ineq` | `propext`, `Classical.choice`, `Quot.sound` |
| `leanchecker` (kernel replay of the .olean files), module `Solution` | OK |
| `nanoda_bin` 0.4.31 (independent type checker in Rust, [nanoda_lib](https://github.com/ammkrn/nanoda_lib)) on the `lean4export` closure of the theorem and `main_ineq` (97 MB), only the three axioms above permitted | 16,853 declarations, 0 type errors |

The replay confirms that the Lean development builds and type-checks as stated. It does not referee
the informal paper.

## Files

- `replay.sh`: the whole run (clone at the pinned commit, statement check, scan, build, axioms,
  `leanchecker`, `nanoda_bin`). `PACKAGES=<dir>` reuses an existing Mathlib v4.37.0-rc2
  `.lake/packages`; without it the script runs `lake exe cache get`.
- `check_statement.py`: the statement comparison (Python standard library).
- `Axioms.lean`: the `#print axioms` file.
- `results/replay.log`, `results/env.txt` (tool versions), `results/SHA256SUMS`.

Run: `./replay.sh [workdir]` (needs git, curl, python3 and elan; the v4.37.0-rc2 toolchain ships
`leanchecker`, `leanexport` and `nanoda_bin`).

Replay by R. Salavatov (SuperDuperAI Corp. (PBC), USA), run and written with Claude (Anthropic) agents.
