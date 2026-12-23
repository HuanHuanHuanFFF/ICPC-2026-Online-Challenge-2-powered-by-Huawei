"""Finite endpoint checks for the cold-displacement lower theorem."""
from pathlib import Path
from fractions import Fraction as F
import sys
import json
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent))
from support import residual,D,W,P,L,G0,alpha,show
from menus import range_at

MIN=233593660109


def crossing():
    x=F(".093846754175286497")
    y=F(".796716762559873406")
    # Check a whole truncated cone by testing the endpoints of four line segments.
    lower=49913*9997
    assert 467*lower==233023781887
    assert all(residual(a,b)[1]<0 for k in (384,466)
               for a in (F(k*lower,D),x) for b in (y,F(k+14,499)))
    assert all(residual(a,b)[1]<0 for a in (F(467*lower,D),x) for b in (y,F(480000,P)))
    # On the two-step deficiency allowance only labels 484..486 can be late.
    # Record all triples whose *local* unused units are <=1, relaxing d483 to
    # give the leftmost label its first unit for free whenever shifted.
    triples=[]
    for v in range(4):
        for t in range(4):
            for w in range(3):
                if len({484+v,485+t,486+w})<3:
                    continue
                slack=v+t+w-int(v>0)-int(v!=t)-int(t!=w)
                if slack>1:
                    continue
                positions=[p for p in (484+v,485+t,486+w) if p>486]
                assert len(positions)<=1 and all(p<=487+slack for p in positions)
                triples.append([v,t,w,slack,*positions])
    # If the first hot item is X1 and the last cold at 487, the two seams
    # lose at most 2*100000, too little for the lost risk at a three-way tie.
    minrate=W*(1-alpha)/P
    assert minrate>F("23.2")
    assert (480001-470000)*minrate>200000
    assert 24*W/(467*lower)<1
    assert 469*lower>MIN
    assert 468*lower+(49998*9999-49913)>MIN
    assert 467*49998*9997+(49998*9999-49913)>MIN
    assert 49913*(4670000-1)+500000000+2*11==MIN
    # At the least possible cost, r and g are still coupled.
    lo=F(MIN,D)
    assert all(residual(a,b)[1]<0 for a in (lo,x) for b in (y,F(480792,P)))
    g=G0+W*(alpha*lo+(1-alpha)*F(480793,P))
    assert int(g)+1==15177449
    assert range_at(MIN,480793)==(15177449,15177464)
    return {"terminal_triples":triples,"min_F":467,"price_min":show(minrate,minrate),
            "min_cost":L+MIN,"min_risk":480793,"min_gain":15177449,
            "strict_gain_bound":show(g,g)}


if __name__=="__main__":
    print(json.dumps(crossing(),indent=2))
