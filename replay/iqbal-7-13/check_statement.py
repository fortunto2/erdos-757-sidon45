"""Compare the statement of Iqbal's 7/13 theorem with Formal Conjectures, Erdos #757.

Usage: python3 -I check_statement.py <iqbal lean dir> <fc 757.lean> <fc Combinatorics/Basic.lean>
Checks, after collapsing whitespace, that the bodies (text after ':=') of IsAdmissible and IsSidon in
Iqbal's Challenge.lean and in E757SevenThirteenths/Bridge.lean (the file Solution.lean builds on) equal
the Formal Conjectures definitions, and that the theorem states 7/13 <= sSup {c | IsAdmissible c}.
"""

import re
import sys
from pathlib import Path


def body(text: str, name: str) -> str:
    m = re.search(rf"^def {name}\b.*?:=(.*?)(?:\n\s*\n|\n(?=/--)|\nlemma |\ntheorem |\ndef )", text, re.S | re.M)
    if not m:
        sys.exit(f"FAIL: def {name} not found")
    return " ".join(m.group(1).split())


def main() -> None:
    lean, fc, fcb = Path(sys.argv[1]), Path(sys.argv[2]).read_text(), Path(sys.argv[3]).read_text()
    want = {"IsAdmissible": body(fc, "IsAdmissible"), "IsSidon": body(fcb, "IsSidon")}
    ok = True
    for f in ["Challenge.lean", "E757SevenThirteenths/Bridge.lean"]:
        t = (lean / f).read_text()
        for name, w in want.items():
            same = body(t, name) == w
            ok &= same
            print(f"{f}: {name} body {'EQUAL' if same else 'DIFFERENT'} to Formal Conjectures")
    sol = (lean / "Solution.lean").read_text()
    thm = re.search(r"theorem seven_thirteenths_le_sSup : (.*?) := by", sol)
    stmt = thm.group(1) if thm else ""
    good = stmt == "(7 / 13 : ℝ) ≤ sSup {c : ℝ | IsAdmissible c}"
    ok &= good
    print(f"Solution.lean: statement `{stmt}` {'OK' if good else 'UNEXPECTED'}")
    print("STATEMENT CHECK:", "PASS" if ok else "FAIL")
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
