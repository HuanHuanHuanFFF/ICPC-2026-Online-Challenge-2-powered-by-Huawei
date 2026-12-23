"""Independent counts using a bounded price rectangle and the opposite extremum."""
from collections import Counter
from itertools import combinations
from fractions import Fraction as F
from math import comb

from verify import Check,load

D=10**80


def certificate(c,ids,tests):
    for k,x in enumerate(tests):
        i=x["winner"]
        assert i in ids
        if k:
            assert c.compare(c.Q,c.G,i,tests[k-1]["winner"])>=0
        low=[r["winner"] for r in tests[:x["below"]]]
        assert x["below"]<=k and (not low or c.compare(c.Q,c.G,i,low[-1])==1)
        assert all(c.compare(c.Q,c.G,i,y["winner"])==0 for y in tests[x["below"]:k])
        for mode in ("fixed","full"):
            z=x[mode]
            if "visible" in z:
                c.proof(c.G,low+[i],i,z["visible"],mode)
                continue
            core=z["core"]
            assert set(core)<=set(low) and len(core)<=(2 if mode=="fixed" else 3)
            t=z["tau"]
            assert t==low[z["cut"]-1] and all(c.compare(c.Q,c.G,t,j)>=0 for j in core)
            c.proof(c.G,core+[i],i,z["exclusion"],mode)
            c.proof(c.G,core+[i],z["active"],z["price"],mode)
            assert c.compare(c.Q,c.G,t,z["active"])==0
            before=[j for j in low if c.compare(c.Q,c.G,t,j)>0]
            c.proof(c.G,before+[i],i,z["cannot_do_better"],mode)
            c.loss(c.difference(c.Q,c.G,i,t),z["gap"])
    assert sorted(x["winner"]for x in tests)==sorted(ids)


def count_polynomial(m,records,observed):
    total=[comb(m,i) for i in range(m+1)]
    for (required,optional),multiplicity in records.items():
        assert 0<=required<=2 and 0<=optional<=m-required
        for h in range(optional+1):
            total[h+required]-=multiplicity*comb(optional,h)
    assert min(total)>=0 and total==observed
    return total


def fixed(c,w,ids,goal):
    # Independent count from the smallest finite upper bound. Equal endpoints count.
    lo,hi=[],[]
    for j in ids:
        a=c.D[j]-c.D[w]
        b=c.G[j]-c.G[w]
        if a<0:
            assert b<0
            hi.append(F(b,a))
        elif a>0:
            lo.append(F(b,a))
        else:
            assert b<0
            lo.append(F(0))
    coefficients=Counter({(0,len(lo)):1})
    for k,t in enumerate(sorted(hi,reverse=True)):
        coefficients[1,k+sum(s<=t for s in lo)]+=1
    return count_polynomial(len(ids),coefficients,goal)


def full(c,w,ids,goal):
    # Real constraints in units U=u*D, V=v*D; four permanent walls.
    physical=[(c.C[i]-c.C[w],c.R[i]-c.R[w],(c.G[i]-c.G[w])*D) for i in ids]
    walls=[(1,0,1),(0,1,2),(-1,0,-D*D),(0,-1,-3*D*D)]
    lines=physical+walls
    assert all(4*r!=3*a for a,r,g in lines)
    m=len(ids)
    basis=Counter()
    for (i,(a,r,g)),(j,(b,s,h)) in combinations(enumerate(lines),2):
        det=a*s-b*r
        if (3*b-4*s)*det<=0 or (4*r-3*a)*det<=0:
            continue
        u=g*s-h*r
        v=a*h-b*g
        if det<0:
            u,v,det=-u,-v,-det
        if not (det<=u<=det*D*D and 2*det<=v<=3*det*D*D):
            continue
        required=int(i<m)+int(j<m)
        # The selected records have no relevant third line through the
        # vertex. Check this property rather than assume general position.
        count=0
        for k,(cc,rr,z) in enumerate(lines):
            if i==k or j==k:
                continue
            slack=cc*u+rr*v-z*det
            assert slack!=0, ("multiple intersection",w,i,j,k)
            count+=k<m and slack>0
        basis[required,count]+=1
    return count_polynomial(m,basis,goal)


def triple_case(c,w,ids):
    # Check segment dominance by plain integer endpoint comparisons.
    found=[]
    for i,j in combinations(ids,2):
        lo,ld=0,1
        hi,hd=1,1
        feasible=True
        for data,d in ((c.C,-1),(c.R,-1),(c.G,1)):
            a=d*(data[i]-data[j])
            b=d*(data[w]-data[j])
            if a>0 and b*ld>lo*a:
                lo,ld=b,a
            if a<0 and b*hd>hi*a:
                hi,hd=-b,-a
            if a==0 and b>0:
                feasible=False
                break
            if lo*hd>hi*ld:
                feasible=False
                break
        if feasible:
            mid=(F(lo,ld)+F(hi,hd))/2
            if any(data[i]*mid+data[j]*(1-mid)!=data[w] for data in (c.C,c.R,c.G)):
                found.append((w,i,j))
    return found


def all_checks():
    from verify import CASES
    tables=load("subsets.json.gz")
    counts=load("counts.json.gz")
    menus=load("bills.json.gz")["graphs"]
    n=Counter()
    triples=[]
    for name,all_tags in tables.items():
        c=Check(menus[name])
        assert 0<c.Q and 0<c.B<=10**15 and max(c.G+c.R)<=10**15
        assert max(Counter((g,d)for g,d in zip(c.G,c.D)).values())==1 or len(c.all)==2
        for tag,x in all_tags.items():
            goal=CASES[tag]
            ids=[i for i in c.all if goal is None or not goal.isdisjoint(c.items[i]["roles"])]
            certificate(c,ids,all_tags[x["same_as"]]if isinstance(x,dict)else x)
            n["checked_rows"]+=len(ids)
        tests=all_tags["all"]
        hist=counts[name]["hist"]
        for mode in ("fixed","full"):
            total=[0]*(len(tests)+1)
            for x in tests:
                if "visible" in x[mode]:
                    continue
                w=x["winner"]
                low=[z["winner"]for z in tests[:x["below"]]]
                goal=counts[name]["by_winner"][str(w)][mode]
                row=(fixed if mode=="fixed" else full)(c,w,low,goal)
                for i,value in enumerate(row,1):
                    total[i]+=value
                if mode=="full":
                    z=triple_case(c,w,low)
                    assert len(z)==row[2]
                    triples.extend((name,*item)for item in z)
                n[mode]+=1
            assert total==hist[mode]
    return n,triples


if __name__=="__main__":
    if not __debug__:
        raise RuntimeError("Keep assertions enabled")
    print(all_checks())
