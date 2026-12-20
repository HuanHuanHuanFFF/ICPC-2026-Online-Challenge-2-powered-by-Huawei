"""Proof for the two pinned five-segment graphs. No input arguments."""
from fractions import Fraction as F
from hashlib import sha256
from math import comb
from pathlib import Path
import gzip
import sys
import json
from curve import price_factor,D,show

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[1]/"given-routes"))
from given_routes import Graph
from native_input import native_bytes

K=(97,97,97,99,99)
L=(3,3,3,5,6)
U=3990000
P=499000
N=500000
CAP=(994015416044198,999445925090095)


def route(u):
    assert len(u)==50 and sorted(u,reverse=True)==list(u)
    pos={200+i-a:250+i for i,a in enumerate(u,1)}
    assert len(pos)==50
    y=iter(range(301,501))
    return tuple(t for i in range(1,251) for t in (pos[i] if i in pos else next(y),i))


def read():
    graphs=[]
    shas={}
    for index,name in enumerate(("peak","both")):
        raw=gzip.decompress((HERE/f"five-{name}.in.gz").read_bytes())
        assert native_bytes(raw,route((200,)*50))==(raw,(0,0))
        g=Graph.parse(raw)
        assert (g.n,g.L,g.B)==(500,1,CAP[index])
        assert set(g.quality[1:])=={58081+index}
        if index:
            assert raw.splitlines()[501:]==prev.splitlines()[501:]
            assert (g.p,g.q,g.O)==(graphs[0].p,graphs[0].q,graphs[0].O)
        prev=raw
        graphs.append(g)
        shas[name]=sha256(raw).hexdigest()
    assert g.windows[1:]==tuple((2*i,2*i) for i in range(1,251))+((1,500),)*250
    assert set(g.edges)=={(i,i+1) for i in range(251,500) if i!=300}
    assert set(g.q[1:])=={1}
    assert set(g.O[1:251])=={0} and set(g.p[1:251])=={1}
    assert set(g.O[301:])=={1} and set(g.p[301:])=={9999}
    a=[0]+[x//399 for x in g.O[251:301]]
    d=[0]+[x+1 for x in g.p[251:301]]
    assert tuple(399*x for x in a[1:])==g.O[251:301]
    assert (sum(a),sum(d))==(2495,2010)
    for j,(k,l) in enumerate(zip(K,L)):
        s=10*j
        assert a[s+1]==5 and sum(a[s+2:s+9])==5*k
        assert d[s+1]==l+1 and sum(d[s+2:s+9])==k*l
        if j<4:
            assert a[s+9:s+11]==[5,0] and d[s+9:s+11]==[l-1,2]
        else:
            assert a[49:]==[3,2] and d[49:]==[l-4,3]
    heads=[sum(d)*sum(a[:i+1])-sum(a)*sum(d[:i+1]) for i in range(1,50)]
    assert min(heads)>0
    c=g.judge(route((0,)*50)).C
    assert c+P*U<min(CAP)
    return graphs[0],a,d,c,{"raw_sha":shas,"low":c,"high":c+U*P-200*sum(d),
                        "H_times_2495":heads}


def verify_contacts(g,a):
    b=[0,5]+[10]*40+[12]*6+[13,3,2]
    Fk=[sum(a[:i+1])-sum(b[:i+1]) for i in range(51)]
    assert min(Fk)==0 and max(Fk)==2000
    prefix=[[0]*201 for _ in range(51)]
    prefix[0][0]=1
    counts=[0,0]
    for i in range(51):
        for j in range(201):
            pos=i+j
            def check(task,v,good):
                assert 0<=v<=1000*(1+(pos>1))
                skill=g.G[task][pos]+(g.G[pos-1][task] if pos>1 else 0)
                risk=g.R[task][pos]+(g.R[pos-1][task] if pos>1 else 0)
                assert (skill,risk)==((100*v,v) if good else (0,1000*(1+(pos>1))))
                counts[good]+=1
            if i:
                y=200-j
                permit=(i not in (10,20,30,40) or y in (0,200))
                v=b[i]*y
                if y>=50 and i>=42:
                    v+=200*(10-b[i])
                check(250+i,v,permit)
                prefix[i][j]+=prefix[i-1][j]*permit
            if j:
                permit=(i%10 in (0,1,8,9) and (i!=49 or j==1))
                check(300+j,Fk[i],permit)
                prefix[i][j]+=prefix[i][j-1]*permit
    assert prefix[50][200]==5*comb(203,3)+1
    return {"contacts_bad_good":counts,"unbroken_paths":prefix[50][200],
            "all_paths":comb(250,50),"receiver":Fk}


def rows(g,a,d,c0):
    """For each particular gain, verify the first two fees by the three-row formula."""
    table={}
    evidence=[]
    digest=sha256()
    peak_slack=0
    equal=0
    def record(r,offers):
        nonlocal peak_slack,equal
        offers.sort(reverse=True)
        assert r not in table
        if len(offers)>1:
            assert offers[0][0]>offers[1][0]
            equal+=offers[0][0]-offers[1][0]==1
        q=offers[0][1]
        assert sum(t*h for t,h in zip(q,a[1:]))==r
        assert sum(t*h for t,h in zip(q,d[1:]))==offers[0][0]
        slack=sum(d)*r-2495*offers[0][0]
        assert slack>=0 and (slack==0)==(r in (0,P))
        peak_slack=max(peak_slack,slack)
        fees=tuple(c0+U*r-v[0] for v in offers[:2])
        table[r]=fees
        digest.update((" ".join(map(str,(r,*q)))+"\n").encode())
        if r%25000==0 or r in (5,208590,208595,P-5,P-2,P):
            z=g.judge(route(q))
            assert z.legal and (z.C,z.G,z.R)==(fees[0],100*r,r)
            evidence.append([r,z.C,z.G,z.R,str(z.score)])
    accumulated=0
    for p,(k,l) in enumerate(zip(K,L)):
        left=(200,)*(10*p)
        length=(k+2)*200
        prec=sum(d[:10*p+1])*200
        assert 5*accumulated==sum(a[:10*p+1])*200
        for w in range(length+1):
            r=5*(accumulated+w)
            if w==length and p<4:
                continue
            offers=[]
            if w==0 and p>0:
                # Either end of the preceding zero-output gate.
                offers.append((prec-400,(200,)*(10*p-1)+(0,)*(51-10*p)))
            vs=range(max(0,-((200-w)//(k+1))),min(200,w//(k+1))+1)
            assert 1<=len(vs)<=3
            for y in vs:
                t=w-k*y
                minz=50 if p==4 and y>=50 else 0
                z=max(minz,t-200)
                if z>min(y,t-y):
                    continue
                for v in (z,z+1):
                    x=t-v
                    if x<y or v>y:
                        break
                    u=left+(x,)+(y,)*7+(v,)+(0,)*(41-10*p) if p<4 else left+(x,)+(y,)*7+(v,v)
                    offers.append((prec+l*w+x-v,u))
            assert offers
            record(r,offers)
        accumulated+=length
    record(P-2,[(200*sum(d)-d[50],(200,)*49+(199,))])
    assert len(table)==99802
    return table,{"vector_sha":digest.hexdigest(),"first_pair_one_fee":equal,
                  "max_slack_times_2495":peak_slack,"direct":evidence}


def compare(B,c0,table,slack):
    pitch=F(U)-F(2010,2495)
    X=1/(F(1,N)+pitch/B)
    t=P/X
    # The smooth envelope loses at least 1.99e-10 in log outside +/-10
    # of its constrained maximum. In the interior there is a row within 2.5.
    loss=F(25,8)/(X-3)**2+F(slack,2495*B)
    exclusion=F(100,2*500010**2)-loss
    assert X<500000 and exclusion>F(1,10**10)
    assert min(F(1000,N),3000*pitch/B)>F(1,10**5)
    exp={r:tuple(price_factor(v*N+r*B,B*N) for v in fees) for r,fees in table.items()}
    margins=[]
    maxloss=None
    selected=set()
    near=trunc=below=0
    data=sha256()
    for j in range(100001):
        at=5*j
        floor=min(max(X.numerator//X.denominator-at,0),P)
        nearrows={r for r in range((floor//5-2)*5,(floor//5+4)*5,5) if 0<=r<=P}
        nearrows.update([0,P,P-2])
        pool=sorted(((at+r)*100*a,(at+r)*100*b,r,k) for r in nearrows for k,(a,b) in enumerate(exp[r]))
        best,nextrow=pool[-1],pool[-2]
        assert best[0]>nextrow[1] and best[3]==0
        den=(at+P)*D
        assert best[0]>36*den
        first=best[2]
        expected=(P if j==0 else P-2 if j==1 else max(0,P-5*(j-1))) if B==CAP[1] else (P-2 if not j else max(0,P-5*j))
        assert first==expected,(j,first,expected)
        data.update(f"{j} {first}\n".encode())
        selected.add(first)
        lo,hi=best[0]-nextrow[1],best[1]-nextrow[0]
        item=(lo,hi,den,j,first,nextrow[2],nextrow[3])
        if not margins or hi*margins[0][2]<den*margins[0][0]:
            margins=[item]
        elif lo*margins[0][2]<=den*margins[0][1]:
            margins.append(item)
        def diff(offset):
            def units(s):
                x=(s[0]*2*10**10+offset*den)//(2*den)
                assert x==(s[1]*2*10**10+offset*den)//(2*den)
                return x
            return units(best)-units(nextrow)
        if first not in (0,P):
            near+=diff(1)>0
            trunc+=diff(0)>0
            below+=lo*10**10<den
            endpoint=max(z for z in pool if z[2] in (0,P))
            a,b=best[0]-endpoint[1],best[1]-endpoint[0]
            if maxloss is None or a*maxloss[2]>den*maxloss[1]:
                maxloss=(a,b,den,j,first,endpoint[2],best,endpoint)
            else:
                assert b*maxloss[2]<den*maxloss[0]
    assert len(selected-{0,P})==99800 and len(margins)==1
    def report(h):
        a,b,den,j,r,z=h[:6]
        rec={"j":j,"r":r,"other":z,"gap":show(F(a,den),F(b,den),24)}
        if len(h)>7:
            for name,v in zip(("winner","edge"),h[6:]):
                rec[name]=show(F(v[0],den),F(v[1],den),24)
        return rec
    return {"B":B,"t":show(t,t),"X":show(X,X),"log_near":show(loss,loss),
            "log_exclusion":show(exclusion,exclusion),"winners":len(selected),
            "winner_sha":data.hexdigest(),"M":len(selected-{0,P}),
            "M_strict_nearest":near,"M_strict_truncated":trunc,"inner_below_1e-10":below,
            "closest":report(margins[0]),"loss":report(maxloss)}


def complete():
    g,a,d,c0,out=read()
    out.update(verify_contacts(g,a))
    table,rec=rows(g,a,d,c0)
    out.update(rec)
    for code,limit in zip(("peak","both"),CAP):
        out[code]=compare(limit,c0,table,rec["max_slack_times_2495"])
    return out


if __name__=="__main__":
    print(json.dumps(complete(),indent=2))
