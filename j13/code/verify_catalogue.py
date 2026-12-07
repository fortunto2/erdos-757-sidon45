"""Check every graph in results/tight_catalogue.json, standard library only.

For each 3-graph: edges are 3-sets, linear (two edges share <= 1 vertex), connected, F7-free
(F7 = AG(2,3) minus two points: 7 points, 5 lines), tau by exhaustive search (a transversal of
size tau exists, none of size tau - 1), and phi = 3n + 3m + 1 - 13 tau == 0.
Known-answer controls first: F7 itself must be detected, a 4-edge path must have tau = 2.
Usage: python3 verify_catalogue.py [catalogue.json]
"""

import itertools
import json
import sys
from pathlib import Path


def f7_edges():
    pts = [(x, y) for x in range(3) for y in range(3)]
    lines = set()
    for a, b in itertools.combinations(pts, 2):
        c = ((-a[0] - b[0]) % 3, (-a[1] - b[1]) % 3)
        lines.add(frozenset([a, b, c]))
    keep = [ln for ln in lines if not ln & {(0, 0), (0, 1)}]
    idx = {p: i for i, p in enumerate(sorted({p for ln in keep for p in ln}))}
    return [frozenset(idx[p] for p in ln) for ln in keep]


F7 = f7_edges()
F7_SET = set(F7)


def iso_to_f7(edges):
    verts = sorted(set().union(*edges))
    if len(verts) != 7:
        return False
    for perm in itertools.permutations(range(7)):
        mp = dict(zip(verts, perm))
        if {frozenset(mp[v] for v in e) for e in edges} == F7_SET:
            return True
    return False


def has_f7(E):
    E = [frozenset(e) for e in E]
    for S in itertools.combinations(E, 5):
        if len(set().union(*S)) == 7 and iso_to_f7(S):
            return True
    return False


def connected(E):
    V = set().union(*map(set, E))
    seen, stack = set(), [next(iter(V))]
    while stack:
        v = stack.pop()
        if v in seen:
            continue
        seen.add(v)
        for e in E:
            if v in e:
                stack.extend(e)
    return seen == V


def is_transversal(S, E):
    return all(S & set(e) for e in E)


def tau(E):
    V = sorted(set().union(*map(set, E)))
    for k in range(len(V) + 1):
        if any(is_transversal(set(S), E) for S in itertools.combinations(V, k)):
            return k
    raise AssertionError


def check(g):
    E = [tuple(e) for e in g["edges"]]
    assert all(len(set(e)) == 3 for e in E), "edge is not a 3-set"
    assert len({frozenset(e) for e in E}) == len(E), "repeated edge"
    for a, b in itertools.combinations(E, 2):
        assert len(set(a) & set(b)) <= 1, f"not linear: {a} {b}"
    n, m = len(set().union(*map(set, E))), len(E)
    assert (n, m) == (g["n"], g["m"]), "n, m mismatch"
    assert connected(E), "not connected"
    assert not has_f7(E), "contains F7"
    t = tau(E)
    assert t == g["tau"], f"tau {t} != {g['tau']}"
    phi = 3 * n + 3 * m + 1 - 13 * t
    assert phi == 0, f"phi = {phi}"
    return n, m, t, phi


def main():
    assert has_f7(F7) and len(F7) == 5, "control: F7 must contain itself"
    assert tau([(0, 1, 2), (2, 3, 4), (4, 5, 6), (6, 7, 8)]) == 2, "control: path of 4 edges"
    path = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).parents[1] / "results/tight_catalogue.json"
    cat = json.loads(path.read_text())
    for g in cat:
        n, m, t, phi = check(g)
        print(f"{g['name']:8s} n={n:2d} m={m:2d} tau={t} phi={phi}  ok")
    print(f"{len(cat)} graphs: linear, connected, F7-free, tight (phi = 0)")


if __name__ == "__main__":
    main()
