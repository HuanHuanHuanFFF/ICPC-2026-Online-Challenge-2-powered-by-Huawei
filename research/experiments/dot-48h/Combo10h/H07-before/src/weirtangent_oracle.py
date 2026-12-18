from pathlib import Path
from itertools import permutations
import json,random,subprocess,sys
sys.path.insert(0,'bench_evidence');from judge import Instance
p=Path('evidence/weirtangent-proof');p.mkdir(exist_ok=True)
R=random.Random(7241341029)
def word(v):return ' '.join(map(str,v))
def render(f,n,B,V,S,D,W,arcs):
 f.write_text('\n'.join(map(word,[(n,117,B)]+V+S+D+[(len(arcs),)]+arcs+W))+'\n')
 return Instance(f)
def call(f,a,slots,density):
 z=subprocess.run(['bin/weirtangent-replay'],input=f.read_text()+word(a)+f'\n{len(slots)} {density} 0 550 0 '+word(slots)+'\n',capture_output=True,text=True,check=True,timeout=8)
 return z.stdout.encode(),z.stderr.strip()
total=legal=improved=0;logs=[]
for i in range(130):
 n=R.randint(8,16);K=list(range(1,n+1));a=K[:];R.shuffle(a);pos={x:j+1 for j,x in enumerate(a)}
 W=[(1,n)if i%4==0 else (R.randint(1,pos[x]),R.randint(pos[x],n))for x in K]
 DAG=[(u,v)for u in K for v in K if pos[u]<pos[v]and R.random()<.12]
 V=[(R.randrange(101),R.randrange(50001),R.randrange(1,10001),1)for x in a]
 S=[[R.randrange(101)for _ in a]for _ in a];risk=[[R.randrange(1001)/1000 for _ in a]for _ in a]
 f=p/'last.in';I=render(f,n,10**15,V,S,risk,W,DAG);base=I.judge(word(a).encode());B=base['cost'] if i&1 else 10**15
 I=render(f,n,B,V,S,risk,W,DAG);base=I.judge(word(a).encode())
 slots=sorted(R.sample(K,R.randrange(3,8)));top=base['score']
 for w in permutations([a[j-1]for j in slots]):
   b=a[:]
   for t,x in zip(slots,w):b[t-1]=x
   q=I.judge(word(b).encode());total+=1
   if q['valid']:legal+=1;top=max(top,q['score'])
 out,trace=call(f,a,slots,0);q=I.judge(out)
 assert q['valid']and abs(q['score']-top)<1.e-9,(i,n,q,top,trace)
 improved+=top>base['score']+1.e-9;logs.append((i,top,base['score'],trace))
n=132;A=list(range(1,n+1));T=A[:];one=[7,17,29,41,53,65];two=[66,79,91,103,115,127]
for z in (one,two):
 for i,k in enumerate(z):T[k-1]=A[z[(i+1)%len(z)]-1]
goal=set(zip(T,T[1:]));old=set(zip(A,A[1:]));B=117*n+n*(n+1)//2
at={x:i+1 for i,x in enumerate(T)}
f=p/'twelve-sites.in';W=[(min(i,at[i]),max(i,at[i]))for i in A]
I=render(f,n,B,[(1,1,1,1)]*n,[[100 if(x,y)in goal else 70 if(x,y)in old else 1 for y in A]for x in A],[[0]*n for _ in A],W,[])
q=I.judge(word(T).encode());b=I.judge(word(A).encode());assert q['valid']and q['score']>b['score'];ops={}
for mode,sites,density in [('exact',one+two,0),('hints',[],5),('hints6',[],6)]:
 y,t=call(f,A,sites,density);v=I.judge(y);assert v['valid'];ops[mode]=dict(trace=t,out=v)
assert ops['exact']['out']==q
z0=subprocess.run(['bin/cycleweirflex-replay'],input=f.read_bytes()+word(A).encode()+b'\n0 210 0\n',capture_output=True,check=True,timeout=7)
ctrl=I.judge(z0.stdout);assert ctrl['score']<q['score']-1.e-9
best=dict(tiny=dict(cases=len(logs),words=total,valid=legal,wins=improved),large=dict(root=b,target=q,old_scope=ctrl,modes=ops))
(p/'summary.json').write_text(json.dumps(best,indent=2)+'\n');(p/'tiny.jsonl').write_text('\n'.join(map(json.dumps,logs))+'\n');print(json.dumps(best))
