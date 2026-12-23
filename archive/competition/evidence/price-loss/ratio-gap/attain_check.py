"""One milli-unit changes to the given attainment graph. Uses its published three-plane lemma."""
from collections import Counter
from fractions import Fraction as F
from hashlib import sha256
from math import comb
from pathlib import Path
from itertools import pairwise
import gzip
import json
import sys

HERE=Path(__file__).resolve().parent
RIGID=HERE.parent/"chords"/"rigidity"
TRACES=HERE.parent/"inverse-check"/"universal"/"four.txt"
sys.path[:0]=[str(HERE.parents[1]/"given-routes"),str(HERE.parent/"inverse-check")]
from native_input import native_bytes
from given_routes import Graph
from enclosure import score,interval,difference,exp_bounds


def save(name,raw):
    path=HERE/name
    if "--record" in sys.argv and not path.exists():
        with path.open("xb") as f:
            f.write(gzip.compress(raw,mtime=0) if name.endswith(".gz") else raw)
    found=path.read_bytes()
    assert raw==(gzip.decompress(found)if name.endswith(".gz")else found)
    print(name,sha256(raw).hexdigest())


def point(x,n=36):
    return interval((x,x),n)


def edits(raw,changes):
    rows=raw.splitlines()
    for i in sorted({i for i,j in changes}):
        line=rows[500+i].split()
        for j in range(1,501):
            if (i,j)not in changes:
                continue
            value=F(line[j-1].decode())*1000+changes[i,j]
            assert i!=j and value.denominator==1 and 0<=value<=100000
            line[j-1]=f"{value.numerator//1000}.{value.numerator%1000:03d}".encode()
        rows[500+i]=b" ".join(line)
    return b"\n".join(rows)+b"\n"


def polynomial(binary,triple,left):
    z=[comb(binary,i)for i in range(binary+1)]
    for _ in range(triple):
        w=[0]*(len(z)+2)
        for i,v in enumerate(z):
            w[i]+=v
            w[i+1]+=v
            w[i+2]+=v
        z=w
    assert sum(z)==2**binary*3**triple
    return {i+left:v for i,v in enumerate(z)}


def count(D,A,groups):
    # Indicators 1,2,4 are membership in L,H,M. U is immaterial here.
    assert groups[7]==groups[3]==[0,0,0]
    assert groups[1]==[467,17,3] and groups[2]==[0,0,377] and groups[4]==[3,362,0]
    assert groups[5]==[12,0,0] and groups[6]==[0,0,122]
    X=polynomial(592,17,-606)
    Y=polynomial(389,0,0)
    Z=polynomial(3,362,-362)
    total=2**984*3**379
    assert total==sum(X.values())*sum(Y.values())*sum(Z.values())
    tails={}
    z=0
    for i,v in sorted(Z.items(),reverse=True):
        tails[i]=z
        z+=v
    eligible=0
    for x,m in X.items():
        for y,n in Y.items():
            t=(-(D-A)*x-A*y)//D
            seen=tails.get(t,z if t< -362 else 0)
            eligible+=m*n*seen
    low=polynomial(470,17,-20)
    maximum=sum(comb(12,k)*low[-k]*Z[-k]for k in range(13))
    minimum=2**377
    assert max(maximum,minimum)<total-eligible and 0<eligible*10**6<total
    return dict(active=total,exposed=eligible,peak=maximum,floor=minimum,
                exposed_probability=point(F(eligible,total),47),peak_probability=point(F(maximum,total),305))


def main():
    raw=gzip.decompress((RIGID/"attain.in.gz").read_bytes())
    assert sha256(raw).hexdigest()=="a0b71b869b77e5ad712f6698cb825a0ba71688458189ffcabde095c43f7465e2"
    g=Graph.parse(raw)
    labels=list("LHMU")
    routes={k:list(map(int,v.split()))for k,v in zip(labels,TRACES.read_bytes().splitlines(),strict=True)}
    assert native_bytes(raw,routes["L"])==(raw,(0,0))
    orig={k:g.judge(x)for k,x in routes.items()}
    assert all(x.legal for x in orig.values())
    L,H,M,U=[orig[k]for k in labels]
    bounds=json.loads((RIGID/"planes.json").read_bytes())
    minimum={k:min(F(x[k][0],a)for x in bounds.values())for k,a in (("risk",499000),("mixed",10),("upper",10))}
    assert min(minimum.values())>=1000
    assert (L.R,H.R,U.R,M.R)==(0,499000,434000,171466)
    assert H.C==g.B and L.C==U.C and H.G==49900000
    N=g.Q+H.G
    D=H.C-L.C
    A=M.C-L.C
    W=H.G-L.G
    T=F(D,g.B)+F(H.R,500000)
    a=F(A,D)
    b=F(M.R,H.R)
    v=F(M.R-H.R*a,U.R)
    z=L.G+W*a+v*(U.G-L.G)-M.G
    assert 0<a<b<1 and 0<v<1-a and z>0
    def val(v,d=0):
        return score(g.Q+v.G+d,N,v.C,g.B,v.R)
    # Continuous over-estimate for every non-special word after a +499 change.
    peak=tuple(F(100*W,N*T)*e for e in exp_bounds(-F(L.C,g.B)-1+T*F(g.Q+L.G-501,W)))
    minimum_winner=val(M,-499)
    assert peak[1]<minimum_winner[0] and val(U,499)[1]<min(val(L,-499)[0],val(H,-499)[0])
    assert max(val(H)[1],val(L,499)[1])<minimum_winner[0]
    d0=difference(val(M),val(H))
    assert val(L)[1]<val(H)[0]
    # For any actual simultaneous choice, the sign of K controls the whole
    # family. Test the worst possible residue, including d_H=d_L.
    least,argmin=min((1-a*k%1,k)for k in range(-998,999))
    assert least>max((W+998)*(b-a),z+998*v) and z-998*v>0
    lo=F(M.G-U.G-998,H.G-U.G+998)
    hi=F(M.G-U.G+998,H.G-U.G-998)
    assert 0<lo<hi<a
    def threshold(q):
        return F(g.B,500000*D)*(U.R+q*(H.R-U.R)-M.R)/(a-q)
    cut=threshold(F(M.G-U.G,H.G-U.G))
    assert F("3.1032")<threshold(lo)<cut<threshold(hi)<F("3.1044")
    # Upper bound on a positive loss, with equality conditions on d_L,d_H,d_M.
    rate={k:score(1,N,row.C,g.B,row.R)for k,row in orig.items()}
    assert rate["L"][0]>rate["M"][1] and a*rate["M"][0]>rate["H"][1]
    assert difference(val(H),val(L))[1]<rate["L"][0]-(1-a)*rate["M"][1]
    owners=Counter()
    for j,k in enumerate(labels):
        for edge in pairwise(routes[k]):
            owners[edge]+=1<<j
    groups=[[0]*3 for _ in range(8)]
    all_steps=Counter()
    other=Counter()
    floor={k:{}for k in "LH"}
    switches=[]
    for i in range(1,501):
        for j in range(1,501):
            if i==j:
                continue
            mask=owners[i,j]
            old=g.G[i][j]
            low=-(old>0)
            high=int(old<100000)
            position=int(old>0)+int(old==100000)
            groups[mask&7][position]+=1
            if not (mask&7):
                other["two" if low*high==0 else "three"]+=1
            l,h,m,u=(int(mask>>t&1)for t in range(4))
            for sign,s in (("up",high),("down",low)):
                if not s:
                    continue
                active=s*(D*(m-l)-A*(h-l))>0
                # Independent direct check of the four-point interpolation.
                after=z+s*((1-a-v)*l+a*h+v*u-m)
                assert active==(after<0) and after
                all_steps[sign]+=1
                if active:
                    all_steps[sign+"_visible"]+=1
                    all_steps[sign+"_unchanged"]+=not m
                    switches.append([i,j,old,s,mask])
            # Minimize P-score(L) or P-score(H) without any visibility constraint.
            for target,appear in (("L",l),("H",h)):
                if not m and not appear:
                    continue
                # Rate order rate[L] > rate[M] > rate[H].
                s=high if appear and (target=="L"or not m) else low
                if s:
                    floor[target][i,j]=s
    assert sum(sum(y)for y in groups)==500*499
    probabilities=count(D,A,groups)
    assert all_steps["down_unchanged"]==397 and not all_steps["up_unchanged"]
    assert [17,18,45000,-1,1] in switches
    save("unit-switches.json",(json.dumps(switches,separators=(",",":"))+"\n").encode())
    def rerate(changes,filename):
        patched=edits(raw,changes)
        if filename:
            save(filename,patched)
        assert native_bytes(patched,routes["M"])==(patched,(0,0))
        q=Graph.parse(patched)
        out={}
        for name,word in routes.items():
            before=orig[name]
            after=q.judge(word)
            assert after.legal and before.C==after.C and before.R==after.R
            out[name]=after.G-before.G
            assert out[name]==sum(changes.get(t,0)for t in pairwise(word))
        return out
    F1=rerate(floor["L"],"floor.in.gz")
    F2=rerate(floor["H"],None)
    assert (F1["M"],F1["L"],F1["H"])==(-472,496,-122)
    assert (F2["M"],F2["H"])==(-484,-122)
    assert D*(F1["M"]-F1["L"])<A*(F1["H"]-F1["L"])
    x=difference(val(M,F1["M"]),val(L,F1["L"]))
    y=difference(val(M,F2["M"]),val(H,F2["H"]))
    assert F("8.212")<x[0]<x[1]<y[0] and val(H,F1["H"])[1]<val(L,F1["L"])[0]
    # A one-milli change can take the loss all the way from zero to D.
    proof=rerate({(17,18):-1},"expose.in.gz")
    assert proof==dict(L=-1,H=0,M=0,U=0)
    beta=F(U.G-L.G+1,U.R)
    alpha=(W+1-beta*H.R)/D
    assert min(alpha,beta)>0
    line={k:orig[k].G+proof[k]-alpha*orig[k].C-beta*orig[k].R for k in labels}
    assert line["M"]>line["L"]==line["H"]==line["U"]
    evidence=dict(plane_minima={k:str(v)for k,v in minimum.items()},A=A,D=D,a=str(a),b=str(b),v=str(v),slack=str(z),
                  minimal_positive=[str(least),argmin],outside_upper=interval(peak,36),worst_top=interval(minimum_winner,36),
                  cutoff=[str(threshold(lo)),str(threshold(hi))],old_gap=interval(d0,36),
                  one_cell=dict(cell=[17,18,45000,44999],price=[str(alpha),str(beta)],strict_lead=str(line["M"]-line["L"]),
                                ratio=str(F(alpha*g.B,beta*500000)),last_supported=str(cut)),
                  counts=dict(all_steps),patterns=groups,ignore=dict(other),combinations=probabilities,
                  lower=dict(versus_L=interval(x,36),versus_H=interval(y,36),at_L=F1,at_H=F2,number_of_edits=len(floor["L"])))
    save("attain-check.json",(json.dumps(evidence,indent=2,sort_keys=True)+"\n").encode())
    print(interval(d0,30),interval(x,30),dict(all_steps))


if __name__=="__main__":
    if not __debug__:
        raise RuntimeError("Keep arithmetic checks enabled")
    main()
