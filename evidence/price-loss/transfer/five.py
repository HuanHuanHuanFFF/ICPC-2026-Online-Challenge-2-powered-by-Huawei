"""A 500-task pair of chains. Fixed parameter rows and physical arcs only."""
from pathlib import Path
from hashlib import sha256
import argparse
import gzip

HERE=Path(__file__).resolve().parent
K=(97,97,97,99,99)
LEVEL=(3,3,3,5,6)
S=399
PROFILES={"peak":(994015416044198,58081),"both":(999445925090095,58082)}


def weights():
    a,d=[0],[0]
    for b,(k,l) in enumerate(zip(K,LEVEL)):
        a.extend([5]+[70]*6+[5*k-420])
        d.extend([l+1]+[l*k//7+int(j<l*k%7) for j in range(7)])
        if b<4:
            a.extend([5,0])
            d.extend([l-1,2])
        else:
            a.extend([3,2])
            d.extend([l-4,3])
    return a,d


def make(budget,j):
    A,D=weights()
    assert len(A)==len(D)==51 and sum(A)==2495 and sum(D)==2010
    # A_i tasks occupy the even slots. The 250 odd slots interleave X and Y.
    tasks=[(0,1)]*250+[(S*a,d-1) for a,d in zip(A[1:],D[1:])]+[(1,9999)]*200
    locks=[(i,i+1) for i in range(251,500) if i!=300]
    windows=[(2*i,2*i) for i in range(1,251)]+[(1,500)]*250
    g=[[0]*501 for _ in range(501)]
    r=[[0]*501 for _ in range(501)]
    def add(job,pos,nominal,ok):
        assert 0<=nominal<=1000*(1+(pos>1))
        for u,v,z in ((job,pos,min(1000,nominal)),(pos-1,job,max(0,nominal-1000))):
            if not u:
                continue
            g[u][v]=100*z if ok else 0
            r[u][v]=z if ok else 1000
    F=0
    for i in range(51):
        if i:
            B=5 if i==1 else 10
            if 42<=i<=48:
                B=13 if i==48 else 12
            if i>48:
                B=A[i]
            F+=A[i]-B
            for y in range(201):
                correction=200*(10-B) if i>41 and y>=50 else 0
                add(250+i,i+200-y,B*y+correction,i%10!=0 or i==50 or y in (0,200))
        for h in range(1,201):
            ok=(i%10 not in range(2,8)) and (i!=49 or h==1)
            add(300+h,i+h,F,ok)
    assert F==2000
    def dec(z):
        return f"{z//1000}.{z%1000:03d}"
    lines=[f"500 1 {budget}"]+[f"{dec(j)} {o} {p} 1" for o,p in tasks]
    for matrix in (g,r):
        lines.extend(" ".join(map(dec,row[1:])) for row in matrix[1:])
    lines+=[str(len(locks))]+[f"{u} {v}" for u,v in locks+windows]
    return ("\n".join(lines)+"\n").encode()


if __name__=="__main__":
    args=argparse.ArgumentParser()
    args.add_argument("--create",action="store_true")
    save=args.parse_args().create
    for key,pair in PROFILES.items():
        data=make(*pair)
        path=HERE/("five-"+key+".in.gz")
        if save and not path.exists():
            path.write_bytes(gzip.compress(data,mtime=0))
        assert gzip.decompress(path.read_bytes())==data
        print(path.name,sha256(data).hexdigest())
