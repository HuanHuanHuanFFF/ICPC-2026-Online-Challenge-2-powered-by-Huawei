from pathlib import Path
from itertools import product
import json,random,subprocess,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
p=Path('evidence/swivel-proof');p.mkdir(exist_ok=True)
R=random.Random(3047968147)
def word(v):return ' '.join(map(str,v))
def make(f,n,B,V,S,R,W,arcs):
 f.write_text('\n'.join(map(word,[(n,121,B)]+V+S+R+[(len(arcs),)]+arcs+W))+'\n')
 return Instance(f)
def call(f,a,off,rot):
 x=subprocess.run(['bin/swivel-replay'],input=f.read_text()+word(a)+f'\n{off} 1 100 '+word(rot)+'\n',capture_output=True,text=True,check=True,timeout=8)
 ok,order=x.stdout.splitlines()
 return int(ok),order.encode(),x.stderr.strip()
rows=[];count=legal=win=no=need=0
for k in range(260):
 n=R.randrange(8,19);U=list(range(1,n+1));a=U[:];R.shuffle(a);pri={x:j for j,x in enumerate(a,1)}
 w=[(1,n)if k%4==0 else (R.randint(1,pri[x]),R.randint(pri[x],n))for x in U]
 arc=[(x,y)for x in U for y in U if pri[x]<pri[y]and R.random()<.08]
 V=[(R.randrange(101),R.randrange(50001),R.randrange(1,10001),R.randrange(1,10001))for _ in U]
 S=[[R.randrange(101)for _ in U]for _ in U];risk=[[R.randrange(1001)/1000 for _ in U]for _ in U]
 f=p/'last.in';q=make(f,n,10**15,V,S,risk,w,arc);old=q.judge(word(a).encode());B=old['cost'] if k&1 else 10**15
 q=make(f,n,B,V,S,risk,w,arc);old=q.judge(word(a).encode());off=k%2;m=(n-off)//2
 t=sorted(R.sample(range(m+1),4));l,b,c,d=t
 if k%3==0:c=b
 rot=[l,b,c,d]
 G=[a[off+2*i:off+2*i+2]for i in range(m)]
 order=G[c:d]+G[b:c]+G[l:b]
 best=None;has_plain=False
 for fli in product(range(2),repeat=len(order)):
    z=a[:];sub=[j for v,o in zip(order,fli)for j in (v[::-1]if o else v)];z[off+2*l:off+2*d]=sub
    e=q.judge(word(z).encode());count+=1
    if e['valid']:
       legal+=1;has_plain|=not any(fli)
       best=e['score']if best is None else max(best,e['score'])
 ok,out,trace=call(f,a,off,rot);end=q.judge(out)
 assert end['valid']and bool(ok)==(best is not None),(k,best,end,rot,off,trace)
 if best is None:no+=1
 else:
    assert abs(end['score']-best)<1.e-9,(k,best,end,rot,off,trace)
    win+=best>old['score']+1.e-9;need+=not has_plain
 rows.append(dict(k=k,n=n,q=rot,base=old,output=end,exists=ok,trace=trace))
n=6;a=list(range(1,n+1));y=[4,3,2,1,5,6];w=[(1,4),(2,3),(2,3),(1,4),(5,5),(6,6)];B=121*n+n*(n+1)//2
old=set(zip(a,a[1:]));strong=set(zip(y,y[1:]));f=p/'only-joint.in'
q=make(f,n,B,[(1,1,1,1)]*n,[[100 if (x,z)in strong else 38 if(x,z)in old else 1 for z in a]for x in a],[[0]*n for x in a],w,[])
ok,out,trace=call(f,a,0,[0,1,1,2]);forced=q.judge(out)
assert ok and forced['valid']and forced==q.judge(word(y).encode())
plain=q.judge(b'3 4 1 2 5 6');flipA=q.judge(b'2 1 3 4 5 6');flipB=q.judge(b'1 2 4 3 5 6')
assert all(not s['valid']for s in (plain,flipA,flipB))
t=dict(tiny=dict(scopes=len(rows),orders=count,legal=legal,no_shape=no,need_orientation=need,improved=win),only_joint=dict(root=q.judge(word(a).encode()),answer=forced,swap_without_flip=plain,flip_without_swap=[flipA,flipB],trace=trace))
(p/'summary.json').write_text(json.dumps(t,indent=2)+'\n');(p/'details.jsonl').write_text('\n'.join(map(json.dumps,rows))+'\n')
print(json.dumps(t))
