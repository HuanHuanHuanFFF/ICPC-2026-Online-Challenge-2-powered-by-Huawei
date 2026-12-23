"""All physical states, all permitted representations per tick, all j in both files."""
from five_check import route,Graph,native_bytes,price_factor,show
from fractions import Fraction as F
from math import comb
from hashlib import sha256
from pathlib import Path
from curve import D
import json
import gzip

HERE=Path(__file__).resolve().parent
P,N,U=499000,500000,2520000
LIMIT=(627799720318110,631111778173035)
K=(98,98,98,98,97)
SHIFT=(1,0,0,0,-1)
MARK=(1,98,103,200)


def load():
    raw_sha={}
    for i,label in enumerate(("peak","both")):
        raw=gzip.decompress((HERE/f"ten-{label}.in.gz").read_bytes())
        assert native_bytes(raw,route((200,)*50))==(raw,(0,0))
        raw_sha[label]=sha256(raw).hexdigest()
        g=Graph.parse(raw)
        assert (g.n,g.L,g.B)==(500,1,LIMIT[i]) and set(g.quality[1:])=={58081+i}
        if i==0:
            first=g
            tail=raw.splitlines()[501:]
        else:
            assert tail==raw.splitlines()[501:]
            assert (first.p,first.q,first.O)==(g.p,g.q,g.O)
    assert set(g.q[1:])=={1}
    assert g.windows[1:]==tuple((2*i,2*i) for i in range(1,251))+((1,500),)*250
    assert set(g.edges)=={(i,i+1) for i in range(251,500) if i!=300}
    assert set(g.p[1:251])=={1} and set(g.O[1:251])=={0}
    for h in range(1,201):
        hit=(201-h in MARK)
        assert (g.O[300+h],g.p[300+h])==(300*hit,4199+hit)
    a=[0]
    for i,k in enumerate(K):
        a.extend([5]+[70]*6+[5*k-420]+([5,0] if i<4 else [4,1]))
    e=[0]+[g.O[250+i]-600*a[i] for i in range(1,51)]
    d=[0]+[g.O[250+i]-300*(1+g.p[250+i]) for i in range(1,51)]
    assert sum(a)==2495 and sum(e)==1 and sum(d)==-17999
    assert all(sum(e[:i])>=0 for i in range(1,52))
    groups=[]
    for t,(k,v) in enumerate(zip(K,SHIFT)):
        h=10*t
        assert e[h+1]==v and sum(e[h+2:h+9])==k*v and e[h+9]==v and e[h+10]==0
        if t<4:
            assert d[h+10]==-1800
        else:
            assert d[h+10]==0
        groups.append([d[h+1],sum(d[h+2:h+9]),d[h+9]+(d[h+10] if t==4 else 0)])
    assert all(v[0]<0<v[2] for v in groups)
    base=first.judge(route((0,)*50)).C
    end=4200*200*sum(e)+4*sum(d)
    assert end==768004
    lo=end-4*sum(min(0,v) for v in d)
    hi=4200*200*sum(max(0,x) for x in e)+4*sum(max(0,v) for v in d)
    assert lo<U and base+U*P+hi<min(LIMIT)
    return first,a,e,d,{"raw_sha":raw_sha,"low":base,"high":base+U*P+end,
                         "D":d[1:],"groups":groups,"lower_slack":-lo,"upper_slack":hi}


def check_edges(g,a):
    b=[0,5]+[10]*40+[12]*6+[13,4,1]
    weights=[sum(a[:i+1])-sum(b[:i+1]) for i in range(51)]
    counts=[[0]*201 for _ in range(51)]
    counts[0][0]=1
    bad=[]
    for k in range(51):
        for j in range(201):
            pos=k+j
            def verify(job,t,ok):
                arc=[(job,pos)]+([(pos-1,job)] if pos>1 else [])
                assert 0<=t<=1000*len(arc)
                x=sum(g.G[u][v] for u,v in arc)
                y=sum(g.R[u][v] for u,v in arc)
                assert (x,y)==((100*t,t) if ok else (0,1000*len(arc)))
                if not ok:
                    bad.append(t)
            if k:
                y=200-j
                t=b[k]*y
                if k>=42 and y>=97:
                    t+=(10-b[k])*200
                ok=k not in {10,20,30,40} or y in {0,200}
                verify(250+k,t,ok)
                counts[k][j]+=ok*counts[k-1][j]
            if j:
                ok=k%10 not in range(2,8) and not (k==49 and j>1)
                verify(300+j,weights[k],ok)
                counts[k][j]+=ok*counts[k][j-1]
    assert counts[-1][-1]==5*comb(203,3)+1 and min(bad)>0
    return {"receiver":weights,"bad_min_missed":min(bad),"permitted_paths":counts[-1][-1]}


def verify_fees(g,e,d,out):
    base=out["low"]
    end=out["high"]-base-U*P
    f=[sum(y>=h for h in MARK) for y in range(201)]
    fees={}
    top=0
    digest=sha256()
    probe=[]
    first_two=[]
    def add(r,rows):
        nonlocal top
        assert r not in fees
        rows.sort()
        fees[r]=tuple(base+U*r+x for x,q in rows[:2])
        t,q=rows[0]
        slack=t*P-end*r
        assert slack>0 or (slack==0 and r in (0,P))
        top=max(top,slack)
        if len(rows)>1:
            assert rows[1][0]>t
            first_two.append((rows[1][0]-t,r))
        digest.update((" ".join(map(str,(r,*q)))+"\n").encode())
        if r%100000==0 or r in (5,1000,1005,51475,208595,498995,498999,P):
            for cost,u in rows[:2]:
                z=g.judge(route(u))
                assert z.legal and (z.G,z.R,z.C)==(100*r,r,base+U*r+cost)
                probe.append([r,z.C,str(z.score)])
    offset=0
    for i,(k,shift) in enumerate(zip(K,SHIFT)):
        left=(200,)*(10*i)
        prior=200*4200*sum(e[:10*i+1])+4*sum(d[:10*i+1])
        xfee,yfee,zfee=out["groups"][i]
        for w in range(200*(k+2)+(i==4)):
            rows=[]
            if not w and i:
                rows.append((prior+7200,(200,)*(10*i-1)+(0,)*(51-10*i)))
            for y in range(max(0,-((200-w)//(k+1))),min(200,w//(k+1))+1):
                t=w-k*y
                z=max(t-200,97 if i==4 and y>=97 else 0)
                for v in (z,z+1):
                    x=t-v
                    if not x>=y>=v: break
                    val=prior+4200*shift*w+xfee*f[x]+yfee*f[y]+zfee*f[v]
                    u=left+(x,)+(y,)*7+(v,)+(0,)*(41-10*i) if i<4 else left+(x,)+(y,)*7+(v,v)
                    rows.append((val,u))
            add(5*(w+offset),rows)
        offset+=200*(k+2)
    add(P-1,[(end,(200,)*49+(199,))])
    assert len(fees)==99802
    return fees,{"winner_vector_sha":digest.hexdigest(),"max_slack_scaled_by_P":top,
                 "min_fee_gap_at":min(first_two),"direct":probe}


def score(given,B,out):
    pitch=F(out["high"]-out["low"],P)
    X=1/(F(1,N)+pitch/B)
    loss=F(25,8)/(X-3)**2+F(out["upper_slack"],B)
    assert loss<F(1,10**6)
    assert F(1000,N)>F(1,10**5) and (3000*pitch+out["lower_slack"])/B>F(1,10**5)
    allr=sorted(given)
    tab={r:[price_factor(v*N+r*B,B*N) for v in given[r]] for r in allr}
    digest=sha256()
    ans=set()
    tight=maximum=edge=None
    def save(best,fav,opp,j,den,minimize):
        raw=(fav[0]-opp[1],fav[1]-opp[0],j,fav[2],opp[2],opp[3],den,fav,opp)
        if best is None:
            return raw
        if raw[1]*best[6]<best[0]*den:
            return raw if minimize else best
        assert raw[0]*best[6]>best[1]*den,(raw[:6],best[:6])
        return best if minimize else raw
    for j in range(100001):
        idx=max(0,99800+(B==LIMIT[1])-j)
        r=allr[idx]
        ans.add(r)
        digest.update(f"{j} {r}\n".encode())
        den=(5*j+P)*D
        def val(z,s=0):
            a,b=tab[z][s]
            factor=100*(5*j+z)
            return factor*a,factor*b,z,s
        higher=[val(allr[y]) for y in (idx-1,idx+1) if 0<=y<len(allr)]
        winner=val(r)
        runner=max(higher)
        assert winner[0]>36*den
        edge=save(edge,winner,runner,j,den,True)
        if len(tab[r])>1:
            runner=max(runner,val(r,1))
        assert (winner[0]-runner[1])*10**10>den,(j,r,runner[2:])
        tight=save(tight,winner,runner,j,den,True)
        if 0<r<P:
            maximum=save(maximum,winner,max(val(0),val(P)),j,den,False)
    def report(v):
        a,b,j,r,s,z,den,f,h=v
        def raw(w):
            return show(F(w[0],den),F(w[1],den),23)
        return {"j":j,"r":r,"competitor":[s,z],"gap":show(F(a,den),F(b,den),23),
                "raw":raw(f),"other":raw(h)}
    assert len(ans-{0,P})==99800
    return {"B":B,"t":show(P/X,P/X),"X":show(X,X),"M":99800,"total":len(ans),
            "winner_sha":digest.hexdigest(),"adjacent":report(edge),"closest":report(tight),
            "loss":report(maximum)}


def main():
    g,a,e,d,out=load()
    out.update(check_edges(g,a))
    table,z=verify_fees(g,e,d,out)
    out.update(z)
    for code,B in zip(("peak","both"),LIMIT):
        out[code]=score(table,B,out)
    return out


if __name__=="__main__":
    print(json.dumps(main(),indent=2))
