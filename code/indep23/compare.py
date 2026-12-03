"""Compare two canonical class sets written by `indep` (one class per line).

usage: python3 compare.py MINE THEIRS [ORIGINAL_TEXT]
Exit 0 iff the sets are equal. With ORIGINAL_TEXT (e.g. out23fix/final.txt), also checks that
its line count equals the class count and that its (m, tau) histogram matches.
"""

import sys
from collections import Counter


def load(path):
    with open(path) as f:
        lines = [ln.strip() for ln in f if ln.strip()]
    return lines


def hist(lines):
    return Counter((int(x.split()[1]), int(x.split()[2])) for x in lines)


def main():
    mine, theirs = load(sys.argv[1]), load(sys.argv[2])
    a, b = set(mine), set(theirs)
    ok = a == b and len(a) == len(mine) and len(b) == len(theirs)
    print(f"mine {len(mine)} ({len(a)} distinct), theirs {len(theirs)} ({len(b)} distinct), "
          f"common {len(a & b)}, only-mine {len(a - b)}, only-theirs {len(b - a)}")
    for x in sorted(a - b)[:3]:
        print("  only-mine:", x[:200])
    for x in sorted(b - a)[:3]:
        print("  only-theirs:", x[:200])
    print("  (m,tau) mine:", dict(sorted(hist(mine).items())))
    if len(sys.argv) > 3:
        orig = load(sys.argv[3])
        ho = hist(orig)
        print(f"  original {len(orig)} lines, (m,tau):", dict(sorted(ho.items())))
        ok &= len(orig) == len(theirs) and ho == hist(theirs)
    print("EQUAL" if ok else "DIFFERENT")
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
