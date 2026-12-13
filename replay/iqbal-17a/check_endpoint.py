"""Our own recomputation of exp(F_s(1)) for every stage of Iqbal's 17a certificate (Tao PR #749).

Usage: python3 -I check_endpoint.py <cert_17a_asym.json>
F_s(l) = l ln(1/l) + sum_m p_m l^m + sum_j c_j (1 - e^{-a_j l}) + sum_k r_k l^3 / ((l - c_k)^2 + w_k^2)
(PROOF.md, section 4), so at l = 1: F_s(1) = sum p_m + sum c_j (1 - e^{-a_j}) + sum r_k / ((1 - c_k)^2 + w_k^2).
Exact rationals for the coefficients, Decimal at 60 digits for exp; standard library only. This checks the
endpoint number alone; the slack condition on (0, 1] (the cells) is not rechecked here.
"""

import json
import sys
from decimal import Decimal, getcontext
from fractions import Fraction

getcontext().prec = 60


def dec(q: Fraction) -> Decimal:
    return Decimal(q.numerator) / Decimal(q.denominator)


def f_at_one(stage: dict) -> Decimal:
    p = sum((Fraction(x) for x in stage["p_coeffs"]), Fraction(0))
    rat = sum((Fraction(r) / ((1 - Fraction(c)) ** 2 + Fraction(w) ** 2) for r, (c, w) in zip(stage["r_coeffs"], stage["bumps"], strict=True)), Fraction(0))
    expo = sum((dec(Fraction(c)) * (1 - (-Decimal(a)).exp()) for c, a in zip(stage["c_coeffs"], stage["alphas"], strict=True)), Decimal(0))
    return dec(p + rat) + expo


def main() -> None:
    with open(sys.argv[1], encoding="utf-8") as fh:
        cert = json.load(fh)
    ok = True
    for track in ("track_A_varying_theta", "track_B_const_theta_3_4"):
        t = cert[track]
        tight = Fraction(t["tight_rational_bound"])
        for st in t["stages"]:
            e = f_at_one(st).exp()
            claim = Decimal(st["exp_F1_approx"])
            agree = abs(e - claim) < Decimal("1e-11")
            ok &= agree
            print(f"{track} stage {st['stage']}: exp(F(1)) = {e:.15f}  cert says {claim}  {'agree' if agree else 'DIFFER'}")
        last = f_at_one(t["stages"][-1]).exp()
        below = last < dec(tight)
        ok &= below
        print(f"{track}: final exp(F(1)) = {last:.15f} {'<' if below else '>='} {tight} = {dec(tight)}")
    print("ENDPOINT CHECK:", "PASS" if ok else "FAIL")
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
