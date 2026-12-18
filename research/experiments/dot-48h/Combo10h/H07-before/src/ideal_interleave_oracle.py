"""Independent checks of two-chain prefix membership decoding; no claim of nonlinear exactness."""
from pathlib import Path
import subprocess,itertools,sys,json,random
sys.path.insert(0,'bench_evidence')
from judge import Instance
d=Path('evidence/ideal-interleave-proof');d.mkdir(parents=True,exist_ok=True)
R=random.Random(3617982222)
def word(q):return ' '.join(map(str,q))
def interleave(a,b):
 for at in itertools.combinations(range(len(a)+len(b)),len(a)):
    s=set(at);A=iter(a);B=iter(b)
    yield [next(A)if i in s else next(B)for i in range(len(a)+len(b))]
def write(n,v,D,W,g,r,B,name):
 f=d/(name+'.in');f.write_text('\n'.join(map(word,[(n,1,B),*v,*g,*r,(len(D),),*D,*W]))+'\n')
 return f,Instance(f)
def cost(v,z):
 a=1;b=0
 for x in z:
    _,o,p,q=v[x-1];b+=a*p+o*q;a+=o
 return b
def run(f,I,a,A):
 x=subprocess.run(['bin/idealinterleave-replay'],input=f.read_text()+word(a)+'\n'+str(len(A))+'\n'+word(sorted(A))+'\n',text=True,capture_output=True,timeout=7,check=True)
 q=list(map(int,x.stdout.split()));j=I.judge(x.stdout.encode());assert j['valid'],x
 return q,j,x.stderr.strip()
def test(t):
 n=R.randrange(7,15);a=list(range(1,n+1));R.shuffle(a);p=R.randint(2,n-2);old=set(a[:p]);z=R.randint(1,min(p,n-p,4))
 A=(old-set(R.sample(a[:p],z)))|set(R.sample(a[p:],z));assert A!=old and len(A)==p
 u=[x for x in a[:p]if x in A];v=[x for x in a[p:]if x in A]
 c=[x for x in a[p:]if x not in A];e=[x for x in a[:p]if x not in A]
 L=list(interleave(u,v));U=list(interleave(c,e));b=R.choice(L)+R.choice(U)
 aa={x:i for i,x in enumerate(a,1)};bb={x:i for i,x in enumerate(b,1)}
 w=[(R.randint(1,min(aa[x],bb[x])),R.randint(max(aa[x],bb[x]),n))for x in range(1,n+1)]
 D=[(x,y)for x in a for y in a if aa[x]<aa[y]and bb[x]<bb[y]and R.random()<.23]
 v=[(R.randrange(101),R.randrange(50001),R.randint(1,10000),R.randint(1,10000))for _ in a]
 g=[[R.randrange(101)for _ in a]for _ in a];r=[[f'{R.randrange(1001)/1000:.3f}'for _ in a]for _ in a]
 B=max(cost(v,a),cost(v,b))if t%2 else cost(v,a)
 f,I=write(n,v,D,w,g,r,B,'last')
 outcomes=[I.judge(word(x+y).encode())for x,y in itertools.product(L,U)]
 valid=[q['score']for q in outcomes if q['valid']];q,st,trace=run(f,I,a,A)
 found=set(q[:p])==A
 assert found==bool(valid),(t,n,p,A,st,trace,valid)
 if found:assert st['score']<=max(valid)+1e-12
 return dict(i=t,n=n,checked=len(outcomes),legal=len(valid),found=found,attained=found and abs(st['score']-max(valid))<1e-9,trace=trace)
rows=[test(t)for t in range(240)]
n=160;p=80;a=list(range(1,n+1));x=list(range(1,61));y=list(range(111,131))
A=set(x+y);goal=[t for pair in zip(x[:20],y)for t in pair]+x[20:]+[t for t in a if t not in A]
bb={x:i for i,x in enumerate(goal,1)}
W=[(min(x,bb[x]),max(x,bb[x]))for x in a]
v=[(1,1,1,1)]*n;D=[];edge=set(zip(goal,goal[1:]))
G=[[100 if (x,y)in edge else 1 for y in a]for x in a]
f,I=write(n,v,D,W,G,[[0]*n for _ in a],n*(n+3)//2,'twochain-hard-window')
q,x,trace=run(f,I,a,A);best=I.judge(word(goal).encode());assert q==goal and x==best,(x,best,trace)
summary=dict(tiny=dict(cases=len(rows),examined=sum(x['checked']for x in rows),legal=sum(x['legal']for x in rows),realizable=sum(x['found']for x in rows),also_true_optimum=sum(x['attained']for x in rows)),
             wide=dict(n=n,root=I.judge(word(a).encode()),passive=I.judge(word([x for x in a if x in A]+[x for x in a if x not in A]).encode()),actual=x,trace=trace))
(d/'summary.json').write_text(json.dumps(summary,indent=2)+'\n')
(d/'small.jsonl').write_text('\n'.join(map(json.dumps,rows))+'\n')
print(json.dumps(summary),flush=True)
