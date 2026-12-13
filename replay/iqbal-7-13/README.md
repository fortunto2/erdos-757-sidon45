# Independent replay of Iqbal's Lean proof of C_5b >= 7/13 (Erdős #757)

What is replayed: R. Iqbal, *Sidon subsets of (4,5)-sets: the constant is at least 7/13*, Lean 4
formalization at
[abdulrahimiqbal/verified-world-records @ 00d4e4a](https://github.com/abdulrahimiqbal/verified-world-records/tree/00d4e4acac99c86358b61959a5b7b0019b10a453/examples/erdos757_5b_seven_thirteenths)
(`[Iqb2026n]` on the 5b page of Tao's optimization-constants repository). The theorem is
`Erdos757SevenThirteenths.seven_thirteenths_le_sSup : (7 / 13 : ℝ) ≤ sSup {c : ℝ | IsAdmissible c}`.
None of the proof is ours; this folder only re-runs and re-checks it with separate tools.

## Result (13 Dec 2026)

| check | result |
|---|---|
| statement: `IsAdmissible`, `IsSidon` bodies in `Challenge.lean` and in `Bridge.lean` (the file the proof uses) vs Formal Conjectures `FormalConjectures/ErdosProblems/757.lean` and `FormalConjecturesForMathlib/Combinatorics/Basic.lean` @ `f606af16` | equal (after collapsing whitespace) |
| source scan: `axiom`, `#eval`, `run_cmd`, `native_decide`, `sorry`, `IO.`, `extern` | none outside the statement file `Challenge.lean` |
| `lake build` (Lean v4.37.0-rc2, Mathlib v4.37.0-rc2 = `0c200c9b`) | 2,442 jobs, 0 errors, 0 `sorry`, 51-58 s over five runs on an Apple M5 laptop (Mathlib from cache) |
| `#print axioms` for the theorem and `main_ineq` | `propext`, `Classical.choice`, `Quot.sound` |
| `leanchecker` (kernel replay of the .olean files), all 7 modules | OK |
| `nanoda_bin` 0.4.31 (independent type checker in Rust, [nanoda_lib](https://github.com/ammkrn/nanoda_lib)) on the `lean4export` closure of the theorem (114 MB), only the three axioms above permitted | 15,393 declarations, 0 type errors |
| the author's `verify_typeIII.py` | PASS: 816 = 720 + 96, 4 orbits, 4 x 420 = 1,680 triples covered |

The replay confirms that the Lean development builds and type-checks as stated. It does not referee
the informal paper. The theorem in `Solution.lean` is stated with the definitions of
`E757SevenThirteenths/Bridge.lean`, not of `Challenge.lean` (the two files define the same names and
cannot be imported together), so both copies were compared with Formal Conjectures by text, as above.

## Files

- `replay.sh`: the whole run (clone at the pinned commit, statement check, scan, build, axioms,
  `leanchecker`, `nanoda_bin`, `verify_typeIII.py`). `PACKAGES=<dir>` reuses an existing Mathlib
  v4.37.0-rc2 `.lake/packages`; without it the script runs `lake exe cache get`.
- `check_statement.py`: the statement comparison (Python standard library).
- `Axioms.lean`: the `#print axioms` file.
- `results/replay.log`, `results/verify_typeIII.txt`, `results/env.txt` (tool versions),
  `results/SHA256SUMS`.

Run: `./replay.sh [workdir]` (needs git, curl, python3 and elan; the v4.37.0-rc2 toolchain ships
`leanchecker`, `leanexport` and `nanoda_bin`).

Replay by R. Salavatov (SuperDuperAI Corp. (PBC), USA), run and written with Claude (Anthropic) agents.
