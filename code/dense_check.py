"""Count classes that contain a vertex set S, |S| >= 3, spanning at least |S| - 1 edges.

Such a set violates fact (i) of the paper (a (4,5)-set S spans at most |S| - 2 progressions),
so the class is not realisable without any linear algebra.

Independent of rt.cpp and maxchain.cpp: for every edge e, a max-closure min cut gives
max over S containing e of e(S) - |S|; any S with e(S) >= |S| - 1 >= 2 contains an edge.
Input: lines "n m tau a,b,c a,b,c ..." (the chain's final.txt format).
Usage: uv run --with networkx python code/dense_check.py results/n25/final.txt
"""

import sys

import networkx as nx

BIG = 10**6


def best_with_edge(n, edges, forced):
    """max over S containing edge `forced` of e(S) - |S| (project selection)."""
    g = nx.DiGraph()
    for k, e in enumerate(edges):
        g.add_edge("s", ("e", k), capacity=BIG if k == forced else 1)
        for v in e:
            g.add_edge(("e", k), ("v", v), capacity=BIG)
    for v in range(n):
        g.add_edge(("v", v), "t", capacity=1)
    cut, _ = nx.minimum_cut(g, "s", "t")
    # closure value = total profit - cut, with the forced edge's profit BIG instead of 1
    return (len(edges) - 1 + BIG) - cut - (BIG - 1)


def main():
    dense = total = 0
    with open(sys.argv[1]) as fh:
        lines = fh.readlines()
    for line in lines:
        f = line.split()
        if not f:
            continue
        n = int(f[0])
        edges = [tuple(map(int, x.split(","))) for x in f[3:]]
        total += 1
        best = max(best_with_edge(n, edges, k) for k in range(len(edges)))
        dense += best >= -1
    print(
        f"classes {total}, with some S (|S|>=3) spanning >= |S|-1 edges: {dense}, without: {total - dense}"
    )


if __name__ == "__main__":
    main()
