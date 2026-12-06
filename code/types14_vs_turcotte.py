"""Count AP-hypergraph isomorphism types among Turcotte's 2,910 sets and match them to our 9.

Inputs: Turcotte's data/census_n14_m12_classes.jsonl.gz (github.com/hturcotte1/Erdos-757) and a
file holding the nine table rows of paper/main.tex (lines "k & 0,106,...,526\\\\").
Usage: uv run --with networkx python code/types14_vs_turcotte.py census.jsonl.gz table_rows.txt
"""

import gzip
import itertools
import json
import sys

import networkx as nx


def ap_edges(xs):
    xs = sorted(xs)
    idx = {x: i for i, x in enumerate(xs)}
    out = []
    for i, j in itertools.combinations(range(len(xs)), 2):
        s = xs[i] + xs[j]
        if s % 2 == 0 and s // 2 in idx:
            out.append((i, idx[s // 2], j))
    return len(xs), out


def incidence(n, edges):
    g = nx.Graph()
    g.add_nodes_from((("v", i) for i in range(n)), kind="v")
    for k, e in enumerate(edges):
        g.add_node(("e", k), kind="e")
        for v in e:
            g.add_edge(("e", k), ("v", v))
    return g


def same_kind(a, b):
    return a["kind"] == b["kind"]


def table_sets(path):
    rows = {f"{i} " for i in range(1, 10)}
    with open(path) as f:
        lines = [ln for ln in f if ln.strip()[:2] in rows]
    return [
        list(map(int, ln.split("&")[1].replace("$", "").replace("\\\\", "").split(",")))
        for ln in lines
    ]


def main():
    ours = [incidence(*ap_edges(s)) for s in table_sets(sys.argv[2])]
    types, counts, ap_counts = [], [], set()
    with gzip.open(sys.argv[1], "rt") as f:
        for line in f:
            n, e = ap_edges(json.loads(line)["set"])
            ap_counts.add(len(e))
            g = incidence(n, e)
            for t, h in enumerate(types):
                if nx.faster_could_be_isomorphic(g, h) and nx.is_isomorphic(
                    g, h, node_match=same_kind
                ):
                    counts[t] += 1
                    break
            else:
                types.append(g)
                counts.append(1)
    match = [
        [
            i + 1
            for i, h in enumerate(ours)
            if nx.is_isomorphic(g, h, node_match=same_kind)
        ]
        for g in types
    ]
    print("sets", sum(counts), "AP counts", sorted(ap_counts), "types", len(types))
    print("sets per type", counts, "our type numbers", match)


if __name__ == "__main__":
    main()
