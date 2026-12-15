# Independent replay of Pan Arabica Systems’ 6/11 bound for Erdős #757

Pan Arabica Systems proved that every nonempty (4,5)-set of N real numbers
contains a Sidon subset of size at least ⌈(6N + 4)/11⌉. In particular,
C_5b ≥ 6/11. The proof and Lean formalization belong to Pan Arabica Systems.
The authors’ README reports an earlier independent AI-led rebuild and kernel
check of the original submission by [Erdős Problem a Day](https://erdosproblemaday.com/submission/zhd7uf).
R. Salavatov contributed a second, automated replay and compared two definition bodies.

## Inputs

- [Pan Arabica Systems, 13 December 2026](https://github.com/PanoramicaSystems/erdos757-six-elevenths/tree/8f4f3ed635f7b1f996ab4d9cc7864fc12bce25f1).
  The [replay fork](https://github.com/fortunto2/erdos757-six-elevenths/tree/d34c7304d0ebceea358174de1e76d267f1b4a0a2)
  adds only the workflow and its Comparator wrapper. The proof files, manifest,
  challenge and configuration match the original commit.
- The authors’ [README](https://github.com/PanoramicaSystems/erdos757-six-elevenths/blob/8f4f3ed635f7b1f996ab4d9cc7864fc12bce25f1/README.md)
  and [NOTICE](https://github.com/PanoramicaSystems/erdos757-six-elevenths/blob/8f4f3ed635f7b1f996ab4d9cc7864fc12bce25f1/NOTICE)
  credit Henry Turcotte for I11 and Amin Ouahchi for the definitions and
  earlier Lean development, including work by Christopher Gilson and Open
  Problems Lab. The SHA-256 of Solution.lean matches the digest in NOTICE.
  The proof entry point here is Formal757.
- Formal Conjectures at `f606af160664c5a10952e9a957b100a1cd45bbeb`.
  We compared the UTF-8 text after `:=` up to the end of each definition,
  including internal whitespace and excluding the terminating newline.

| Challenge.lean body | Formal Conjectures source | Result |
| --- | --- | --- |
| IsAdmissible | [757.lean](https://github.com/google-deepmind/formal-conjectures/blob/f606af160664c5a10952e9a957b100a1cd45bbeb/FormalConjectures/ErdosProblems/757.lean) | Byte-for-byte equal |
| IsSidon | [Combinatorics/Basic.lean](https://github.com/google-deepmind/formal-conjectures/blob/f606af160664c5a10952e9a957b100a1cd45bbeb/FormalConjecturesForMathlib/Combinatorics/Basic.lean) | Byte-for-byte equal |

This comparison covers the bodies only. Challenge.lean binds the type and
additive structure in the IsSidon declaration. Formal Conjectures supplies
the same binders through a preceding `variable` declaration.

## Replay on 15 Dec 2026 (UTC)

[Actions run 49658425465](https://github.com/fortunto2/erdos757-six-elevenths/actions/runs/49658425465)
used Lean v4.37.0-rc2. The [workflow](replay.yml) and
[wrapper](scripts/verify-comparator-replay.sh) are copies from the fork.
To repeat the run, dispatch the replay workflow at the fork revision above.

- `lake build Challenge Formal757` completed 18,751 jobs in 2 min 23.48 s.
  Peak RSS was 3,846,088 KiB.
- The workflow scan found no line-leading `sorry` or `admit`, no
  `native_decide` and no `@[extern` outside Challenge.lean in project Lean
  sources. Challenge.lean has four `sorry` placeholders, one per statement.
- Comparator compared Challenge with Formal757 for the four declarations
  below. Lean default, nanoda and con-ron accepted all four declarations.
  The Comparator step, including its own builds, took 50.02 s wall clock.
  The [raw log](actions-run-49658425465.log) records
  “Your solution is okay!”

| Declaration | Statement |
| --- | --- |
| `PA757.six_elevenths_le_sSup` | `(6 / 11 : ℝ) ≤ sSup {r : ℝ \| IsAdmissible r}` |
| `PA757.six_elevenths_admissible` | 6/11 is admissible, including for the empty set |
| `PA757.sidon_nonempty` | 11 times the Sidon subset size is at least 6N + 4 for nonempty input |
| `PA757.sparse_inequality` | Turcotte’s I11, 11τ ≤ 3n + 2m for sparse linear F₇-free triple systems, counting nonisolated vertices |

## Scope

The [configuration](https://github.com/PanoramicaSystems/erdos757-six-elevenths/blob/8f4f3ed635f7b1f996ab4d9cc7864fc12bce25f1/comparator.json)
permits only `propext`, `Quot.sound` and `Classical.choice`.
Its `definition_names` list is empty. The body comparison above was separate.
Comparator’s bundled kernels replaced the separate checks used in earlier
replays. We did not run `leanchecker` or export a proof closure with
`lean4export` for standalone `nanoda_bin` checking. We relied on the
distributed toolchain and Mathlib cache without independently auditing them.
This automated replay conveys no registry verdict or human peer review.
