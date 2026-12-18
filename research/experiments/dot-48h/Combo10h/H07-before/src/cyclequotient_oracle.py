from pathlib import Path
from itertools import product
import json,subprocess,sys,statistics,random,re
sys.path.insert(0,'bench_evidence');from judge import Instance
p=Path('evidence/cyclequotient-proof');p.mkdir(exist_ok=True)
R=random.Random(289419478)
def word(a):return ' '.join(map(str,a))
def make(f,n,B,V,S,R,W,A):
 f.write_text('\n'.join(map(word,[(n,119,B)]+V+S+R+[(len(A),)]+A+W))+'\n');return Instance(f)
def solve(f,A,T,ms=300):
 z=subprocess.run(['bin/cyclequotient-replay'],input=f.read_text()+word(A)+'\n'+word(T)+f'\n{ms}\n',text=True,capture_output=True,check=True,timeout=6)
 return z.stdout.encode(),z.stderr.strip()
total=legal=extra=0;data=[]
for k in range(240):
 n=R.randrange(7,17);U=list(range(1,n+1));a=U[:];b=U[:];R.shuffle(a);R.shuffle(b)
 rank={x:i for i,x in enumerate(a)};ix={x:i for i,x in enumerate(b)}
 W=[(R.randint(1,min(rank[x],ix[x])+1),R.randint(max(rank[x],ix[x])+1,n))for x in U]
 D=[(u,v)for u in U for v in U if rank[u]<rank[v]and ix[u]<ix[v]and R.random()<.19]
 V=[(R.randrange(101),R.randrange(50001),R.randrange(1,10001),1)for x in a]
 S=[[R.randrange(101)for _ in U]for _ in U];Risk=[[R.randrange(1001)/1000 for _ in U]for _ in U]
 f=p/'last.in';I=make(f,n,10**15,V,S,Risk,W,D)
 c=I.judge(word(a).encode());d=I.judge(word(b).encode());assert c['valid']and d['valid']
 B=max(c['cost'],d['cost']) if k%4 else 10**15;I=make(f,n,B,V,S,Risk,W,D);c=I.judge(word(a).encode());d=I.judge(word(b).encode())
 seen=set();cs=[]
 for i in range(n):
   if i in seen:continue
   j=i;z=[]
   while j not in seen:
      z.append(j);seen.add(j);j=ix[a[j]]
   assert j==i
   if len(z)>1:cs.append(z)
 best=max(c['score'],d['score'])
 for selection in product(range(2),repeat=len(cs)):
    q=a[:]
    for j,k0 in enumerate(selection):
       if k0:
          for i in cs[j]:q[i]=b[i]
    e=I.judge(word(q).encode());total+=1
    if e['valid']:legal+=1;best=max(best,e['score'])
 out,trace=solve(f,a,b);x=I.judge(out)
 assert x['valid']and abs(x['score']-best)<1.e-9,(k,a,b,best,x,trace)
 extra+=x['score']>max(c['score'],d['score'])+1.e-9;data.append(dict(k=k,n=n,cycles=len(cs),a=c,b=d,best=x,trace=trace))
k=80;n=6*k;U=list(range(1,n+1));A=U[:];T=U[:];Y=U[:];W=[];D=[]
for j in range(3):
 lo=2*k*j;hi=lo+2*k;T[lo:hi]=[*(lo+x for x in range(k+1,2*k+1)),*(lo+x for x in range(1,k+1))]
 if j==1:Y[lo:hi]=T[lo:hi]
 W +=[(lo+1,hi)]*(2*k)
 for t in (lo+1,lo+k+1):
    D.extend((x,x+1)for x in range(t,t+k-1))
 old0=set(zip(A[lo:hi],A[lo+1:hi]))
S0=set();S1=set()
for j in range(3):
 lo=2*k*j;hi=lo+2*k
 S0|=set(zip(A[lo:hi],A[lo+1:hi]));S1|=set(zip(T[lo:hi],T[lo+1:hi]))
high=S0|S1|set(zip(Y,Y[1:]));V=[(1,1,1,1)]*n
q=p/'wide-quotient.in';I=make(q,n,n*119+n*(n+1)//2,V,[[100 if(u,v)in high else 1 for v in U]for u in U],[[0]*n for u in U],W,D)
a=I.judge(word(A).encode());b=I.judge(word(T).encode());goal=I.judge(word(Y).encode());assert a['valid']and b['valid']and goal['valid'] and goal['score']>max(a['score'],b['score'])
x,trace=solve(q,A,T);out=I.judge(x);assert out==goal,(trace,out)
assert 'group 3' in trace and 'inputCycles 240' in trace
(root,idx)=Path('batches/owned-teachers-resumed'),{x['file']:i for i,x in enumerate(json.loads(Path('bench_evidence/freeze2.json').read_text()))}
sources={}
for r in map(json.loads,(root/'runs.jsonl').read_text().splitlines()):
 name=r['input']['file']
 if r['own_teacher_delta']>1.e-10 and (name not in sources or r['teacher_score']>sources[name]['teacher_score']):sources[name]=r
real=[]
for name,r in sorted(sources.items()):
 i=idx[name];f=Path('bench_evidence/frozen2')/name;I=Instance(f)
 A=list(map(int,(root/f'{i}.root').read_text().split()));B=list(map(int,(root/f'{i}-{r["teacher_limit"]}.teacher').read_text().split()))
 a=I.judge(word(A).encode());b=I.judge(word(B).encode())
 out,tail=solve(f,A,B,130);qv=I.judge(out);assert qv['valid']
 cpu=float(re.search(r'cpu ([\d\.]+)',tail)[1]);complete=int(re.search(r'full (\d+)',tail)[1])
 real.append(dict(case=name,root=a['score'],target=b['score'],actual=qv['score'],cpu=cpu,full=complete,trace=tail))
s={'small':{'inputs':len(data),'tested':total,'legal':legal,'better_than_both':extra},'wide':{'root': 'two three-block parents', 'lives':trace,'target':goal, 'actual':goal},
   'diagnostic_owned':{'graphs':len(real),'hit':sum(z['actual']>=z['target']-1.e-9 for z in real),'beats_target':sum(z['actual']>z['target']+1.e-9 for z in real),'full':sum(z['full']for z in real),
                       'median_cpu':statistics.median(z['cpu']for z in real),'max_cpu':max(z['cpu']for z in real),'mean_from_target':statistics.mean(z['actual']-z['target']for z in real)}}
(p/'summary.json').write_text(json.dumps(s,indent=2)+'\n');(p/'owned.jsonl').write_text('\n'.join(map(json.dumps,real))+'\n');print(json.dumps(s))
