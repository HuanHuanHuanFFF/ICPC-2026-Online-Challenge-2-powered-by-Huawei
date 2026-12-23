"""Exact fractional comparisons on the 500-task fee box and 98 risk levels."""
from fractions import Fraction as F
from pathlib import Path
import json
import sys

sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from bounds import continuous,fees,show


def run():
    eps=F(".000000409495")
    beta=F(".998")
    span=F(".99999651")
    m=F(".341")/F("6.76")
    above=max((1/span+F("1.30")/beta)*m,1/(21*span))*eps
    below=max((1/span+1/beta)*m,F(".343718")/(span*F("1.59")),1/(21*beta))*eps
    assert below<F("8.86e-8") and above<F("4.77e-8")
    Q=68169987
    steps=[]
    for risk in range(171418,171516):
        for k in range(14):
            t=F(risk,499000)*Q+k
            n=t//10000
            for j in (n,n+1):
                steps.append((10000*j-t,risk,k,j))
    assert all(x>Q*above or x< -Q*below for x,*_ in steps)
    pos=min(s for s in steps if s[0]>0)
    neg=max(s for s in steps if s[0]<0)
    def fmt(s):
        return [str(s[0]),*s[1:]]
    L,H=10120013,3408509470013
    rho=F(L,H)
    next_ratio=F(L-14,H-4860001)
    assert H-L==50000*Q
    size,first,second=fees()
    assert size==125750 and first[0]==rho<next_ratio<second[0]
    alternatives={
        "one_cold_price_unit":F(L-1,H-700001),
        "low_inversion":F(L+499950000,H),
        "high_inversion":F(L,H-499950000),
        "common_charge":F(L+1,H+1),
        "other_hot_output":F(L-13,H-4870001),
        "cold_output":F(L+10014,H+5000001),
        "mixed_price":F(L-1,H-650001),
        "other_hot_price":F(L+50001,H+650001),
    }
    assert all(x>next_ratio for x in alternatives.values())
    upper=continuous(next_ratio,F("1.998")-next_ratio)[0]
    assert upper[1]<F("8.21392740949327")
    return {
        "negative_magnitude_at_most":show(below,below),
        "positive_at_most":show(above,above),
        "grid":Q,"candidate_count":len(steps),
        "nearest_positive":fmt(pos),"nearest_negative":fmt(neg),
        "next_ratio":str(next_ratio),"increase":show(next_ratio-rho,next_ratio-rho),
        "loss_bound":show(*upper)}


if __name__=="__main__":
    print(json.dumps(run(),indent=2))
