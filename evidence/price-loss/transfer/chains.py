"""Read the two chains from the saved graph and verify its claimed arithmetic."""
from fractions import Fraction as F
import gzip
from hashlib import sha256
import json
from pathlib import Path
import sys
from curve import D,price_factor,show


HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[1]/"given-routes"))
from given_routes import Graph
from native_input import native_bytes


def read(name):
    raw=gzip.decompress((HERE/(name+".in.gz")).read_bytes())
    g=Graph.parse(raw)
    witness=tuple(i for j in range(250) for i in (j+1,301+j if j<200 else j+51))
    assert native_bytes(raw,witness)==(raw,(0,0))
    assert (g.n,g.L)==(500,1)
    assert all(g.windows[i]==(i*2-1,i*2-1) for i in range(1,251))
    assert set(g.windows[251:])=={(1,500)}
    assert set(g.edges)=={(i,i+1) for i in range(251,500) if i!=300}
    assert len(set(g.quality[1:]))==1 and set(g.q[1:])=={1}
    assert g.p[1:]==(1,)*300+(9999,)*200
    assert set(g.O[1:251]+g.O[301:])=={0}
    return g,sha256(raw).hexdigest(),g.judge(witness).C


def verify_arcs(g,A,H):
    # A[k] is the nominal tick increment when X_k moves one receiver to its right.
    # E_i(y) has first difference 10+199 h_i at y=1, 10-h_i otherwise.
    assert len(A)==len(H)==51 and sum(A)==2495 and sum(H)==5
    ways=[[0]*201 for _ in range(51)]
    ways[0][0]=1
    good=set()
    for i in range(51):
        for j in range(201):
            pos=i+j
            def check(job,wanted):
                gval=g.G[pos][job]
                rval=g.R[pos][job]
                if pos<250:
                    gval+=g.G[job][pos+1]
                    rval+=g.R[job][pos+1]
                assert 0<=wanted<=1000*(1+(pos<250))
                if gval==100*rval:
                    assert rval==wanted
                    good.add((pos,job))
                    return True
                assert gval==0 and rval==1000*(1+(pos<250))
                return False
            if i:
                u=200-j
                if check(250+i,10*u+H[i]*j*(u>0)):
                    ways[i][j]+=ways[i-1][j]
            if j:
                delta=199 if j==200 else -1
                y=sum(A[k]-10-H[k]*delta for k in range(1,i+1))
                if check(300+j,y):
                    ways[i][j]+=ways[i][j-1]
    return good,ways[-1][-1]


def confirm(g,good,u):
    # Follow the actual interleaving. This uses only the 250 fixed even positions.
    jobs=[0]*251
    for i,x in enumerate(u,1):
        p=i+200-x
        assert 1<=p<=250 and not jobs[p]
        jobs[p]=250+i
    j=300
    for p in range(1,251):
        if not jobs[p]:
            j+=1
            jobs[p]=j
        assert (p,jobs[p]) in good
    assert j==500 and tuple(sorted(u,reverse=True))==u
    return tuple(z for p in range(1,251) for z in (p,jobs[p]))


def transfer(B,C0,alpha,tax,begin,end):
    N,P=500000,499000
    z=F(N*B,B+N*alpha)
    assert z<end<P and begin<z
    # The worst ideal peak is no farther than 'begin' from a supplied row.
    loss=begin**2/(2*(z-begin)**2)+F(tax,B)
    assert loss<F(1,10000)
    rows=[0,*range(begin,end+1,5),P]
    tab={r:price_factor((C0+alpha*r+tax*(0<r<P))*N+r*B,B*N) for r in rows}
    winners=set()
    phases=[]
    data=sha256()
    top=margin=None
    for j in range(100001):
        x=5*j
        i=min(max((z.numerator//z.denominator-x-begin)//5-1,0),(end-begin)//5-3)
        opts=(0,P,*(begin+5*a for a in range(i,i+4)))
        pool=[(100*(x+r)*tab[r][0],100*(x+r)*tab[r][1],r) for r in opts]
        edge=max(pool[:2])
        f,s,w=sorted(pool,reverse=True)[:3]
        assert f[0]>s[1] and s[0]>w[1]
        den=(x+P)*D
        assert f[0]>13*den
        r=f[2]
        data.update(f"{j} {r} {s[2]}\n".encode())
        if not phases or r not in (phases[-1][3],phases[-1][3]-5) or (phases[-1][1]>phases[-1][0] and (r-phases[-1][3])*(j-phases[-1][0])!=r-phases[-1][2]):
            phases.append([j,j,r,r])
        else:
            phases[-1][1],phases[-1][3]=j,r
        winners.add(r)
        def bounds(other):
            return f[0]-other[1],f[1]-other[0],den,j,r,other[2],f,other
        a=bounds(s)
        if margin is None or a[1]*margin[2]<a[2]*margin[0]:
            margin=a
        else:
            assert a[0]*margin[2]>a[2]*margin[1]
        if 0<r<P:
            b=bounds(edge)
            if top is None or b[0]*top[2]>b[2]*top[1]:
                top=b
            else:
                assert b[1]*top[2]<b[2]*top[0]
    def record(q):
        a,b,den,j,r,k,f,s=q
        def dec(row):
            return show(F(row[0],den),F(row[1],den),24)
        return {"j":j,"r":r,"other":k,"raw":dec(f),"compared":dec(s),"gap":dec((a,b))}
    assert margin[0]*10**10>margin[2] and margin[1]*1000<margin[2]
    return {"B":B,"t":show(P/z,P/z),"X":show(z,z),"loss_upper_to_ideal_log":show(loss,loss),
            "M":len(winners-{0,P}),"phases":phases,"max_loss":record(top),"closest":record(margin),
            "first_and_second_good_sha":data.hexdigest()}


def complete():
    g,sha,base=read("stripe")
    assert (base,g.B,g.quality[1])==(7809452,748514921689,15657)
    A=(0,45,0,5,5,10)+(10,)*38+(52,)+(333,)*6
    assert all(g.O[250+i]==150*A[i]+(i==4)-(i==5) for i in range(1,51))
    good,paths=verify_arcs(g,A,(0,)*45+(1,)*5+(0,))
    assert paths==60401
    assert base+499000*1500000<=g.B
    checks=[]
    witnesses={}
    for r in [0,*range(415,302406,5),499000]:
        if r==0 or r==499000:
            u=((200 if r else 0),)*50
        elif r<8380:
            a,b=divmod((r-415)//5,9)
            u=(a+9,9,b+1,1)+(0,)*46
        else:
            c,b=divmod((r-8380)//5,486)
            a,b=divmod(b,9)
            u=(132+a,132,124+b,122,121)+(c,)*45
        w=confirm(g,good,u)
        assert sum(x*y for x,y in zip(u,A[1:]))==r
        assert u[3]-u[4]==(0<r<499000)
        if r in (0,415,8375,8380,171465,171470,249750,302405,499000):
            x=g.judge(w)
            assert x.legal and (x.G,x.R,x.C)==(100*r,r,base+1500000*r+10000*(0<r<499000))
            checks.append([r,x.G,x.R,x.C,str(x.score)])
        witnesses[r]=True
    assert len(witnesses)==paths
    t=transfer(g.B,base,1500000,10000,415,302405)
    assert t["M"]>=49800
    return {"sha":sha,"C0":base,"paths":paths,"good_arcs":len(good),"direct_checks":checks,"transfer":t}


if __name__=="__main__":
    print(json.dumps(complete(),indent=2))
