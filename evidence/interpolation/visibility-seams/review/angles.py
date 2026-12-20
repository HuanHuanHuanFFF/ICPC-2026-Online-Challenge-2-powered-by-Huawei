"""Cubic integer margins and actual physical contacts, independent of the upstream verifier."""

import csv
from fractions import Fraction as F
import gzip
from hashlib import sha256
from io import StringIO
from itertools import permutations,pairwise,product
import json
from pathlib import Path
import re

ROOT=Path(__file__).resolve().parent.parent
TRI_SHA='7ba9574e69722c62df50542a62a04da05f0dff3a52e012e34f9235368300e7f9'


def scalar(x):
    assert re.fullmatch(rb'[0-9]+(?:\.[0-9]{1,3})?',x)
    a,_,b=x.partition(b'.')
    return 1000*int(a)+int(b.ljust(3,b'0'))


def prefix(h):
    # Solve the original windows on the small physical prefix, without assuming a bit order.
    windows={6:[(1,6),(2,3),(2,3),(4,5),(4,5),(1,6)]}.get(h,
              [(i|1,(i|1)+1) for i in range(h)])
    legal=[]
    for seq in permutations(range(1,h+1)):
        if all(windows[x-1][0]<=j<=windows[x-1][1] for j,x in enumerate(seq,1)):
            legal.append(seq)
    assert len(legal)==2**(h//2)
    return windows,legal


def contacts():
    # AB uses the left A port. CA uses the right A port. BC uses the right B and left C.
    windows,sequences=prefix(6)
    cells={}
    for source,target in (((1,6),(2,3)),((3,2),(4,5)),((5,4),(6,1))):
        for x,y in product((0,1),repeat=2):
            key=source[x],target[y]
            assert key not in cells and key[0]!=key[1]
            cells[key]=2*x+y
    active={}
    for seq in sequences:
        bits=tuple(int(seq[j]!=j+1) for j in (0,1,3))
        assert bits not in active and sorted(seq[::5])==[1,6]
        labels=[cells.get(edge) for edge in pairwise(seq)]
        a,b,c=bits
        assert labels==[2*a+b,None,2*b+c,None,2*c+a]
        active[bits]=labels[::2]
    assert len(cells)==12 and len(active)==8
    return cells,active


def score(q,x,r):
    # Positive exponential through order twelve, geometric bound on the rest. Invert at the end.
    exponent=F(500,10**15)+F(r,500000)
    assert 0<exponent<F(1,100)
    term=total=F(1)
    for j in range(1,13):
        term=term*exponent/j
        total+=term
    tail=term*exponent/13/(1-exponent/14)
    base=F(100*x,q+49900000)
    return base/(total+tail),base/total


def interval(lo,hi,digits=27):
    scale=10**digits
    assert 0<=lo<=hi
    return [f'{v//scale}.{v%scale:0{digits}d}' for v in (lo*scale//1,-(-hi*scale//1))]


def raw_gap(q,h,r,z,t,inside):
    a,b=score(q,h,r)
    c,d=score(q,h+z,r+t)
    lo,hi=(c-b,d-a) if inside else (a-d,b-c)
    return lo,hi


def frozen(name):
    return gzip.decompress((ROOT/name).read_bytes())


def check_native(name,k,p,q,extra):
    raw=frozen(name+'.in.gz')
    tokens=iter(raw.split())
    assert [int(next(tokens)) for _ in range(3)]==[500,1,10**15]
    for i in range(500):
        assert scalar(next(tokens))==q//500+int(i<q%500)<=100000
        assert [int(next(tokens)) for _ in range(3)]==[0,1,1]
    actual={}
    for col,maximum in enumerate((100000,1000)):
        for u in range(1,501):
            for v in range(1,501):
                val=next(tokens)
                if val==b'0':
                    continue
                amount=scalar(val)
                assert amount<=maximum
                if amount:
                    assert u!=v
                    actual.setdefault((u,v),[0,0])[col]=amount
    assert int(next(tokens))==0
    windows,words=prefix(2*p)
    windows.extend((i|1,(i|1)+1) for i in range(2*p,2*k))
    windows.extend((i+1,i+1) for i in range(2*k,500))
    assert all((int(next(tokens)),int(next(tokens)))==target for target in windows)
    assert next(tokens,None) is None
    if name=='square':
        assert all(x<=8 and y<=8 for x,y in actual)
        approved=[]
        reference=score(q,50000000,1500)
        for w in words:
            values=[sum(actual.get(edge,[0,0])[t] for edge in pairwise(w)) for t in (0,1)]
            a,b=(sum(int(w[i]!=i+1) for i in indices) for indices in ((0,2),(4,6)))
            assert q+values[0]==50000000+(0,-59950,60050)[a]+(0,60050,-59950)[b]
            assert values[1]==1500+(0,-600,600)[a]+(0,600,-600)[b]
            lo,hi=score(q,q+values[0],values[1])
            if a+b==3:
                assert hi<reference[0]-F(1,10**10)
            else:
                assert (lo,hi)==reference or lo>reference[1]+F(1,10**10)
                approved.append(w)
        assert len(approved)==12
    else:
        # Neutral contacts between switches, to fixed suffixes and across unused tasks are all zero.
        expected={(i+2,i+1):[400,4] for i in range(2*p,2*k,2)}
        expected.update({edge:val for edge,val in extra.items() if any(val)})
        assert actual==expected
    return dict(sha=sha256(raw).hexdigest(),used_cells=len(actual),orders=len(words))


def rows():
    raw=frozen('triangle.csv.gz')
    assert sha256(raw).hexdigest()==TRI_SHA
    reader=csv.reader(StringIO(raw.decode('ascii')))
    assert next(reader)==['k','d','g','c','Q','A','B','a','b']
    result={}
    for row in reader:
        k,d,g,c,q,A,B,a,b=map(int,row)
        assert (k,d) not in result and (g,c)==(400,4)
        assert q==50000000+200*d-500-400*(k-3)
        assert 49901300<=q<=49999700
        assert 97831<=A<=100000 and 99558<=B<=116003 and A!=B
        assert 977<=a<=998 and 995<=b<=1160 and a!=b
        result[k,d]=q,A,B,a,b
    expect={(k,d) for k in range(4,251) for d in range(3,127) if k-2*d+4>=2}
    assert expect==set(result) and len(result)==15376
    return result


def layers(table,k,d,p):
    if p==2:
        J=k-d+2
        assert 1<=J<=250
        q=50000000-400*J-200*(d-1)-40
        h=q+400*J
        return q,h,4*J,[(400*J,4*J),(400*J+400,4*J+4),(800,8)]
    q,A,B,a,b=table[k,d]
    return q,q+400*(k-3),4*(k-3),[(3*A,3*a),(A+B,a+b),(B,b),(0,0)]


def physical(table):
    cases={}
    cells,states=contacts()
    for (k,d),(q,A,B,a,b) in table.items():
        tags=[[A,a],[B//2,b//2],[(B+1)//2,(b+1)//2],[0,0]]
        assert all(0<=x<=100000 and 0<=y<=1000 for x,y in tags)
        _,_,_,group=layers(table,k,d,3)
        for bits,idx in states.items():
            sums=tuple(sum(tags[t][l] for t in idx) for l in (0,1))
            assert sums==group[sum(bits)]
        if (k,d)==(250,64):
            cases['triangle']=check_native('triangle',k,3,q,{pair:tags[v] for pair,v in cells.items()})
    _,small=prefix(4)
    count=0
    for k in range(3,251):
        for d in range(2,(k+1)//2+1):
            count+=1
            q,_,_,group=layers(table,k,d,2)
            assert 0<q<=50000000
            J=k-d+2
            special={(2,1):[400,4],(4,3):[400,4]}
            for seq in small:
                n=int(seq[0]==2)+int(seq[2]==4)
                special[seq[1],seq[2]]=[400*J,4*J] if n<2 else [0,0]
                assert group[n]==tuple(sum(special.get(e,[0,0])[v] for e in pairwise(seq)) for v in (0,1))
            assert len(special)==6
            if (k,d)==(250,64):
                cases['edge']=check_native('edge',k,2,q,special)
    assert count==15500
    cases['square']=check_native('square',4,4,49850050,{})
    return cases


def polynomial(z,t,h):
    P=2*h+z
    N=10**6*(3*z*P*P+z**3)-3*t*P**3
    return N,P


def review(table):
    # u is 10^9 times the numerator, v the unscaled denominator without 1,500,000.
    counts=[0,0]
    extremes=[]
    for (k,d),data in table.items():
        m=k-3
        q,h,r0,items=layers(table,k,d,3)
        assert 50000100<=h<=50024700
        for s,(g,r) in enumerate(items[:3]):
            assert q+g>50000000
            at=min(m,d-1-s)
            for x in range(at,min(m,at+1)+1):
                z,t=q+g+400*x-h,r+4*x-r0
                N,P=polynomial(z,t,h)
                assert 0<1000*z<3*P
                if s==2:
                    assert 1000*z<P
                accepted=x==at
                u=(1 if accepted else -1)*10**9*N
                v=P**3
                assert 0<u<2**127
                counts[int(not accepted)]+=1
                if accepted and u>7950*v:
                    continue
                if not accepted and u>9000*v:
                    continue
                if accepted:
                    assert 7359*v<u<7360*v
                else:
                    assert 8524*v<u<8525*v
                assert s==2
                lo,hi=raw_gap(q,h,r0,z,t,accepted)
                extremes.append(dict(k=k,d=d,s=s,x=x,accepted=accepted,z=z,t=t,h=h,N=N,
                                     gap=interval(lo,hi)))
    assert counts==[46128,46124]
    assert [(v['k'],v['d']) for v in extremes]==[(133,34),(138,12),(139,12)]
    assert F(extremes[2]['gap'][1])<F(extremes[1]['gap'][0])
    result={'triangle':{'inside_edges':extremes[0],'outside':extremes[2]},'edge':{}}
    q,h,r0,_=layers(table,250,2,2)
    for u,kind in ((1,'inside_edges'),(2,'outside')):
        result['edge'][kind]=dict(k=250,d=2,gap=interval(*raw_gap(q,h,r0,400*u,4*u,u==1)))
    upstream=json.loads((ROOT/'verify.json').read_bytes())
    for name,items in result.items():
        for kind,local in items.items():
            old=upstream[name][kind]
            assert (local['k'],local['d'])==(old['k'],old['d'])
            v=F(old['strictly_larger_than'])
            lo,hi=map(F,local['gap'])
            assert v<lo<=hi<v+F(1,10**22)
    return dict(checks=counts,near=extremes,cross=result)


def run():
    table=rows()
    return dict(physical=physical(table),integers=review(table))


if __name__=='__main__':
    if not __debug__:
        raise RuntimeError('Enable assertions')
    print(json.dumps(run(),indent=2))
