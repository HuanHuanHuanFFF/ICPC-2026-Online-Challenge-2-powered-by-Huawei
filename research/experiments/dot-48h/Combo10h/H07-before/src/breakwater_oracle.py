from pathlib import Path
from itertools import permutations
from functools import cache
import json,random,subprocess
p=Path('evidence/breakwater-proof');p.mkdir(exist_ok=True)
R=random.Random(6951304);F=1<<55
def word(x):return ' '.join(map(str,x))
def render(n,S,arcs,windows):
 return '\n'.join(map(word,[(n,100,10**15)]+[(1,1,1,1)for _ in range(n)]+S+[[0]*n for _ in range(n)]+[(len(arcs),)]+arcs+windows))+'\n'
def geometry(root,off,perm,windows,arcs):
 n=len(root);m=len(perm);blist=[(root[off+2*i],root[off+2*j+1])for i,j in enumerate(perm)]
 gate=[0]*m;option=[0]*m
 at={x:i for i,blk in enumerate(blist)for x in blk}
 for u,v in arcs:
    if u in at and v in at and at[u]!=at[v]:gate[at[v]]|=1<<at[u]
    elif u in at and v in at and (v,u)==blist[at[u]]:return False
 for s in range(m):
    t=off+2*s+1
    for i,(x,y)in enumerate(blist):
       a,b=windows[x-1];c,d=windows[y-1]
       if a<=t<=b and c<=t+1<=d:option[s]|=1<<i
 @cache
 def search(mask):
   s=mask.bit_count()
   return s==m or any(option[s]>>i&1 and not(mask>>i&1)and not(gate[i]&~mask)and search(mask|1<<i)for i in range(m))
 return search(0)
rows=[];cycle=Hall=exact=feasible=assignmentTotal=0;maxgap=0;changed=0
for k in range(220):
 n=R.randint(7,12);seq=list(range(1,n+1));a=seq[:];R.shuffle(a);rank={x:i+1 for i,x in enumerate(a)}
 W=[(1,n)if k%4==0 else(R.randint(max(1,rank[x]-(2 if k%2 else n)),rank[x]),R.randint(rank[x],min(n,rank[x]+(2 if k%2 else n))))for x in seq]
 A=[(u,v)for u in seq for v in seq if rank[u]<rank[v]and R.random()<(.17 if k%3==0 else .04)]
 S=[[R.randrange(101)for _ in seq]for _ in seq]
 s=render(n,S,A,W);off=k%2
 run=subprocess.run(['bin/breakwater-scope'],input=s+word(a)+f'\n{off} {k%3}\n',text=True,capture_output=True,timeout=7)
 if run.returncode:
    (p/'failed.in').write_text(s+word(a)+f'\n{off} {k%3}\n');print(k,run.returncode,run.stdout,run.stderr,a,W,A,flush=True);run.check_returncode()
 x=run.stdout.splitlines()
 m=int(x[0]);assert len(x)==m+3
 weights=[list(map(int,w.split()))for w in x[1:m+1]];v,cy,hs,cut,depth=map(int,x[m+1].split());served=tuple(int(i)-1 for i in x[-1].split())
 best=F;lo=F
 for perm in permutations(range(m)):
   w=[weights[j][i]for j,i in enumerate(perm)];a0=sum(w)
   if max(w)>=F:continue
   assignmentTotal+=1;lo=min(lo,a0)
   if geometry(a,off,perm,W,A):feasible+=1;best=min(best,a0)
 assert best==v and geometry(a,off,served,W,A) and sum(weights[j][i]for j,i in enumerate(served))==v,(k,m,best,v,served,cy,hs,cut,depth)
 maxgap=max(maxgap,v-lo);changed+=v>lo;cycle+=cy>0;Hall+=hs>0;exact+=1
 if (cy or hs) and len(rows)<20:
    stem='certificate-'+str(k)
    (p/(stem+'.in')).write_text(s);(p/(stem+'.root')).write_text(word(a)+f'\n{off} {k%3}\n')
    rows.append((k,stem,v,lo,cy,hs,cut,depth))
z={'tiny_exact':exact,'finite_matchings':assignmentTotal,'valid_contract_matchings':feasible,'with_cycle_witness':cycle,'with_hall_witness':Hall,'raw_bound_too_low':changed,'max_bound_too_low':maxgap,'examples':rows}
(p/'result.json').write_text(json.dumps(z,indent=2)+'\n');print(json.dumps(z))
