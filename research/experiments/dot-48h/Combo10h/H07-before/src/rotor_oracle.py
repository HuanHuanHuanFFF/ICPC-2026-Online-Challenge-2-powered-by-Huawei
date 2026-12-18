from pathlib import Path
from itertools import product
import json,random,subprocess,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
p=Path('evidence/rotor-proof');p.mkdir(exist_ok=True)
rr=random.Random(84910971548)
def word(w):return ' '.join(map(str,w))
def mk(f,n,B,V,S,R,W,arcs):
 f.write_text('\n'.join(map(word,[(n,100,B)]+V+S+R+[(len(arcs),)]+arcs+W))+'\n')
 return Instance(f)
def test(f,a,tapes,mode=0):
 inp=f.read_text()+word(a)+f'\n{len(tapes)} '+word(tapes)+f' {mode} 400\n'
 q=subprocess.run(['bin/rotor-replay'],input=inp,text=True,capture_output=True,check=True,timeout=6)
 return q.stdout.encode(),q.stderr.strip()
rows=[];tests=eligible=wins=0
for j in range(200):
 n=rr.randrange(7,20);U=list(range(1,n+1));a=U[:];rr.shuffle(a);idx={x:i for i,x in enumerate(a,1)}
 V=[(rr.randrange(101),rr.randrange(50001),rr.randrange(1,10001),1)for i in U]
 S=[[rr.randrange(101)for _ in U]for _ in U];R=[[rr.randrange(1001)/1000 for _ in U]for _ in U]
 W=[(1,n)if j%5==0 else (rr.randint(1,idx[x]),rr.randint(idx[x],n))for x in U]
 E=[(x,y)for x in U for y in U if idx[x]<idx[y]and rr.random()<.10]
 f=p/'last-tiny.in';u=mk(f,n,10**15,V,S,R,W,E);b0=u.judge(word(a).encode());B=b0['cost'] if j&1 else 10**15
 u=mk(f,n,B,V,S,R,W,E); b=u.judge(word(a).encode());assert b['valid']; opt=b['score']
 tapes=[]
 for i in range(1,n,2):
    x,y=a[i-1:i+1];wx,wy=W[x-1],W[y-1]
    if i+1<=wx[1] and i>=wy[0] and (x,y)not in E:tapes.append(i)
 for w in product(range(2),repeat=len(tapes)):
    z=a[:]
    for i,changed in zip(tapes,w):
       if changed:z[i-1],z[i]=z[i],z[i-1]
    q=u.judge(word(z).encode());tests+=1
    if q['valid']:eligible+=1;opt=max(opt,q['score'])
 if tapes:
    out,trace=test(f,a,tapes);z=u.judge(out)
    assert z['valid']and abs(z['score']-opt)<1.e-9,(n,j,z,opt,a,tapes,trace)
    rows.append((j,n,len(tapes),b['score'],z['score'],trace));wins+=z['score']>b['score']+1.e-9
n=120;U=list(range(1,n+1));a=U;rev=[x for i in range(n//2)for x in [2*i+2,2*i+1]]
traces=(set(zip(a,a[1:])),set(zip(rev,rev[1:])))
S=[[100 if (x,y) in traces[1] else 80 if (x,y) in traces[0] else 3 for y in U]for x in U];R=[[0]*n for _ in U]
W=[(2*(i//2)+1,2*(i//2)+2)for i in range(n)]
f=p/'full-band.in';u=mk(f,n,100*n+n*(n+1)//2,[(1,1,1,1)]*n,S,R,W,[])
base=u.judge(word(a).encode());flips=[]
for i in range(0,n,2):
    c=a[:];c[i],c[i+1]=c[i+1],c[i];flips.append(u.judge(word(c).encode())['score']-base['score'])
actual={}
for mode in range(3):
    out,trace=test(f,a,[],mode);actual[mode]=dict(out=u.judge(out),trace=trace)
goal=u.judge(word(rev).encode())
assert max(flips)<0, max(flips)
assert abs(max(x['out']['score']for x in actual.values())-goal['score'])<1.e-9
z=dict(tiny=dict(checked=len(rows),physical=tests,valid=eligible,beats= wins),all_flip=dict(start=base,target=goal,worst_first=max(flips),full=actual))
(p/'cases.jsonl').write_text('\n'.join(map(json.dumps,rows))+'\n');(p/'result.json').write_text(json.dumps(z,indent=2)+'\n');print(json.dumps(z))
