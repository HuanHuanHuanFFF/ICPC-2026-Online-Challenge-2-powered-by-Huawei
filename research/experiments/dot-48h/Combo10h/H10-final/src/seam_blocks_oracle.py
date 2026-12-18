"""Multi-scale compensation oracle: actual physical fee and boundary rewrites, including hard budget."""
from pathlib import Path
import hashlib,itertools,json,random,subprocess,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/seam-blocks-proof');D.mkdir(exist_ok=True,parents=True)
R=random.Random(771128242453)
word=lambda v:' '.join(map(str,v))
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def price(a,V):
    z=1;c=0
    for x in a:
       _,o,p,q=V[x-1];c+=z*p+o*q;z+=o
    return c
def put(f,n,B,V,G,Ri,A,W):
    f.write_text('\n'.join(map(word,[(n,1,B),*V,*G,*Ri,(len(A),),*A,*W]))+'\n')
    return Instance(f)
def apply(a,i,j,k):
    o=a[:];o[i-1:i+k-1],o[j-1:j+k-1]=a[j-1:j+k-1],a[i-1:i+k-1]
    return o
ops=ci=gi=ri=0
for num in range(100):
 n=R.randrange(12,32);a=list(range(1,n+1))
 V=[(R.randrange(101),R.randrange(50001),R.randrange(1,10001),R.randrange(1,10001))for _ in a]
 G=[[R.randrange(101)for _ in a]for _ in a];Ri=[[f'{R.randrange(1001)/1000:.3f}'for _ in a]for _ in a]
 f=D/'last.in';I=put(f,n,10**15,V,G,Ri,[],[(1,n)]*n)
 def eval(u):
    r=I.judge(word(u).encode());assert r['valid']
    return r['cost'],r['quality_milli'],r['risk_milli']
 X=eval(a);seq=[];truth=[]
 for j in range(180):
    k=R.randrange(1,5);l=R.randrange(1,5)
    starts=sorted(R.sample(range(1,n+1),4));R.shuffle(starts)
    i,p=sorted(starts[:2]);q,r=sorted(starts[2:])
    if p-i<=k or r-q<=l or max(p+k,r+l)>n+1:continue
    if any(u<v+l and v<u+k for u in (i,p)for v in(q,r)):continue
    y=apply(a,i,p,k);z=apply(a,q,r,l);w=apply(y,q,r,l)
    b,c,t=eval(y),eval(z),eval(w)
    v=[x+y-p-q for x,y,p,q in zip(t,X,b,c)]
    ci+=v[0]!=0;gi+=v[1]!=0;ri+=v[2]!=0
    truth.append(tuple(x-y for x,y in zip(t,X)));seq.append((i,p,k,q,r,l))
 raw=str(len(seq))+'\n'+'\n'.join(map(word,seq))+'\n'
 z=subprocess.run(['bin/seamblocks-audit'],input=f.read_bytes()+raw.encode(),capture_output=True,check=True,timeout=3)
 got=[tuple(map(int,r.split()))for r in z.stdout.decode().splitlines()]
 assert got==truth,(num,got[:3],truth[:3]);ops+=len(seq)
def run(f,I,a):
 z=subprocess.run(['bin/seamblocks-replay'],input=f.read_bytes()+(word(a)+'\n').encode(),capture_output=True,check=True,timeout=3)
 q=I.judge(z.stdout);assert q['valid']
 return q,list(map(int,z.stdout.split())),z.stderr.decode().split()
pressure=[]
for hard in (False,True):
 n=178;i,p,k,q,r,l=25,103,7,32,142,13
 ids=list(range(1,n+1));s=apply(ids,i,p,k);t=apply(ids,q,r,l);u=apply(s,q,r,l)
 V=[(2,100,1,1000)for x in ids]
 if hard:V[p-1]=(2,210,1,1000);V[r-1]=(2,22,1,1000)
 C=price(ids,V);assert price(u,V)==C
 pos={x:j for j,x in enumerate(u,1)}
 W=[(min(i,pos[i]),max(i,pos[i]))for i in ids] if hard else [(1,n)]*n
 A=[(j,j+1)for a,b in ((i,i+k),(p,p+k),(q,q+l),(r,r+l))for j in range(a,b-1)]
 E=[[0]*n for _ in ids];RR=[[0]*n for _ in ids]
 for j,v in itertools.chain(zip(ids,ids[1:]),zip(u,u[1:])):E[j-1][v-1]=70
 E[p+k-2][r-1]=100
 f=D/('hard-large-block.in'if hard else 'loose-large-block.in')
 I=put(f,n,C if hard else 10**12,V,E,RR,A,W)
 base,a,b,target=[I.judge(word(x).encode())for x in [ids,s,t,u]]
 assert base['valid']and target['valid']and b['valid']and b['score']<base['score']<target['score'],(hard,base,a,b,target)
 if hard:assert not a['valid']
 else:assert a['valid']and a['score']<base['score']
 got,path,m=run(f,I,ids)
 assert path==u and int(m[6])>=13,(hard,m,got,path)
 pressure.append(dict(hard=hard,input_sha256=sha(f),root=base['score'],single_old=[a['score']if a['valid']else None,b['score']],
                target=target['score'],actual=got['score'],n=n,trace=m,changed=len([x for x,y in zip(ids,path)if x!=y])))
ordinary=[]
for row in map(json.loads,Path('bench_evidence/shadow-early/roots.jsonl').read_text().splitlines()):
 f=Path('bench_evidence/post-H07/inputs')/row['case']['file'];assert sha(f)==row['case']['sha256']
 I=Instance(f);a=list(map(int,row['roots'][0]['order'].split()));base=I.judge(word(a).encode())
 q,v,m=run(f,I,a);assert q['score']+1e-11>=base['score']
 ordinary.append(dict(case=f.name,phase=row['seconds'],gain=q['score']-base['score'],changed=sum(x!=y for x,y in zip(a,v)),trace=m))
j=dict(micro_sets=100,raw_joint_edits=ops,cost_nonadditive=ci,quality_nonadditive=gi,risk_nonadditive=ri,
       pressure=pressure,ordinary_positive=sum(q['gain']>1e-12 for q in ordinary),ordinary=ordinary)
(D/'summary.json').write_text(json.dumps(j,indent=2)+'\n');print(json.dumps({k:v for k,v in j.items()if k!='ordinary'}),flush=True)
