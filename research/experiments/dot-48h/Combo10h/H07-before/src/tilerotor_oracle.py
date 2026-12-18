from itertools import permutations,product
from pathlib import Path
import json,random,subprocess,sys
sys.path.insert(0,'bench_evidence');from judge import Instance
p=Path('evidence/tilerotor-proof');p.mkdir(exist_ok=True)
R=random.Random(1017491817)
def word(a):return ' '.join(map(str,a))
def render(f,n,B,V,S,R,W,D):
 f.write_text('\n'.join(map(word,[(n,119,B)]+V+S+R+[(len(D),)]+D+W))+'\n')
 return Instance(f)
def call(f,a,t,mode):
 inp=f.read_text()+word(a)+f'\n{mode} 400 {len(t)} '+word(u for v in t for u in v)+'\n'
 q=subprocess.run(['bin/tilerotor-replay'],input=inp,text=True,capture_output=True,check=True,timeout=7)
 return q.stdout.encode(),q.stderr.strip()
rows=[];total=legal=wins=0
for i in range(220):
 n=R.randrange(7,18);U=list(range(1,n+1));a=U[:];R.shuffle(a);idx={x:j for j,x in enumerate(a,1)}
 V=[(R.randrange(101),R.randrange(50001),R.randrange(1,10001),R.randrange(1,10001))for x in U]
 S=[[R.randrange(101)for _ in U]for _ in U];risk=[[R.randrange(1001)/1000 for _ in U]for _ in U]
 W=[(1,n)if i%3==0 else(R.randint(1,idx[x]),R.randint(idx[x],n))for x in U]
 D=[(x,y)for x in U for y in U if idx[x]<idx[y]and R.random()<.09]
 f=p/'last.in';q=render(f,n,10**15,V,S,risk,W,D);old=q.judge(word(a).encode())
 B=old['cost'] if i&1 else 10**15;q=render(f,n,B,V,S,risk,W,D);old=q.judge(word(a).encode())
 vars=[];pos=[]
 for j in range(1,n,3):
    m=min(n-j+1,R.randint(2,3));c=a[j-1:j-1+m];choices=[]
    for b in permutations(c):
       r=idx|{x:j+k for k,x in enumerate(b)}
       if all(W[x-1][0]<=r[x]<=W[x-1][1] for x in c) and all(r[x]<r[y]for x,y in D):choices.append(b)
    if len(choices)>1:vars.append(choices);pos.append((j,m))
 if not pos:continue
 top=old['score']
 for option in product(*vars):
    y=a[:]
    for (j,m),b in zip(pos,option):y[j-1:j-1+m]=b
    z=q.judge(word(y).encode());total+=1
    if z['valid']:top=max(top,z['score']);legal+=1
 out,trace=call(f,a,pos,0);z=q.judge(out);assert z['valid']and abs(z['score']-top)<1.e-9,(i,top,z,trace)
 wins+=z['score']>old['score']+1.e-9;rows.append(dict(i=i,n=n,tiles=pos,base=old,opt=z,trace=trace))
n=90;A=list(range(1,n+1));V=[(1,1,1,1)]*n;D=[];x=[(i,3)for i in range(1,n,3)]
hard=[(j,j+2) for j,w in x for k in range(3)]
T=[a for k in range(0,n,3)for a in (k+2,k+3,k+1)]
pres=set(zip(A,A[1:]));true=set(zip(T,T[1:]))
S=[[100 if (u,v)in true or((u,v)in pres and (u+2)//3==(v+2)//3)else 40 if (u,v)in pres else 1 for v in A]for u in A]
f=p/'triad-cooperation.in';Q=render(f,n,119*n+n*(n+1)//2,V,S,[[0]*n for a in A],hard,D)
old=Q.judge(word(A).encode());oracle=Q.judge(word(T).encode());slow=[]
for j,m in x:
    a=A[j-1:j+2]
    for b in permutations(a):
       if tuple(a)==b:continue
       z=A[:];z[j-1:j+2]=b;score=Q.judge(word(z).encode());assert score['valid']
       slow.append(score['score']-old['score'])
assert max(slow)<0
r={}
for mode in range(3):
 out,trace=call(f,A,[],mode);s=Q.judge(out);assert s['valid'];r[mode]=dict(out=s,trace=trace)
assert max(v['out']['score']for v in r.values())==oracle['score']
z=dict(tiny=dict(domains=len(rows),words=total,legal=legal,gains=wins),triad=dict(old=old,target=oracle,best_solo=max(slow),number_solo=len(slow),actual=r))
(p/'summary.json').write_text(json.dumps(z,indent=2)+'\n');(p/'tiny.jsonl').write_text('\n'.join(map(json.dumps,rows))+'\n');print(json.dumps(z))
