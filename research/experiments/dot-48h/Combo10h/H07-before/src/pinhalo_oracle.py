from pathlib import Path
from itertools import combinations,permutations,product
import json,subprocess,sys
sys.path.insert(0,'bench_evidence');from judge import Instance
p=Path('evidence/pinhalo-proof');p.mkdir(exist_ok=True)
def word(v):return ' '.join(map(str,v))
def render(f,n,B,V,S,R,W,arcs):
 f.write_text('\n'.join(map(word,[(n,125,B)]+V+S+R+[(len(arcs),)]+arcs+W))+'\n')
 return Instance(f)
A=list(range(1,18));n=len(A);old=A[:];p0=9
A[2],A[11]=A[11],A[2];A[4],A[14]=A[14],A[4]
D=A[:];D[1],D[2],D[3]=A[3],A[1],A[2]
D[11],D[12],D[13]=A[13],A[11],A[12]
t=[{x:i+1 for i,x in enumerate(a)}for a in (old,A,D)]
S={(u,v)for u,v in zip(D,D[1:])};oldS=set(zip(A,A[1:]))
W=[(min(a[x]for a in t),max(a[x]for a in t))for x in old];B=125*n+n*(n+1)//2
f=p/'reorder-nontravellers.in';I=render(f,n,B,[(1,1,1,1)]*n,[[100 if(u,v)in S else 51 if(u,v)in oldS else 1 for v in old]for u in old],[[0]*n for u in old],W,[])
frame=I.judge(word(A).encode());target=I.judge(word(D).encode());V=I.judge(word(old).encode());assert all(x['valid']for x in(frame,target,V))
movers=[set(z)^set(o) for z,o in ((A[:p0-1],old[:p0-1]),(A[p0:],old[p0:]))]
sides=[]
for a,m in zip((A[:p0-1],A[p0:]),movers):
 a1=[x for x in a if x in m];fixed=[x for x in a if x not in m];out=[]
 for k in combinations(range(len(a)),len(a1)):
    for b in permutations(a1):
       c=iter(b);d=iter(fixed);out.append([next(c)if i in k else next(d)for i in range(len(a))])
 sides.append(out)
best=frame['score'];valid=count=0
for l,r in product(*sides):
 z=I.judge(word(l+[p0]+r).encode());count+=1
 if z['valid']:best=max(best,z['score']);valid+=1
assert best<target['score']-1.e-5
results={}
for tag,poses in (('automatic',[]),('scope',[2,3,4,12,13,14])):
 x=subprocess.run(['bin/pinhalo-replay'],input=f.read_bytes()+word(old).encode()+b'\n'+word(A).encode()+f'\n{p0} 400 {len(poses)} '.encode()+word(poses).encode()+b'\n',capture_output=True,check=True,timeout=7)
 z=I.judge(x.stdout);assert z['valid'];results[tag]=dict(out=z,trace=x.stderr.decode().strip())
assert results['scope']['out']==target
z=dict(root=V,projected=frame,target=target,identity_only=dict(n=count,legal=valid,best=best),branches=results)
(p/'summary.json').write_text(json.dumps(z,indent=2)+'\n');print(json.dumps(z))
