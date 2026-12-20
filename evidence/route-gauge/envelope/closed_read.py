"""Fixed-menu proof. Read only the two input files and the declared slot tables."""
from fractions import Fraction as F
from gzip import decompress
from hashlib import sha256
from itertools import combinations
from pathlib import Path
import json

from check import Graph, exp_neg, log_ratio, native_bytes, show


HERE=Path(__file__).resolve().parent
P,R,D = 49900000,299401,3992001026633
W = [1<<i for i in range(16)]+[27265]
N=500000


def tally(group,code):
    if group=="low":
        k=code&8191
        start=code>>13
        return (3333*start+500*k-k//128,20*start+3*k,
                266640594*start+40002825*k-200031*(k//128))
    h=sum(w for i,w in enumerate(W) if code>>i&1)
    return P-500*h,R-3*h,D-40000000*h


def slot_word(tbl,code):
    return tuple(1+(a if bit<0 or not code>>bit&1 else b) for a,b,bit in tbl)


def verify_state(tbl,bits):
    assert len(tbl)==500 and {bit for a,b,bit in tbl if bit>=0}==set(range(bits))
    for mask in range(-1,bits):
        sub=[q for q in tbl if q[2]==mask]
        assert sorted(a for a,b,i in sub)==sorted(b for a,b,i in sub)
        assert all((a==b)==(mask<0) for a,b,i in sub)
    assert sorted(a for a,b,bit in tbl)==list(range(500))


def physical(data,state):
    root=slot_word(state["low"],0)
    assert native_bytes(data,root)==(data,(0,0))
    graph=Graph.parse(data)
    assert graph.n==500 and graph.L==1 and not graph.edges
    assert set(graph.windows[1:])=={(1,500)} and set(graph.quality[1:])=={58082}
    base=graph.judge(root).C
    assert base==49313144930 and base+D<=graph.B
    print("raw",sha256(data).hexdigest(),"B",graph.B,"low C",base,"high C",base+D)
    for group,bits in (("low",14),("high",17)):
        tbl=state[group]
        verify_state(tbl,bits)
        count=0
        for size in (0,1,2,3,bits):
            for chosen in combinations(range(bits),size):
                mask=sum(1<<j for j in chosen)
                expected=tally(group,mask)
                word=slot_word(tbl,mask)
                grade=graph.judge(word)
                assert grade.legal and (grade.G,grade.R,grade.C-base)==expected
                length,fee=graph.L,0
                for i in word:
                    fee+=length*graph.p[i]+graph.q[i]*graph.O[i]
                    length+=graph.O[i]
                assert fee==grade.C
                count+=1
        print("direct",group,count)
    return graph.B,base


def A(k):
    assert 0<=k<=8191
    return tally("low",8192+k)


def H(h):
    assert 0<=h<=92800
    return tally("high",h if h<65536 else 65536+h-27265)


def menu():
    assert tally("low",0)==(0,0,0) and H(0)==(P,R,D)
    gains={0,P}
    gc=gr=None
    for group,indices in ((A,range(8192)),(H,range(1,92801))):
        for i in indices:
            g,r,c=group(i)
            assert 0<g<P and 0<r<R and 0<c<D and g not in gains
            gains.add(g)
            x,y=P*c-D*g,P*r-R*g
            assert min(x,y)>0
            gc=x if gc is None else min(x,gc)
            gr=y if gr is None else min(y,gr)
    assert len(gains)==100994
    print("menu",len(gains),"minimum P*C-D*g",gc,"minimum P*r-R*g",gr)


def envelope(B,base):
    def advantage(fav,alt,j):
        g,r,c=fav
        u,v,w=alt
        return log_ratio(500*j+g,500*j+u)[0]-F(r-v,N)-F(c-w,B)
    # A changes its floors only once every 128 steps. For every step verify
    # both oriented comparisons at j(k) and j(k+1), caching equal pairs.
    checks={}
    for i in range(8191):
        a,b=A(i),A(i+1)
        key=(i//128,(i+1)//128)
        if key not in checks:
            checks[key]=(advantage(a,b,99999-i),advantage(b,a,99998-i))
    low_step=min(min(t) for t in checks.values())
    low_edge=min(advantage(A(0),(0,0,0),99999),advantage((0,0,0),A(0),100000))
    high_step=min(advantage(H(0),H(1),208),advantage(H(1),H(0),209))
    cross1=advantage(A(7428),H(99791-7428),92571)
    cross2=advantage(H(99791-7429),A(7429),92570)
    print("log lower A steps, low, H steps, cross",*[show(x,21) for x in (low_step,low_edge,high_step,cross1,cross2)])
    gap=min(low_step,low_edge,high_step,cross1,cross2)
    assert gap>0
    selected=set()
    for j in range(100001):
        k=99999-j
        a=max(0,min(k,8191))
        h=max(0,min(j-208,92800))
        if j>0:
            assert H(h)[0]>A(min(8191,k+1))[0]
        row=("low",0) if j==100000 else ("low",8192+a) if k<=7428 else ("high",h)
        if j<209:
            assert row==("high",0)
        else:
            assert row not in selected
        selected.add(row)
    assert len(selected)==99793
    cap=100*exp_neg(F(base+D,B)+F(R,N))[0]
    assert cap>36
    victory=cap*gap/(1+gap)
    print("distinct",len(selected),"raw champion lower",show(cap,9),"raw gap lower",show(victory,21))
    if B==10002112950596:
        assert victory>F(177,10**12)


if __name__=="__main__":
    assert __debug__
    state=json.loads((HERE/"closed.json").read_bytes())
    menu()
    prev=None
    for name in ("closed","closed-rounded"):
        data=decompress((HERE/(name+".in.gz")).read_bytes())
        if prev is not None:
            assert prev.split(b"\n",1)[1]==data.split(b"\n",1)[1]
        prev=data
        B,base=physical(data,state)
        envelope(B,base)
