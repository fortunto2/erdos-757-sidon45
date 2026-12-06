"""Match the two outside 14-point sets of the paper's Controls to the 9 types of Table 5 (tab:n14).

SAT set: the second 14-point set with h = 8 (README result 6, paper Controls).
EA2026 set: the set from EinsteinArena thread 280 (paper ref [EA2026]).
Usage: uv run --with networkx python code/controls14_types.py paper/main.tex
"""

import itertools
import sys

import networkx as nx
from types14_vs_turcotte import ap_edges, incidence, same_kind, table_sets

OUTSIDE = {
    "SAT": [0, 323, 416, 468, 509, 517, 537, 557, 566, 575, 613, 646, 717, 1018],
    "EA2026": [0, 108, 190, 216, 242, 272, 328, 353, 378, 396, 414, 475, 484, 554],
}


def is_45(xs):
    for q in itertools.combinations(xs, 4):
        if len({abs(a - b) for a, b in itertools.combinations(q, 2)}) < 5:
            return False
    return True


def is_sidon(xs):
    sums = [a + b for i, a in enumerate(xs) for b in xs[i:]]
    return len(sums) == len(set(sums))


def h(xs):
    return max(r for r in range(len(xs) + 1) for c in itertools.combinations(xs, r) if is_sidon(c))


def main():
    rows = table_sets(sys.argv[1])
    assert len(rows) == 9, len(rows)
    types = [incidence(*ap_edges(s)) for s in rows]
    for i in range(9):
        for j in range(i + 1, 9):
            assert not nx.is_isomorphic(types[i], types[j], node_match=same_kind), (i, j)
    print("table types 9, pairwise non-isomorphic")
    for name, xs in OUTSIDE.items():
        n, e = ap_edges(xs)
        g = incidence(n, e)
        hits = [t + 1 for t, h in enumerate(types) if nx.is_isomorphic(g, h, node_match=same_kind)]
        print(f"{name}: {n} points, (4,5) {is_45(xs)}, h {h(xs)}, {len(e)} progressions, isomorphic to type {hits}")


if __name__ == "__main__":
    main()
