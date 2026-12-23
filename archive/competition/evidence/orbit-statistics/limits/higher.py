"""Signed subdeterminant sums for the two-color endpoints of the fixed cuts."""

from collections import Counter
from functools import lru_cache
from math import factorial,comb

from ports import sector,split_at


@lru_cache(maxsize=None)
def subsets(r):
    limit=(r-1)//2
    terms=[]
    for mask in range(1,1<<r):
        j=mask.bit_count()
        if j<=limit:
            last=mask.bit_length()-1
            k=sum(comb(r-1,l)**2 for l in range(j,r-j))
            terms.append((mask,mask^(1<<last),last,(-1)**j*k))
    return terms


def apply_pairing(r,src,targets):
    """The result is multiplied by r! (r-1)!; parity-incompatible caps are absent."""
    side=1<<r
    terms=subsets(r)
    encoded=[1]*side
    mat=[0]*(side*side)
    for perm,value in src.items():
        for mask,prev,last,coef in terms:
            code=encoded[prev]
            used=abs(code)-1
            v=perm[last]
            flip=(code<0)^(((used>>v).bit_count()&1)>0)
            image=used|(1<<v)
            encoded[mask]=-(image+1) if flip else image+1
            mat[mask*side+image]+= -value if flip else value
    for mask,prev,last,coef in terms:
        for target,_,_,_ in terms:
            mat[mask*side+target]*=coef
    initial=sum(src.values())*comb(2*r-2,r-1)
    results={}
    for perm in targets:
        result=initial
        for mask,prev,last,coef in terms:
            code=encoded[prev]
            used=abs(code)-1
            v=perm[last]
            flip=(code<0)^(((used>>v).bit_count()&1)>0)
            image=used|(1<<v)
            encoded[mask]=-(image+1) if flip else image+1
            w=mat[image*side+mask]
            result+= -w if flip else w
        results[perm]=result
    return results


def terminal(test,p,a,r,aa,bb):
    assert r<=8 and len(a)==1
    b={test.color[x] for x in p}-a
    assert len(b)==1
    n=Counter(test.color[x] for x in p)
    left={cap:test.raw(row) for cap,row in aa}
    right={cap:test.raw(row) for cap,row in bb}
    scale=factorial(r)*factorial(r-1)
    L=apply_pairing(r,{v:pair[0][0] for v,pair in right.items()},left)
    R=apply_pairing(r,{u:pair[0][0] for u,pair in left.items()},right)
    total=[sum(v*left[x][0][0] for x,v in L.items()),0,0,0]
    assert total[0]==sum(v*right[x][0][0] for x,v in R.items())
    tok=Counter()
    for table,coeff in ((left,L),(right,R)):
        for key,(x,s) in table.items():
            w=coeff[key]
            for k in (1,2,3):
                total[k]+=w*x[k]
            for token,value in s.items():
                tok[token]+=w*value
    extra={}
    for (x,y),count in test.events.items():
        if x[0] in b and y[0] in a:
            x,y=y,x
        if x[0] not in a or y[0] not in b:
            continue
        if n[x[0]]%2:
            value=tok[y]//n[x[0]]
            assert value*n[x[0]]==tok[y]
        elif n[y[0]]%2:
            value=tok[x]//n[y[0]]
            assert value*n[y[0]]==tok[x]
        else:
            if x not in extra:
                extra[x]=apply_pairing(r,{u:pair[1][x] for u,pair in left.items()},right)
            value=sum(w*right[v][1][y] for v,w in extra[x].items())
        total[3]+=count*value
    assert all(x%scale==0 and x>=0 for x in (*total,*tok.values()))
    return tuple(x//scale for x in total),{i:x//scale for i,x in tok.items()}


def narrow(p,color):
    """Decide whether this prescribed component is within the finite atlas."""
    labels=Counter(color[x] for x in p)
    if len(labels)>3 or max(labels.values())>30:
        return False
    left,r=sector(p,color)
    if r<=2:
        return True
    if len(labels)==2:
        return r<=6 or (r<=8 and any(v%2 for v in labels.values()))
    if r>3:
        return False
    _,aa,bb=split_at(p,color,left)
    return all(narrow(row,color) for group in (aa,bb) for _,row in group)
