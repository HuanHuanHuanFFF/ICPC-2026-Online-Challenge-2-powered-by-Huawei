"""Zero budget slack. Generate a legal witness by pooling increasing
density runs in disjoint chains, then shuffle the task identifiers."""
from pathlib import Path
import random
import subprocess
import sys

r=random.Random(190237)
root=Path("build/cf2291")
dst=root/"blankB13"
exe=dst/(sys.argv[1]+".exe")
success=0
for case,(n,k) in enumerate([(120,3),(120,13),(260,5),(260,23),(500,3),(500,9),(500,32)]):
    O=[r.randint(1,50000) for _ in range(n)]
    P=[r.randint(1,10000) for _ in range(n)]
    Q=[r.randint(1,10000) for _ in range(n)]
    ids=list(range(n))
    r.shuffle(ids)
    edges=[]
    allparts=[]
    for i in range(k):
        chain=ids[i::k]
        edges+=list(zip(chain,chain[1:]))
        parts=[]
        for u in chain:
            parts.append((O[u],P[u],[u]))
            while len(parts)>1:
                o,p,a=parts[-2]
                x,y,b=parts[-1]
                if p*x>=y*o:break
                parts[-2:]=[(o+x,p+y,a+b)]
        allparts+=parts
    order=[u for _,_,part in sorted(allparts,key=lambda a:a[0]/a[1]) for u in part]
    B=0;length=100
    for u in order:
        B+=length*P[u]+O[u]*Q[u]
        length+=O[u]
    f=dst/f"chainstress-{case}.in"
    with f.open("w") as fd:
        print(n,100,B,file=fd)
        for o,p,q in zip(O,P,Q):print(50,o,p,q,file=fd)
        for _ in range(2*n):print(" ".join("0" for _ in range(n)),file=fd)
        print(len(edges),file=fd)
        for u,v in edges:print(u+1,v+1,file=fd)
        for i in range(n):print(1,n,file=fd)
    ans=f.with_suffix(".out")
    with f.open("rb") as src,ans.open("wb") as out:
        p=subprocess.run([exe,*sys.argv[2:]],stdin=src,stdout=out,stderr=subprocess.PIPE,check=True)
    sc=subprocess.run([root/"score.exe",f,ans],capture_output=True,text=True)
    print(n,k,sc.stdout.strip().replace("\n"," "),flush=True)
    success+=sc.returncode==0
print("passed",success,"of 7")
