"""Match Turcotte's six classes X_0..X_5 of cell(25,23,11,4) to our n = 25 top level.

Turcotte's certificate L023 (hturcotte1/Erdos-757, branch claude/intelligent-pasteur-22z06m,
commit b923512e, 27 Oct 2026) lists six 25-vertex, 23-edge classes that satisfy his (P3) =
our fact (i) on every subset. This script checks, with networkx VF2 on incidence graphs
(no nauty, no code of maxchain/rt), that each X_i is isomorphic to exactly one class of
results/n25/final.txt, and that the matched classes are exactly our classes whose
max over S of e(S) - |S| equals -2 (the ones that respect (i); dense_check.py's max-closure).

Input 1: L023.md (the certificate) or any file with lines "X_i FOUND: (a,b,c) (a,b,c) ...".
Input 2: results/n25/final.txt.
Usage: uv run --with networkx python code/l023_vs_n25.py L023.md results/n25/final.txt
"""

import re
import sys

import networkx as nx
from dense_check import best_with_edge, read_classes


def read_turcotte(path):
    out = []
    for line in open(path):
        m = re.match(r"\s*X_(\d) FOUND:\s*(.*)", line)
        if m:
            edges = [tuple(map(int, t.split(","))) for t in re.findall(r"\(([\d,]+)\)", m.group(2))]
            out.append((int(m.group(1)), edges))
    return out


def incidence(n, edges):
    g = nx.Graph()
    g.add_nodes_from((("v", i) for i in range(n)), kind="v")
    for k, e in enumerate(edges):
        g.add_node(("e", k), kind="e")
        g.add_edges_from((("e", k), ("v", v)) for v in e)
    return g


def degseq(n, edges):
    d = [0] * n
    for e in edges:
        for v in e:
            d[v] += 1
    return tuple(sorted(d))


def main():
    xs = read_turcotte(sys.argv[1])
    ours = list(read_classes(sys.argv[2]))
    assert len(xs) == 6, f"expected 6 classes X_i, got {len(xs)}"
    print(f"Turcotte classes: {len(xs)}; our top classes: {len(ours)}")
    # known answer first: the (i)-respecting classes of ours (max e(S)-|S| = -2)
    sparse = []
    for idx, (n, edges) in enumerate(ours):
        best = max(best_with_edge(n, edges, k) for k in range(len(edges)))
        if best == -2:
            sparse.append(idx)
    print(f"our classes with max e(S)-|S| = -2 (file line numbers, 1-based): {[i + 1 for i in sparse]}")
    nm = nx.algorithms.isomorphism.categorical_node_match("kind", None)
    matched = {}
    for i, edges in xs:
        n = 25
        assert len(edges) == 23 and len(set(map(frozenset, edges))) == 23
        gi, di = incidence(n, edges), degseq(n, edges)
        hits = [
            idx
            for idx, (n2, e2) in enumerate(ours)
            if len(e2) == 23 and degseq(n2, e2) == di and nx.is_isomorphic(gi, incidence(n2, e2), node_match=nm)
        ]
        matched[i] = hits
        print(f"X_{i}: isomorphic to our line(s) {[h + 1 for h in hits]}, degree sequence {dict(sorted({d: di.count(d) for d in di}.items()))}")
    images = [h for hs in matched.values() for h in hs]
    ok = all(len(h) == 1 for h in matched.values()) and sorted(images) == sorted(sparse)
    order = {idx: k for k, idx in enumerate(sparse)}
    print("bijection (X_i -> position among our six, file order):", {f"X{i}": order.get(h[0]) for i, h in matched.items() if h})
    print("RESULT", "EQUAL: the six X_i are exactly our six (i)-respecting classes" if ok else "DIFFERENT")
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
