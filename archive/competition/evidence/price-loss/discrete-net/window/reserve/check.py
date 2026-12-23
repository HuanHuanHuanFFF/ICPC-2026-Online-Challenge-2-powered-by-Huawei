"""Independent readback of the fixed 500-task window graph and the menu minus U."""
from fractions import Fraction as F
from hashlib import sha256
from pathlib import Path
from itertools import permutations,combinations,pairwise
import gzip
import json
import sys

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[3]/"given-routes"))
sys.path.insert(0,str(HERE.parents[2]/"inverse-check"))
from given_routes import Graph
from native_input import native_bytes
from enclosure import interval,score,difference

ROOT=HERE.parents[2]
RAW=gzip.decompress((ROOT/"chords/rigidity/attain.in.gz").read_bytes())
GRAPH=Graph.parse(RAW)
L,H,M,U=[list(map(int,t.split())) for t in (ROOT/"inverse-check/universal/four.txt").read_bytes().splitlines()]
CL=10118764
CH=3408073460267
D=CH-CL
G0=1498912
W=48401088
I=499000
T=500000000
N=55994284
A=(8,7,9,6,10,5,11,2,12,3,13,4,14,1)
Z=(8,7,9,6,10,5,11,4,12,3,13,2,14,1,15)
s=4499110000
b=499130000
G=10242400
R=436000
cut=F(17177479,740398)
rS=F(G*D-W*s,R*D-I*s)
aS=F(W-I*rS,D)
aH=F(W-G,D-s)
rV=F(9995200,432000)
rB=F(47200*(s-b)-200000*b,2000*(s-2*b))


def block(w):
    return (" ".join(map(str,w))+"\n").encode("ascii")


def bounds(row):
    x,r,g=row
    return score(N-W+g,N,CL+x,CH,r)


def read(w):
    a=GRAPH.judge(w)
    assert a.legal
    total=0
    length=1
    for x in w:
        total+=length*GRAPH.p[x]+GRAPH.O[x]*GRAPH.q[x]
        length+=GRAPH.O[x]
    assert total==a.C
    row=(a.C-CL,a.R,a.G-G0)
    l,h=bounds(row)
    assert l<F(a.score)<h
    return row


def moved(w,c):
    p=[j for j in L if j not in range(16,485,2)]
    cells=[w[j-1] for j in p]
    cells.remove(17)
    cells.insert(c-1,17)
    z=w.copy()
    for j,t in zip(p,cells,strict=True):
        z[j-1]=t
    return z


def native():
    assert sha256(RAW).hexdigest()=="a0b71b869b77e5ad712f6698cb825a0ba71688458189ffcabde095c43f7465e2"
    assert GRAPH.B==CH and 100000*499+GRAPH.Q==N and GRAPH.L==1
    for w in (L,H,M,U):
        assert native_bytes(RAW,w)==(RAW,(0,0))
    assert set(x for x in L if GRAPH.windows[x][0]==GRAPH.windows[x][1])==set(range(16,485,2))
    found=set()
    for i,(lo,hi) in enumerate(GRAPH.windows):
        if lo>=hi:
            continue
        for left in (True,False):
            win=list(GRAPH.windows)
            win[i]=(lo+int(left),hi-int(not left))
            legal=[win[i][0]<=w.index(i)+1<=win[i][1] for w in (L,H,M,U)]
            if legal==[True,True,True,False]:
                found.add((i,left))
    assert found=={(17,False)}|{(j,True) for j in range(19,452,2)}
    for tag in ("one","all"):
        data=gzip.decompress((HERE.parent/f"{tag}.in.gz").read_bytes())
        expected={(17,False)} if tag=="one" else found
        t=Graph.parse(data)
        assert all(t.judge(w).legal for w in (L,H,M))
        assert not t.judge(U).legal
        assert RAW.splitlines()[:-500]==data.splitlines()[:-500]
        for i in L:
            l,h=GRAPH.windows[i]
            assert t.windows[i]==(l+int((i,True) in expected),h-int((i,False) in expected))
    # Exact 435 domains, using only arrangements with c=16+n or c=233,n=0.
    zero=[]
    for n in range(218):
        w=moved(L,16+n)
        assert w.index(17)==16+2*n
        assert sum(w[j-3]==j for j in range(19,452,2))==n
        x,r,g=read(w)
        assert x==0
        if 0<n<216:
            assert 0<r<432000 and g<rV*r
        zero.append((x,r,g))
    p=moved(H,233)
    assert read(p) and p[450]==17 and all(p[j-3]!=j for j in range(19,452,2))
    distinct=set()
    for top in [False,True]:
        for cap in range(218):
            allowed=tuple(n for n in range(218) if n<=cap and (not top or n<217))
            distinct.add((allowed,not top))
    assert len(distinct)==435
    return dict(single=len(found),domains=len(distinct),v=zero[216],u=zero[217])


def reserves():
    V=moved(L,232)
    P=U.copy()
    P[485],P[486]=P[486],P[485]
    S=[]
    for u in permutations(range(3,7)):
        if u.index(3)>u.index(4) or any(i>x for i,x in enumerate(u,2)):
            continue
        w=U[:485]+[486+i for i in (1,2,*u,8,7,9,0,10,11,12,13,14)]
        S.append(w)
    assert len(S)==6
    assert read(V)==(0,432000,9995200)
    assert read(P)==(b,434000,10042400)
    assert all(read(w)==(s,R,G) for w in S)
    preserved=set()
    for label in range(17,452,2):
        def conflict(w):
            return w.index(label)+1==(451 if label==17 else label-2)
        assert all(conflict(w) for w in [P,*S])
        if not conflict(V):
            preserved.add(label)
    assert preserved=={17,451}
    return V,P,S

def pressure(a,t,row):
    x,r,g=row
    return g-t*r-a*x


def angular(rows):
    assert 0<rB<rV<F("23.2")<cut<rS<F("23.6")<F(W,I)
    # All rows here are distinct readings, even if six arrangements implement S.
    expected={"L":(0,0,0),"V":(0,432000,9995200),"B":(b,434000,10042400),
              "S":(s,436000,10242400),"H":(D,I,W)}
    assert all(rows[t]==v for t,v in expected.items())
    nodes={"VB":(F(47200,b),0),"BS":(F(200000,s-b),0),"SH":(aH,0),
           "VBS":((47200-rB*2000)/b,rB),"LVS":((G-rV*R)/s,rV),
           "LSH":(aS,rS),"LH":(0,F(W,I))}
    for names,(fee,t) in nodes.items():
        values={n:pressure(fee,t,p) for n,p in rows.items() if n!="U"}
        assert set(names)=={n for n,v in values.items() if v==max(values.values())}
    assert nodes['VB'][0]>nodes['BS'][0]>nodes['SH'][0]
    # Equal-cost/risk mixture dominating M.
    xm,rm,gm=rows["M"]
    vs=F(rm*D-I*xm,R*D-I*s)
    vh=F(xm-vs*s,D)
    vl=1-vs-vh
    assert min(vs,vh,vl)>0 and vs*R+vh*I==rm
    gap=vs*G+vh*W-gm
    assert gap>0
    def omega(c):
        return F((W-I*c)*CH,500000*c*D)
    def knot(c):
        return F(W-I*c,D)
    assert pressure(knot(cut),cut,rows["M"])==0
    assert pressure(knot(F("23.2")),F("23.2"),rows["M"])==F(1227,17040316707515)
    rays={n:F(nodes[n][0]*CH,500000*nodes[n][1]) for n in ("LSH","LVS","VBS")}
    assert omega(F("23.6"))<rays["LSH"]<omega(cut)<rays["LVS"]<rays["VBS"]
    # Cheap branches: the original t=23.6 bounds, with t=23.2 after removing all n=217.
    known=json.loads((ROOT/"chords/rigidity/planes.json").read_text())
    assert [known[k]["upper"][0] for k in ("ordinary_0","ordinary_1","ordinary_2","bare","marked_tail")]==[
        612468,20795438,466938,117408,16891588]
    assert 0<aH*s<F("50442")
    assert aH*s*(1-F(9451*T,10*D))<F("46693.8")
    assert F("11740.8")+47200>aH*s
    assert min(F("61246.8"),F("2079543.8"),F("1689158.8"))>aH*s
    assert 87*40000+2*50014+650000<4300000
    assert 31*T-4300000<32*T-450000000
    assert 2*T-450000000>b
    assert 8*T-450000000>F(b+s,2)
    assert 10*T-450000000>s
    return dict(normals={n:[str(a),str(t)] for n,(a,t) in nodes.items()},
                mixture=list(map(str,[vl,vh,vs,gap])),rays={n:str(v) for n,v in rays.items()},
                pressure_s=str(pressure(knot(F("23.2")),F("23.2"),rows["S"])))


def thermal():
    # Rank restrictions on actual touched vertices in the terminal part.
    caps=[[0]*8 for _ in range(14)]
    for mask in range(8192):
        edges=[e for i,e in enumerate(pairwise(A)) if mask>>i&1]
        touch={x for e in edges for x in e}
        d=list(range(15))
        for i,j in edges:
            d[i]=min(d[i],7)
            d[j]=min(d[j],8 if i==7 else 7)
        for i in reversed(A):
            for j in A[A.index(i)+1:]:
                if i<j or (i in touch and j in touch):
                    d[i]=min(d[i],d[j]-1)
        if any(d[i]<-1 for i in touch):
            continue
        if any(sum(d[i]<=w for i in touch)>w+2 for w in range(-1,15)):
            continue
        bmin=max(sum(v<=w for v in d[1:])-w-2 for w in range(-1,15))
        amin=sum(v<=7 for v in d[8:])
        for b0 in range(max(bmin,0),min(14,15-len(touch))):
            for a in range(amin,min(8,b0+3)):
                caps[b0][a]=max(caps[b0][a],len(edges))
    for b0,cells in enumerate(caps):
        for a,value in enumerate(cells):
            old=min(13-b0,6,2 if b0==0 else 4 if b0<=2 else 6,0 if not a else max(2,2*a-1))
            assert value<=old
    return caps


def terminal(caps):
    cases=0
    cold=0
    worst=[]
    light=[]
    rough=[]
    for b0 in range(14):
        z=b0+2
        debt={}
        for rest in combinations(range(1,14),b0):
            cold+=1
            labels=set(rest)|{14,15}
            hits=sum(i in labels and j in labels for i,j in pairwise(Z))
            for v in range(hits+1):
                debt[v]=min(debt.get(v,10**6),2*sum(14-j for j in rest))
        for v,extra in debt.items():
            for a in range(min(z,7)+1):
                for u in range(caps[b0][a]+1):
                    cases+=1
                    f=8*a+a*(a-1)//2+(z-a)*(z-a-3)//2+z-1+extra
                    lost=200000+76839*b0+100000*int(a>0 and v==z-1)
                    g=G+100000*(u+v)-lost
                    r=434000+1000*(u+v)
                    desc=(z,a,u,v,f)
                    if f<=9:
                        light.append(desc)
                        assert z<=3 and v==0 and (u==0 or z==2 and a==1)
                    if extra==0 and z==2 and a==1 and u==2:
                        assert v==0 and f==8 and g==G and r==R
                        continue
                    def gap(x):
                        return min(G+aH*(x-s)-g,aS*x+rS*r-g)
                    simple=max(s,T*f-450000000)
                    prior=gap(simple)
                    if prior<=0:
                        rough.append((str(prior),desc))
                    if z in (5,6) and a==4 and u==6:
                        f+=7
                    x=max(s,T*f-450000000)
                    if z==3 and f==31:
                        x=31*T-4300000
                    exact=gap(x)
                    assert exact>0,(desc,exact)
                    worst.append((exact,desc))
    assert cold==8192 and min(worst)[0]>F(120)
    tight=U[:482]+[487,484]+[486+i for i in (2,3,4,5,8,7,9,6,10,-3,-1,0,11,12,13,14)]
    xt,rt,gt=read(tight)
    assert 134<G+aH*(xt-s)-gt<135
    return dict(cold=cold,cases=cases,light=light,rough=rough,
                minimum=[str(min(worst)[0]),min(worst)[1]],tight=[xt,rt,gt,str(G+aH*(xt-s)-gt)])


def main():
    checks=native()
    v,p,sw=reserves()
    labels=["L","H","M","U","V","B"]+[f"S{i+1}" for i in range(6)]
    words=[L,H,M,U,v,p,*sw]
    rows={n:read(w) for n,w in zip(labels,words,strict=True)}
    points={k:rows[k] for k in labels[:6]}
    points["S"]=rows["S1"]
    assert max(bounds(points[k])[1] for k in ("L","U","V","B","S"))<bounds(points["H"])[0]
    gap=difference(bounds(points["M"]),bounds(points["H"]))
    text=b"".join(map(block,words))
    doc=dict(raw=sha256(RAW).hexdigest(),words=sha256(text).hexdigest(),order=labels,
             rows=rows,scores={k:interval(bounds(v),30) for k,v in points.items()},gap=interval(gap,35),
             windows=checks,price=angular(points),tail=terminal(thermal()))
    for filename,data in (("words.txt",text),("check.json",(json.dumps(doc,indent=2)+"\n").encode())):
        dest=HERE/filename
        if "--record" in sys.argv:
            with dest.open("xb") as f:
                f.write(data)
        assert dest.read_bytes()==data
        print(sha256(data).hexdigest(),filename)


if __name__=="__main__":
    main()
