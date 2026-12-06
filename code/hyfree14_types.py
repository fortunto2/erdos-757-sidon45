"""Match the realisable classes of the Henning-Yeo-free n = 14 run to the 9 types of Table 5.

Input 1: the level-14 class list of `maxchain 14 0 12 6 6 OUT 4` (OUT/final.txt, 61 classes).
Input 2: the rank-test output on it (results/n14-hyfree-rt.txt; lines "i R ..." or "i U ...").
Input 3: paper/main.tex (the nine rows of Table 5).
Usage: uv run --with networkx python code/hyfree14_types.py OUT/final.txt \
           results/n14-hyfree-rt.txt paper/main.tex
"""

import sys

import networkx as nx
from types14_vs_turcotte import ap_edges, incidence, same_kind, table_sets


def read_classes(path):
    out = []
    with open(path) as f:
        for line in f:
            parts = line.split()
            if not parts:
                continue
            n = int(parts[0])
            edges = [tuple(map(int, e.split(","))) for e in parts[3:]]
            out.append(incidence(n, edges))
    return out


def realisable(path):
    with open(path) as f:
        return [int(ln.split()[0]) for ln in f if ln[:1].isdigit() and ln.split()[1] == "R"]


def main():
    classes = read_classes(sys.argv[1])
    rs = realisable(sys.argv[2])
    types = [incidence(*ap_edges(s)) for s in table_sets(sys.argv[3])]
    print(f"classes {len(classes)}  realisable {len(rs)}  table types {len(types)}")
    hit = []
    for i in rs:
        m = [t + 1 for t, g in enumerate(types) if nx.is_isomorphic(classes[i], g, node_match=same_kind)]
        print(f"class {i} -> type {m}")
        hit += m
    print("RESULT one class per type:", sorted(hit) == list(range(1, 10)))


if __name__ == "__main__":
    main()
