"""Optional audit of every count class, independent of monotonicity in x."""
from collections import Counter
from math import comb
import json

from angles import rows


def audit(p,table):
    result=Counter()
    for k in range(p+1,251):
        m=k-p
        ways=[comb(m,x) for x in range(m+1)]
        for d in range(p,k+1):
            if k-2*d+p+1<2:
                continue
            if p==2:
                J=k-d+2
                h=50000000-200*d+160
                offsets=[(0,0),(400,4),(400*(2-J),4*(2-J))]
            else:
                q,A,B,a,b=table[k,d]
                h=50000000+200*d-500
                offsets=[(q+g-h,r-4*m) for g,r in ((3*A,3*a),(A+B,a+b),(B,b),(0,0))]
            result['pairs']+=1
            accepted=tied=excluded=0
            for s,(z0,t0) in enumerate(offsets):
                multiplicity=comb(p,s)
                for x in range(m+1):
                    keep=x+s<d if s<p else m-x<=d-p
                    result['strata']+=1
                    z,t=z0+400*x,t0+4*x
                    n=ways[x]*multiplicity
                    if z==t==0:
                        assert keep and ((p==2 and s==x==0) or (s==p and x==k-d and p==2) or
                                         (p==3 and s==3 and x==m))
                        tied+=n
                        continue
                    P=2*h+z
                    assert abs(z)*1000<3*P
                    # 1e9 * 1,500,000 * the cubic, clearing its denominator.
                    v=P**3
                    num=10**15*z*(3*P*P+z*z)-3*10**9*t*v
                    assert (num if keep else -num)>7300*v
                    if keep:
                        accepted+=n
                    else:
                        excluded+=n
            assert tied==(1 if p==3 else 1+comb(m,k-d))
            assert accepted+tied+excluded==2**k and accepted>0 and excluded>0
            result.update(strict=accepted,equal=tied,bad=excluded)
    return result


def run():
    table=rows()
    return {str(p):audit(p,table) for p in (2,3)}


if __name__=='__main__':
    if not __debug__:
        raise RuntimeError('Enable assertions')
    print(json.dumps(run(),indent=2))
