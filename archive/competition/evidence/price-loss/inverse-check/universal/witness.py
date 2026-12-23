"""Two explicit prescribed menus, one with three words, one with a fourth supporter."""
from hashlib import sha256
from decimal import localcontext
from fractions import Fraction as F
from itertools import pairwise
import gzip
import sys
import json
from verify import HERE,TICKS,CANDIDATE
from enclosure import score, difference, interval

sys.path.insert(0,str(HERE.parents[2]/"given-routes"))
from given_routes import Graph
from native_input import native_bytes

ALT=(10118764,3408073460273,1171086248853)
OMEGA=F(3408073460273,1260285812500)


def number(k):
    return str(k//1000) if not k%1000 else f"{k//1000}.{k%1000:03}"


def three(name="three"):
    L=list(range(1,501))
    cold=list(range(2,487,2))+list(range(1,487,2))
    if name=="three":
        H=list(range(500,490,-1))+[488,490,489]+list(range(487,0,-1))
        Fseq=[480,306,131]+[130]*8+[129,129,128]
        d,s,e,price_cut=87,2,1,{2,4,6,225}
        B=ALT[1]
        m,_,W,N,A=TICKS[0]
    else:
        assert name=="large"
        H=list(range(500,493,-1))+[488]+list(range(493,488,-1))+list(range(487,0,-1))
        Fseq=[455,246]+[137]*10+[136]*2
        d,s,e,price_cut=93,1,2,{2,4,6,8}
        B=3408048520423
        m,_,W,N,A=TICKS[1]
    assert sum(Fseq)==2343
    M=cold.copy()
    for x,t in enumerate(Fseq,487):
        M.insert(len(M)-t,x)
    words=[L,H,M]
    edge=[set(pairwise(p)) for p in words]
    assert not edge[0]&edge[1]
    g={p:(100000,1000) for p in edge[1]}
    for i,G,R in ((0,49900000-W,0),(2,49900000-W+A,m)):
        other=set.union(*(e for j,e in enumerate(edge) if j!=i))
        for p in sorted(edge[i]-other):
            a,b=min(100000,G),min(1000,R)
            g[p]=(a,b)
            G-=a
            R-=b
        assert G==R==0
    lines=[f"500 1 {B}"]
    for x in L:
        q=(N-49900000)//500+(x<=N%500)
        output=0 if x<=486 else 50000-{487:d,488:s}.get(x,0)
        price=(10000 if x<=487 else 1)-(x in price_cut)-e*(x==487)
        lines.append(f"{number(q)} {output} {price} 1")
    for i in (0,1):
        for x in L:
            lines.append(" ".join(number(g.get((x,y),(0,0))[i]) for y in L))
    lines.extend(["0"]+["1 500"]*500)
    raw=("\n".join(lines)+"\n").encode("ascii")
    path=HERE/(name+".in.gz")
    if "--record" in sys.argv:
        with path.open("xb") as f:
            f.write(gzip.compress(raw,mtime=0))
    assert gzip.decompress(path.read_bytes())==raw
    return raw,words


def four():
    path=HERE.parents[1]/"chords/rigidity/attain.in.gz"
    raw=gzip.decompress(path.read_bytes())
    g=Graph.parse(raw)
    L=list(range(1,501))
    # The unique 499 saturated edges already specify H.
    edges=[(x,y) for x in L for y in L if g.G[x][y]==100000 and g.R[x][y]==1000]
    links=dict(edges)
    assert len(links)==len(edges)==499
    H=list(set(links)-set(links.values()))
    assert len(H)==1
    for _ in range(499):
        H.append(links[H[-1]])
    fixed={x for x in L if H[x-1]==x}
    free=[x for x in L if x not in fixed]
    assert fixed==set(range(16,485,2))
    S=L.copy()
    for p,q in zip(free[15:233],free[16:233]+[free[15]],strict=True):
        S[p-1]=q
    M=L.copy()
    other=iter(x for x in H if x>=489)
    cold=iter(x for x in H if x<=486 and x not in fixed)
    for j,p in enumerate(free,1):
        if j==7:
            M[p-1]=487
        elif j==96:
            M[p-1]=488
        elif 184<=j<=196 and j!=189:
            M[p-1]=next(other)
        else:
            M[p-1]=next(cold)
    return raw,[L,H,M,S]


def audit(raw,words,costs):
    g=Graph.parse(raw)
    assert g.B==costs[1] and g.n==500 and g.Q==6094284
    name="four" if len(words)==4 else "three"
    text="".join(" ".join(map(str,w))+"\n" for w in words).encode("ascii")
    path=HERE/f"{name}.txt"
    if "--record" in sys.argv:
        with path.open("xb") as f:
            f.write(text)
    assert path.read_bytes()==text
    rows=[]
    values=[]
    report={}
    for kind,w in zip("LHMS",words):
        assert native_bytes(raw,w)==(raw,(0,0))
        a=g.judge(w)
        assert a.legal
        length,fee=g.L,0
        for x in w:
            fee+=length*g.p[x]+g.O[x]*g.q[x]
            length+=g.O[x]
        assert fee==a.C
        # Third calculation by directly summing all ordered position pairs.
        f=g.L*sum(g.p)+sum(g.O[i]*g.q[i] for i in w)
        assert f+sum(g.O[i]*g.p[j] for k,i in enumerate(w) for j in w[k+1:])==a.C
        z=score(a.G+g.Q,49900000+g.Q,a.C,g.B,a.R)
        with localcontext() as ctx:
            ctx.prec=70
            assert z[0]<F(a.score)<z[1]
        rows.append((a.C,a.G,a.R))
        report[kind]=dict(C=a.C,G=a.G,R=a.R,points=interval(z,40))
        values.append(z)
    L,H,M=rows[:3]
    assert tuple(t[0] for t in rows[:3])==costs
    m,l,W,N,A=TICKS[0]
    assert (m,W,A,N)==(M[2],H[1]-L[1],M[1]-L[1],49900000+g.Q)
    assert H[2]==499000 and L[2]==0 and H[1]==49900000
    assert m*W-H[2]*A==l
    assert values[2][0]>values[1][1]>values[1][0]>values[0][1]
    res=dict(raw_sha=sha256(raw).hexdigest(),words_sha=sha256(text).hexdigest(),
             words=report,gap=interval(difference(values[2],values[1]),40))
    Tnum=W*(M[0]-L[0])-A*(H[0]-L[0])
    assert Tnum<0
    if len(rows)==3:
        assert OMEGA*Tnum/g.B+F(l,500000)==0
        assert F(8,3)<OMEGA<F("2.713")
        res["threshold"]=str(OMEGA)
    else:
        S=rows[3]
        assert S[0]==L[0] and values[1][0]>values[3][1]
        u=F(M[0]-L[0],H[0]-L[0])
        v=(m-u*H[2])/S[2]
        assert u>0 and v>0 and u+v<1
        assert u*H[0]+(1-u-v)*L[0]+v*S[0]==M[0]
        assert u*H[2]+v*S[2]==m
        extra=W*u+(S[1]-L[1])*v-A
        assert extra>0
        res["mix"]=dict(L=str(1-u-v),H=str(u),S=str(v),extra_milli=str(extra))
    # Monotone decrease of P_M-P_H for any B>=H follows by convexity, x*P_M(H)<P_H(H).
    assert F(M[0],H[0])*values[2][1]<values[1][0]
    after=difference(score(N-W+A,N,M[0],H[0]+1,m),
                     score(N,N,H[0],H[0]+1,499000))
    assert after[1]<F("8.21392740925238")
    res["gap_vs_H_after_budget_plus_one"]=interval(after,40)
    return res


if __name__=="__main__":
    res=dict(three=audit(*three(),ALT),four=audit(*four(),CANDIDATE))
    assert F(res["three"]["gap"][0])>F(res["four"]["gap"][1])
    text=json.dumps(res,indent=2)+"\n"
    path=HERE/"witness.json"
    if "--record" in sys.argv:
        with path.open("x",encoding="ascii",newline="\n") as f:
            f.write(text)
    assert path.read_bytes()==text.encode("ascii")
    print(sha256(text.encode()).hexdigest())
