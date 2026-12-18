"""Boundary-crossing triangle chains defeat both fixed bands and the uncompressed fee lattice."""
from pathlib import Path
import hashlib,itertools,math,json,subprocess,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/taxed-frontier-proof');D.mkdir(exist_ok=True,parents=True)
word=lambda x:' '.join(map(str,x))
def fee(a,V):
    O=1;c=0
    for x in a:
       _,o,p,q=V[x-1];c+=O*p+o*q;O+=o
    return c
def put(f,n,B,V,G,Ri,arcs,W):
 f.write_text('\n'.join(map(word,[(n,1,B),*V,*G,*Ri,(len(arcs),),*arcs,*W]))+'\n')
 return Instance(f)
def test(f,I,bin):
    r=subprocess.run(['bin/'+bin],input=f.read_bytes(),capture_output=True,check=True,timeout=3)
    a=r.stderr.decode().strip().splitlines();got=I.judge(r.stdout)
    return got,[m.split()for m in a],list(map(int,r.stdout.split()))
wide=[]
for n in (69,249,498):
    ids=list(range(1,n+1))
    V=[(1,2*(x//3)+(x%3),1,1)for x in range(n)]
    arcs=[(t+2,t)for t in ids[::3]]
    W=[(max(1,x//3*3),min(n,x//3*3+4))for x in range(n)]
    base=sum(([t+2,t,t+1]for t in ids[::3]),[])
    tgt=base.copy();h=3*(n//6)-1;tgt[h],tgt[h+1]=tgt[h+1],tgt[h]
    B=fee(base,V)+3;assert fee(tgt,V)==B
    G=[[0]*n for _ in ids];Ri=[[0]*n for _ in ids]
    for x,y in zip(tgt,tgt[1:]):G[x-1][y-1]=100
    f=D/(f'overlap-{n}.in');I=put(f,n,B,V,G,Ri,arcs,W)
    assert I.judge(word(base).encode())['valid'] and I.judge(word(tgt).encode())['valid']
    # Explicitly witness each internal cut has at least two feasible member sets.
    for t in range(1,n):
        a=base.copy()
        if t%3:
           q=(t//3)*3;a[q:q+3]=a[q+2:q+3]+a[q:q+2]
        else:a[t-1],a[t]=a[t],a[t-1]
        assert set(a[:t])!=set(base[:t])
        assert I.judge(word(a).encode())['valid'],(n,t)
    q,M,sol=test(f,I,'taxedfrontier-replay')
    a,V0,unused=test(f,I,'slidingfees-replay')
    b,U0,unused=test(f,I,'packedbands-replay')
    assert q['valid'] and sol==tgt and q['cost']==B and M[0][3]=='1'
    if n>=249:assert not a['valid'] and not b['valid'],(n,V0,U0)
    assert int(M[1][1])>=n//3 and int(M[0][9])<=3,(n,M)
    wide.append(dict(n=n,changed_cut_witnesses=n-1,original_base_cost=fee(base,V),
        cost=q['cost'],budget=B,score=q['score'],certified=True,
        raw_layers=int(M[1][3]),taxed_layers=int(M[0][9])+1,triangles=int(M[1][1]),
        width=int(M[0][2]),states=int(M[0][6]),previous_no_lattice=not a['valid'],
        previous_no_fixed_bands=not b['valid'],sha256=hashlib.sha256(f.read_bytes()).hexdigest()))
j=dict(wide=wide,low_level='See TriangleBudget and PackedSmith independent audits of paid identity. This replay tests actual append membership including past-expired tasks.')
(D/'summary.json').write_text(json.dumps(j,indent=2)+'\n');print(json.dumps(j),flush=True)
