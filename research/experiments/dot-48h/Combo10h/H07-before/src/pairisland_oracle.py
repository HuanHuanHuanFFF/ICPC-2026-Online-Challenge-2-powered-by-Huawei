from itertools import permutations
from pathlib import Path
import json,random,subprocess,sys,re
sys.path.insert(0,'bench_evidence')
from judge import Instance
p=Path('evidence/pairisland-proof');p.mkdir(exist_ok=True)
R=random.Random(808936517)
def word(x):return ' '.join(map(str,x))
def write(f,n,L,B,v,S,Risk,D,W):
 f.write_text('\n'.join(map(word,[(n,L,B)]+v+S+Risk+[(len(D),)]+D+W))+'\n');return Instance(f)
def run(f,base,pos):
 x=subprocess.run(['bin/pairisland-replay'],text=True,input=f.read_text()+word(base)+'\n'+str(len(pos))+' '+word(pos)+' 350\n',capture_output=True,timeout=8,check=True)
 return x.stdout,x.stderr.strip()
rows=[];valid=total=won=0
for k in range(160):
 n=R.randint(7,16);P=list(range(1,n+1));a=P[:];R.shuffle(a);pid={x:j for j,x in enumerate(a,1)}
 w=[(1,n)if k%4==0 else(R.randint(1,pid[x]),R.randint(pid[x],n))for x in P]
 dag=[(u,v)for u in P for v in P if pid[u]<pid[v]and R.random()<.10]
 V=[(R.randrange(101),R.randint(0,50000),R.randint(1,10000),1)for _ in P]
 S=[[R.randrange(101)for _ in P]for _ in P];risk=[[R.randrange(1001)/1000 for _ in P]for _ in P]
 f=p/'last-small.in';z=write(f,n,133,10**15,V,S,risk,dag,w);base=z.judge(word(a).encode());assert base['valid']
 B=base['cost'] if k%5<=2 else 10**15;z=write(f,n,133,B,V,S,risk,dag,w);base=z.judge(word(a).encode());bv=base['score']
 foci=list(range(1,n));R.shuffle(foci);pos=[]
 for i in foci:
    if all(abs(i-j)>=2 for j in pos):pos.append(i)
    if len(pos)==6:break
 pos.sort();groups=[a[j-1:j+1] for j in pos]
 best=bv
 for q in permutations(groups):
    b=a[:]
    for j,v in zip(pos,q):b[j-1:j+1]=v
    s=z.judge(word(b).encode());total+=1
    if s['valid']:valid+=1;best=max(best,s['score'])
 out,trace=run(f,a,pos);x=z.judge(out.encode())
 assert x['valid'] and abs(x['score']-best)<1e-8,(k,best,bv,x,trace,a,pos)
 assert int(re.search(r'complete (\d+)',trace)[1])==1
 won+=(best>bv+1e-8);rows.append((k,n,pos,base,x,trace))
n=146;A=list(range(1,n+1));pos=[1,16,31,49,64,82,100,124,145];B=A[:]
groups=[A[j-1:j+1]for j in pos]
for j,v in zip(pos,groups[3:]+groups[:3]):B[j-1:j+1]=v
real=set(zip(B,B[1:]));old=set(zip(A,A[1:]));L=100;B0=n*L+n*(n+1)//2
f=p/'fixed-pin-146.in';free={x for pair in groups for x in pair};w=[(1,n)if i in free else(i,i)for i in A]
z=write(f,n,L,B0,[(1,1,1,1)]*n,[[100 if (x,y) in real else 32 if(x,y)in old else 1 for y in A]for x in A],[[0]*n for x in A],[],w)
out,trace=run(f,A,pos);q=z.judge(out.encode());goal=z.judge(word(B).encode());assert q['valid']and abs(q['score']-goal['score'])<1.e-8
live,stderr=run(f,A,[]);l=z.judge(live.encode());assert l['valid']
s={'tiny':{'domains':len(rows),'orders':total,'valid':valid,'improved':won},'long_gaps':{'root':z.judge(word(A).encode()),'target':goal,'predeclared_scope':q,'predeclared_trace':trace,'automatic':l,'automatic_trace':stderr}}
(p/'summary.json').write_text(json.dumps(s,indent=2)+'\n');(p/'checks.jsonl').write_text('\n'.join(map(json.dumps,rows))+'\n');print(json.dumps(s))
