"""Independent hard-budget replay. Tiny owned instances; no optimizations keyed to fixture."""
from pathlib import Path
from itertools import permutations
import json,random,subprocess,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
p=Path('evidence/bookcurrency-proof');p.mkdir(exist_ok=True)
R=random.Random(71170051)
def word(w):return ' '.join(map(str,w))
def mk(f,n,L,B,V,S,Risk,edges,W):
 f.write_text('\n'.join(map(word,[(n,L,B)]+V+S+Risk+[(len(edges),)]+edges+W))+'\n');return Instance(f)
stats={k:0 for k in ('tries','shapes','old','new','gained','lost','strictly_better','strictly_worse','best_witnesses','best_exactB')}
ex=[];large=0
for k in range(530):
 n=R.randrange(8,15);U=list(range(1,n+1));a=U[:];R.shuffle(a);idx={x:i+1 for i,x in enumerate(a)}
 V=[(R.randrange(101),R.randrange(50001),R.randrange(1,10001),1)for _ in U]
 S=[[R.randrange(101)for _ in U]for _ in U];risk=[[R.randrange(1001)/1000 for _ in U]for _ in U]
 E=[(u,v)for u in U for v in U if idx[u]<idx[v]and R.random()<.042]
 W=[(1,n)if k%4 else (R.randint(1,idx[x]),R.randint(idx[x],n))for x in U]
 f=p/'last.in';z=mk(f,n,113,10**15,V,S,risk,E,W);base=z.judge(word(a).encode());B=base['cost']+k%3
 z=mk(f,n,113,B,V,S,risk,E,W);base=z.judge(word(a).encode());assert base['valid'];off=k%2;mode=k%3
 cmd=f.read_text()+word(a)+f'\n{off} {mode}\n'
 y=subprocess.run(['bin/feebook-replay'],input=cmd,text=True,timeout=5,capture_output=True,check=True).stdout.splitlines()
 stats['tries']+=1
 if y==['0']:continue
 assert y[0]=='1'and len(y)==8,(k,y)
 stats['shapes']+=1
 values=[]
 for t in range(1,7):
    if y[t]=='0':values.append(None);continue
    v=z.judge(y[t].encode());assert v['valid'];values.append(v)
 left=max((v['score']for v in values[:3]if v),default=-100)
 right=max((v['score']for v in values[3:]if v),default=-100)
 stats['old']+=left>=0;stats['new']+=right>=0
 stats['gained']+=left<0<=right;stats['lost']+=right<0<=left
 stats['strictly_better']+=left>=0 and right>left+1.e-9
 stats['strictly_worse']+=right>=0 and left>right+1.e-9
 if left<0<=right:
    assign=[i-1 for i in map(int,y[-1].split())];m=len(assign)
    pairs=[(a[off+2*j],a[off+2*x+1])for j,x in enumerate(assign)]
    best=-100
    for tau in permutations(pairs):
       w=a[:off]+[i for pair in tau for i in pair]+a[off+2*m:]
       score=z.judge(word(w).encode())
       if score['valid']:best=max(best,score['score'])
    assert best>=right-1.e-9
    stats['best_witnesses']+=abs(right-best)<1.e-9
    stats['best_exactB']+=any(v and v['cost']==B and abs(v['score']-right)<1.e-9 for v in values[3:])
    if len(ex)<5:
       stem='rescued-'+str(k);(p/(stem+'.in')).write_bytes(f.read_bytes());(p/(stem+'.root')).write_text(word(a)+f'\n{off} {mode}\n')
       ex.append(dict(index=k,fixture=stem,root=base['score'],new=right,best=best,B=B,outputs=values))
z=dict(counts=stats,examples=ex)
(p/'summary.json').write_text(json.dumps(z,indent=2)+'\n');print(json.dumps(z))
