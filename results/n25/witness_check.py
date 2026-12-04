"""Check witness25.json: a (4,5)-set (every 4 points give >= 5 distinct differences) with
largest Sidon subset h. Usage: python3 witness_check.py [witness25.json]"""
import itertools
import json
import sys
from pathlib import Path


def is45(A):
    return all(len({abs(x - y) for x, y in itertools.combinations(q, 2)}) >= 5
               for q in itertools.combinations(sorted(A), 4))


def h(A):
    """Largest Sidon subset (all sums x+y, x<=y, distinct), exact branch and bound."""
    A = sorted(A)
    n, best = len(A), [0]

    def ok(S, x):
        sums = {a + b for a, b in itertools.combinations_with_replacement(S, 2)}
        new = [x + s for s in S] + [2 * x]
        return len(set(new)) == len(new) and not any(v in sums for v in new)

    def rec(i, S):
        if len(S) + n - i <= best[0]:
            return
        if i == n:
            best[0] = len(S)
            return
        if ok(S, A[i]):
            rec(i + 1, S + [A[i]])
        rec(i + 1, S)

    rec(0, [])
    return best[0]


if __name__ == "__main__":
    w = json.loads(Path(sys.argv[1] if len(sys.argv) > 1 else Path(__file__).with_name("witness25.json")).read_text())
    A = w["set"]
    assert len(set(A)) == len(A) == w["n"], "size"
    print("n", len(A), "(4,5)", is45(A), "h", h(A), "claimed", w["h"])
    sys.exit(0 if is45(A) and h(A) == w["h"] else 1)
