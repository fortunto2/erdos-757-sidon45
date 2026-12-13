# J13: a transversal inequality that would give C_5b >= 7/13 (conjecture, announcement)

Status (8 Dec 2026): **open conjecture with partial computational evidence. No bound on C_5b is claimed.**
This is a dated announcement of work in progress. The checks were done by computer and refereed by AI
agents, not by a human or a proof assistant.

**Update (13 Dec 2026).** R. Iqbal proves this inequality on the subclass of hypergraphs with no
nonempty 3-regular subhypergraph, which contains every progression hypergraph of a (4,5)-set, and so
C_5b >= 7/13, in Lean (github.com/abdulrahimiqbal/verified-world-records, commit 00d4e4a; on Tao's 5b
page as [Iqb2026n], 11 Dec 2026). Our independent replay of that proof is in `../replay/iqbal-7-13/`.
J13 on the whole class (without the 3-regular condition) is still open here.

## Statement

Let H be a 3-uniform hypergraph that is linear (two edges share at most one vertex) and F7-free
(F7 = AG(2,3) minus two points: 7 points, 5 lines), with n vertices, m edges, c components and
transversal number tau. Define

    phi(H) = 3n + 3m + c - 13 tau.

**Conjecture J13:** phi(H) >= 0. Call H *tight* when it is connected and phi(H) = 0.

Through the reduction used by Ouahchi for C_5b >= 8/15 (from 15 tau <= 3n + 4m + 2c) [Ou2026], J13 would
give **C_5b >= 7/13 ~ 0.5385** (current bounds: 8/15 ~ 0.5333 <= C_5b <= 5/9).

## Tight graphs (results/tight_catalogue.json)

18 tight graphs: the single edge (tau 1), 5 classes at (n, m) = (10, 7) and 2 at (9, 8) (tau 4), and
10 classes at (17, 13) (tau 7), found on 5 Dec 2026. Tight graphs need n + m = (13 tau - 1)/3.

`python3 code/verify_catalogue.py` re-checks every graph with the standard library only (linear, connected,
F7-free, exact tau by exhaustive search, phi = 0, after known-answer controls): 18/18 in 0.3 s.

## Computational results (announced; code sealed, see below)

- tau = 4: the 7 classes above are all tight graphs.
- tau = 7: the 10 classes at (17, 13) are all tight graphs with (n, m) = (17, 13), and there is no tight
  graph with n >= 18 (exhaustive enumeration, over 2 x 10^8 candidate structures).
- tau = 10: no tight graph at (27, 16), (28, 15), (29, 14) (exhaustive enumeration, about 5.4 x 10^11
  candidate structures at (27, 16)), nor at n <= 22. The remaining cases are in progress.

## Sealed code

The enumeration and filtering code, the per-cell logs and the working notes are kept private while the
work continues, in an archive with

    sha256  5fc18d76dfb6efc2a1ed36f48f481e159861f4afceec0381f175c55db426d972  j13-private-2026-12-08.tar

It will be published unchanged (same hash) together with the complete result.

## References

- [Ou2026] A. Ouahchi, lower bound 8/15 for C_5b, Lean proof (github.com/aminouahchiao-lab/erdos757-eight-fifteenths),
  teorth/optimizationproblems PR #544.
- Tao, Optimization constants in mathematics, constant C_5b: teorth.github.io/optimizationproblems.
