from pathlib import Path
import random,itertools,subprocess,json,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
R=random.Random(7658591248730)
root=Path('evidence/orbit-splinter-proof');root.mkdir(parents=True,exist_ok=True)
def word(q):return ' '.join(map(str,q))
def cost(q,V):
 o=1;c=0
 for x in q:
    _,d,p,s=V[x-1];c+=p*o+s*d;o+=d
 return c
def make(path,a,b,goal=None):
 n=len(a);V=[(R.randrange(101),R.randrange(50001),R.randrange(1,10001),1) for _ in a]
 if goal:V=[(1,1,17,1)]*n
 rank=[{x:i for i,x in enumerate(q,1)}for q in (a,b,goal)if q]
 W=[(R.randint(1,min(r[x]for r in rank)),R.randint(max(r[x]for r in rank),n))for x in range(1,n+1)]
 D=[(x,y)for x in a for y in a if all(k[x]<k[y]for k in rank)and R.random()<(.13 if n<20 else 4/n)]
 if goal:
   value=set(zip(goal,goal[1:]));S=[[100 if (x,y)in value else 1 for y in range(1,n+1)]for x in range(1,n+1)]
   Q=[[0]*n for x in a]
 else:
   S=[[R.randrange(101)for _ in a]for _ in a];Q=[[f"{R.randrange(1001)/1000:.3f}" for _ in a]for _ in a]
 B=max(cost(a,V),cost(b,V))if R.randrange(3)==0 else cost(a,V)
 path.write_text('\n'.join(map(word,[(n,1,B),*V,*S,*Q,(len(D),),*D,*W]))+'\n')
 return Instance(path)
def call(path,a,b):
 z=subprocess.run(['bin/orbitsplinter-replay'],input=path.read_text()+word(a)+'\n'+word(b)+'\n',capture_output=True,text=True,timeout=6,check=True)
 return list(map(int,z.stdout.split())),z.stderr.strip()
def rotate(a,b,walk,u,L):
 q=a[:];z=len(walk)
 for k in range(L-1):i=walk[(u+k)%z];q[i]=b[i]
 q[walk[(u+L-1)%z]]=a[walk[u]]
 return q
def expected(I,a,b):
 av=I.judge(word(a).encode());bv=I.judge(word(b).encode());assert av['valid']
 pos={x:i for i,x in enumerate(a)};seen=set();legal=0;tried=0;best=max(av['score'],bv['score'] if bv['valid']else -1)
 start=best
 for i in range(len(a)):
    p=i;z=[]
    while p not in seen:seen.add(p);z.append(p);p=pos[b[p]]
    for u in range(len(z)):
       for l in range(2,len(z)):
          q=rotate(a,b,z,u,l);v=I.judge(word(q).encode());tried+=1
          if v['valid']:best=max(best,v['score']);legal+=1
 return start,best,legal,tried
rows=[]
for k in range(280):
 n=R.randrange(7,21);a=list(range(1,n+1));b=a[:];R.shuffle(a);R.shuffle(b)
 f=root/'last.in';I=make(f,a,b);start,best,legal,tried=expected(I,a,b)
 q,t=call(f,a,b);v=I.judge(word(q).encode());assert v['valid']and abs(v['score']-best)<1e-9,(k,n,start,best,v,t)
 rows.append(dict(k=k,n=n,best=best,start=start,legal=legal,tried=tried))
n=480;a=list(range(1,n+1));b=a[:]
z=[i for mod in [0,1,2]for i in range(mod,n,3)]
for p,q in zip(z,z[1:]+z[:1]):b[p]=a[q]
goal=rotate(a,b,z,28,91)
f=root/'single-relative-circle.in';I=make(f,a,b,goal);av=I.judge(word(a).encode());bv=I.judge(word(b).encode())
answer=I.judge(word(goal).encode());assert av['valid']and bv['valid']and answer['valid']
d,t=call(f,a,b);v=I.judge(word(d).encode())
assert d==goal and v==answer and answer['score']>max(av['score'],bv['score']),(t,v,answer)
q=dict(n=n,base=av,other=bv,target=answer,actual=v,nonsource_task_slots=sum(z!=i and z!=j for i,j,z in zip(a,b,d)),
       changed_positions=sum(y!=x for x,y in zip(a,d)),trace=t)
assert q['nonsource_task_slots']==1
summary={'small':dict(cases=len(rows),tried=sum(x['tried']for x in rows),legal=sum(x['legal']for x in rows),wins=sum(x['best']>x['start']+1e-9 for x in rows)),'wide_one_circuit':q}
(root/'summary.json').write_text(json.dumps(summary,indent=2)+'\n')
(root/'small.jsonl').write_text('\n'.join(map(json.dumps,rows))+'\n')
print(json.dumps(summary),flush=True)
