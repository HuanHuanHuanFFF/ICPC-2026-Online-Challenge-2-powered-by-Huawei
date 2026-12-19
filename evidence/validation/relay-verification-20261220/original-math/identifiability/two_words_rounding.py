"""Exact rational interval certificate, for the two explicitly printed words AB and BA only.
No input, solver, external service, general parameter search or trace data.
Python binary64 is used solely to propose a rounding cell; membership is proved in Fractions.
"""
import json, math, struct, sys
from fractions import Fraction as F
from pathlib import Path
from decimal import Decimal, localcontext

def hx(x): return struct.pack('>d',x).hex()
def dec(fr):
    with localcontext() as c:
        c.prec=45; return str(Decimal(fr.numerator)/Decimal(fr.denominator))
B=250_000_000_000_001
cases={'AB':(500_060_001,0),'BA':(60_001,1)}
assert sys.float_info.radix==2 and sys.float_info.mant_dig==53 and math.gcd(B,500_000)==1
res={'B':B,'n':2,'Q_each':100,'S_AB':100,'S_BA':100,'gcd_B_500000':math.gcd(B,500000),'methods':'F=100 exp(-x). x in (0,1). Alternating Taylor S3<=exp(-x)<=S4. Prove both bounds inside same exact open binary64 rounding interval.'}
cells=[]; rows={}
for name,(C,r) in cases.items():
    x=F(C,B)+F(r,500_000)
    assert F(0)<x<F(1)
    T=500_000*C+B*r
    # No call to exp is needed to certify, or even propose, the rounded value.
    S3=100*(1-x+x**2/2-x**3/6)
    S4=S3+100*x**4/24
    candidate=float((S3+S4)/2)
    prev,nxt=math.nextafter(candidate,-math.inf),math.nextafter(candidate,math.inf)
    left=(F.from_float(prev)+F.from_float(candidate))/2
    right=(F.from_float(nxt)+F.from_float(candidate))/2
    assert left<S3<S4<right
    cells.append(hx(candidate))
    rows[name]=dict(C=C,r_milli=r,T=T,x=str(x),S3=str(S3),S4=str(S4),binary64=hx(candidate),binary64_hex=candidate.hex(),
          nearest_binary64_decimal=dec(F.from_float(candidate)),left_margin_lower_decimal=dec(S3-left),
          right_margin_lower_decimal=dec(right-S4),left_midpoint=str(left),right_midpoint=str(right))
assert cells[0]==cells[1]
assert rows['AB']['T']+1==rows['BA']['T']
res['words']=rows
res['log_AB_over_BA_exact']=str(F(1,500_000*B))
print(json.dumps(res,ensure_ascii=False,indent=2))
