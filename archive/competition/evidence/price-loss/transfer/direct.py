"""Cross-check only the two declared 6,868,506-word families from the raw arcs."""
from pathlib import Path
import json
import sys
import gzip
from hashlib import sha256

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[1]/"given-routes"))
from given_routes import Graph


def run(label):
    # Derive each permitted word's risk from the actual odd-position contacts.
    graph=Graph.parse(gzip.decompress((HERE/f"{label}-peak.in.gz").read_bytes()))
    ref=json.loads((HERE/f"{label}.json").read_bytes())
    def entry(task,pos):
        pair=[(task,pos)]
        if pos>1:
            pair.append((pos-1,task))
        G=sum(graph.G[i][j] for i,j in pair)
        R=sum(graph.R[i][j] for i,j in pair)
        return R,G==100*R
    gates={10,20,30,40}
    for i in range(1,51):
        for c in range(201):
            _,ok=entry(250+i,i+200-c)
            assert ok==(i not in gates or c in {0,200})
    for t in range(1,201):
        for k in range(51):
            _,ok=entry(300+t,k+t)
            assert ok==(not 2<=k%10<=7 and (k!=49 or t==1))
    first=(*range(301,501),*range(251,301))
    low=graph.judge(tuple(j for h,v in enumerate(first,1) for j in (v,h)))
    assert low.legal and low.G==low.R==0
    # Add the X change of contacts and all the individual Y increments from
    # inserting that X, even if some differences are between unused coordinates.
    TX=[[0]*201 for _ in range(51)]
    CX=[[0]*201 for _ in range(51)]
    for i in range(1,51):
        a=250+i
        partial=0
        init=entry(a,200+i)[0]
        for c in range(1,201):
            j=201-c
            h=300+j
            partial+=entry(h,i+j)[0]-entry(h,i-1+j)[0]
            TX[i][c]=entry(a,i+200-c)[0]-init+partial
            CX[i][c]=CX[i][c-1]+graph.O[a]*(graph.p[h]+1)-graph.O[h]*(graph.p[a]+1)
    rows=[(10**16,None,10**16)]*499001
    count=0
    loss3000=0
    for b in range(5):
        i=10*b+1
        end=i+9+(b==4)
        def frompos(t):
            lo=sum(t[a][200] for a in range(1,i))
            mid=[sum(t[a][y] for a in range(i+1,i+8)) for y in range(201)]
            tail=[sum(t[a][z] for a in range(i+8,end)) for z in range(201)]
            return [lo+v for v in t[i]],mid,tail
        rx,ry,rz=frompos(TX)
        cx,cy,cz=frompos(CX)
        for x in range(201):
            for y in range(x+1):
                ra=rx[x]+ry[y]
                ca=low.C+cx[x]+cy[y]
                limit=y+1
                if b==4 and y>=(50 if label=="five" else 97):
                    loss3000+=(50 if label=="five" else 97)
                count+=limit
                for z in range(limit):
                    r=ra+rz[z]
                    fee=ca+cz[z]
                    c,v,d=rows[r]
                    if fee<c:
                        rows[r]=(fee,(b,x,y,z),c)
                    elif fee<d:
                        rows[r]=(c,v,fee)
    extra=(200,)*49+(199,)
    score=low.C+sum(CX[i][v] for i,v in enumerate(extra,1))
    risk=sum(TX[i][v] for i,v in enumerate(extra,1))
    assert risk in (498998,498999) and rows[risk][1] is None
    rows[risk]=(score,extra,10**16)
    assert count+1==6868506 and sum(q[1] is not None for q in rows)==99802
    best=sha256()
    second=sha256()
    mincost=10**16
    n=0
    for r in [*range(0,499001,5),risk]:
        c,v,d=rows[r]
        assert v and c<d<=10**16
        if d<10**16:
            n+=1
            mincost=min(mincost,d-c)
        if r==risk:
            u=v
        else:
            b,x,y,z=v
            u=(200,)*(10*b)+(x,)+(y,)*7+(z,)*(1+(b==4))
            u+=(0,)*(50-len(u))
        best.update((" ".join(map(str,(r,*u)))+"\n").encode())
        second.update(f"{r} {c} {d}\n".encode())
    assert best.hexdigest()==ref.get("vector_sha",ref.get("winner_vector_sha"))
    return {"direct":count+1,"lower_than_nominal":loss3000,"occupied":99802,
            "at_least_two":n,"smallest_fee_gap":mincost,"vector_sha":best.hexdigest(),
            "fee_sha":second.hexdigest()}


if __name__=="__main__":
    print(json.dumps({k:run(k) for k in ("five","ten")},indent=2))
