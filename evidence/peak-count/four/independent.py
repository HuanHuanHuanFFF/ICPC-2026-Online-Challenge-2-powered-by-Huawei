"""Verify the two contradictions from raw Q3 edges, with no LP or row generator."""
from collections import Counter
from itertools import product
import json
from pathlib import Path


ROOT=Path(__file__).resolve().parent
MASKS=(1,2,4,6,5,3,0,7)  # H, E, D, L in physical bit masks


def degree(mask):
    return [1,0,1,2][mask.bit_count()]


def coarse(mask):
    return [2,0,1,3][mask.bit_count()]


def special(mask,chosen):
    if mask==7:return 5
    if mask==0:return 4
    if mask.bit_count()==1:return int(mask!=1<<chosen)
    return 2+int((mask^7)!=1<<chosen)


def quality(mask,kind,chosen):
    h=[0]*3
    e=[0]*3
    if kind==0:
        h=[1]*3
        e=[-1]*3
    elif kind==1:
        h=[1]*3
        h[chosen]=0
        e[chosen]=-1
    elif kind==2:
        h[chosen]=1
    else:
        e[chosen]=1
    if mask==0:return 0
    if mask==7:return sum(h)+sum(e)
    if mask.bit_count()==1:return -h[mask.bit_length()-1]
    return e[(mask^7).bit_length()-1]


def verify(positive,target):
    proof=json.loads((ROOT/f"proof{positive}-{target}.json").read_text(encoding="ascii"))
    assert proof["positive"]==positive and proof["target"]==target
    labels=json.loads((ROOT/f"labels{positive}.json").read_text(encoding="ascii"))
    n=len(labels)
    number={tuple(key):i for i,key in enumerate(labels)}
    assert len(number)==n

    def location(state,marked,chosen):
        symbol=special(state[marked],chosen)
        if positive==2:
            own=[j for j in range(4) if j//2==marked//2 and j!=marked]
            rest=[j for j in range(4) if j//2!=marked//2]
            suffix=[coarse(state[own[0]])]+sorted(coarse(state[j]) for j in rest)
        else:
            suffix=sorted(coarse(state[j]) for j in range(4) if j!=marked)
        return number[(symbol,*suffix)]
    arcs=set()
    weights=Counter()
    for state in product(range(8),repeat=4):
        low=location(state,0,0)
        weights[low]+=1
        for i in range(4):
            for delta in (1,2,4):
                after=state[:i]+(state[i]^delta,)+state[i+1:]
                sign=1 if i<positive else -1
                if sign*(degree(after[i])-degree(state[i]))==1:
                    arcs.add((low,location(after,0,0)))
    assert len(weights)==n and sum(weights.values())==4096
    assert len(arcs)==(748 if positive==2 else 320)
    arrows=sorted(arcs)
    accum=[0]*(8*n+4)
    # The labels file declares only the order of variables, never a coefficient.
    for key,mul in proof["base"].items():
        t,idx=divmod(int(key),n+len(arcs)+1)
        assert 0<=t<4 and type(mul)==int and mul>0
        if idx<n:
            accum[n*t+idx]+=mul
            accum[n*(t+4)+idx]+=mul
            accum[n*8+t]-=mul
        elif idx<n+len(arcs):
            x,y=arrows[idx-n]
            accum[n*t+x]+=mul
            accum[n*(t+4)+x]+=mul
            accum[n*(t+4)+y]-=mul
        else:
            for x,w in weights.items():accum[n*t+x]-=w*mul
            accum[n*8+t]+=target*mul
    for (lhs,rhs),flags,mul in proof["moments"]:
        assert type(mul)==int and mul>0
        assert all(len(a)==4 and all(0<=x<8 for x in a) for a in (lhs,rhs))
        u,v=[tuple(MASKS[x] for x in row) for row in (lhs,rhs)]
        # Verify the pivot comparison directly by a path in Q3.
        up={u[0]}
        for _ in range(2):
            up=up|{x^b for x in up for b in (1,2,4) if degree(x^b)>degree(x)}
        assert v[0] in up and v[0]!=u[0]
        cursor=0
        for j,bit,t in product((1,2,3),range(3),range(4)):
            x,y=u[j],v[j]
            delta=quality(y,t,bit)-quality(x,t,bit)
            if j>=positive:delta=-delta
            if not delta:continue
            flag=flags[cursor]
            cursor+=1
            assert flag in ("0","1")
            weight=mul*delta
            if weight<0:
                accum[t*n+location(u if flag=="1" else v,j,bit)]+=weight
            elif flag=="1":
                accum[t*n+location(u,j,bit)]+=weight
                accum[t*n+location(v,j,bit)]+=weight
                accum[8*n+t]-=weight
        assert cursor==len(flags)
    assert min(accum)>=0 and min(accum[8*n:])>0
    print(f"+{positive} target={target} Q3^4=4096 "
          f"profiles={n} arrows={len(arcs)} exact min={min(accum)} "
          f"scalar terms={accum[8*n:]} => upper={target-1}")


if __name__=="__main__":
    verify(2,1192)
    verify(4,1176)
