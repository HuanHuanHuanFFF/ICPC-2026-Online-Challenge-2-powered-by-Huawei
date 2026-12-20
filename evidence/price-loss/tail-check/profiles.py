"""Finite independent check for the 14 anchored senders of the one tail input."""
from collections import Counter
from hashlib import sha256
from math import comb,factorial
from fractions import Fraction as Fr
import json

from read_tail import HERE,FE,FM,TAIL,X,Z,input_data,direct,physical
from arithmetic import sigma,tangent


def shapes():
    # c_i is the number of receivers before sender i. Keep d=c_14 and
    # multiplicities of 0, 1..156, 157, 158..d. A bucket's coordinatewise
    # largest representative is attained and minimizes its fee.
    yield (0,)*14,1
    for d in range(1,157):
        for a in range(14):
            yield (0,)*a+(d,)*(14-a),comb(d+12-a,13-a)
    for a in range(14):
        for b in range(14-a):
            entry=(0,)*a+(156,)*b
            count=comb(155+b,b)
            yield entry+(157,)*(14-a-b),count
            for u in range(1,15-a-b):
                for d in range(158,230):
                    yield entry+(157,)*(14-a-b-u)+(d,)*u,count*comb(d-158+u-1,u-1)


def run():
    g=input_data()
    family=Counter()
    slots=0
    count=0
    forw=sha256()
    excepted=Counter()
    gap=None
    for c,weight in shapes():
        count+=1
        d=c[-1]
        slots+=weight
        family[d]+=weight
        assert len(c)==14 and list(c)==sorted(c)
        occupied={t+i:x for t,(x,i) in enumerate(zip(X,c),1)}
        ordered=iter(Z[:229])
        free=tuple(occupied[j] if j in occupied else next(ordered) for j in range(1,244))
        w=physical(free+tuple(2*i for i in TAIL))
        F,G,R=direct(g,w)
        high=2*c.count(0)+499-2*(14+d)+2*c[7:].count(157)
        risk=1000*high+468*(c[6]==157)
        bonus=8739*(c[0]==157)
        assert R==risk and G==100*risk+bonus
        assert 499000*F>=FE*risk
        assert 499000*(G-13314)<=(49900000-13314)*risk
        T=tangent(F,Fr(R,1000),Fr(bonus,1000))
        if c==(0,)*14:
            assert F==FE and R==499000 and T>0
            excepted['expensive']+=1
        elif c==(157,)*14:
            assert F==FM and R==171468 and T==0
            excepted['peak']+=1
        elif c==(156,)+(157,)*13:
            assert F==FM+20000 and R==171468 and 0<T<sigma
            excepted['runner']+=1
        else:
            assert T>sigma
            gap=min(T,gap) if gap is not None else T
        forw.update(f'{c} {F} {G} {R} {weight}\n'.encode('ascii'))
    for d in range(230):
        assert family[d]==comb(d+13,13)
    assert slots==comb(243,14)
    assert excepted=={'expensive':1,'peak':1,'runner':1}
    return dict(class_count=count,senders_placements=slots,anchored_words=slots*factorial(14),
                extrema=dict(excepted),other_tangent_lower_bound=str(gap),digest=forw.hexdigest())


if __name__=='__main__':
    data=run()
    print(data)
    assert (HERE/'profiles.json').read_bytes()==(json.dumps(data,indent=2)+'\n').encode('ascii')
