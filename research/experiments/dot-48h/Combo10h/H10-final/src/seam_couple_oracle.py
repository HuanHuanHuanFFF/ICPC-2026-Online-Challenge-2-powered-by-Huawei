"""Independently verify bilinear true fees and non-additive shared seams, plus missed joint moves."""
from pathlib import Path
import hashlib,itertools,json,random,subprocess,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/seam-couple-proof');D.mkdir(exist_ok=True,parents=True)
R=random.Random(8813009813)
word=lambda v:' '.join(map(str,v))
def hash(f):return hashlib.sha256(f.read_bytes()).hexdigest()
def put(f,n,B,V,G,Ri,A,W):
 f.write_text('\n'.join(map(word,[(n,1,B),*V,*G,*Ri,(len(A),),*A,*W]))+'\n');return Instance(f)
def cost(a,V):
 c=0;z=1
 for x in a:
    _,o,p,q=V[x-1];c+=o*q+z*p;z+=o
 return c
def run(f,I,a):
 p=subprocess.run(['bin/seamcouple-replay'],input=f.read_bytes()+(word(a)+'\n').encode(),
        capture_output=True,check=True,timeout=3)
 q=I.judge(p.stdout);assert q['valid']
 return q,list(map(int,p.stdout.split())),p.stderr.decode().split()
cases=checks=interact_C=interact_G=interact_R=0
for seed in range(113):
 n=R.randrange(7,17);ids=list(range(1,n+1))
 V=[(R.randrange(101),R.randrange(50001),R.randrange(1,10001),R.randrange(1,10001))for _ in ids]
 G=[[R.randrange(101)for _ in ids]for _ in ids]
 E=[[R.randrange(1001)for _ in ids]for _ in ids]
 f=D/'last.in';I=put(f,n,10**15,V,G,[[f'{v/1000:.3f}'for v in row]for row in E],[],[(1,n)]*n)
 def z(a):
    q=I.judge(word(a).encode());assert q['valid'];return (q['cost'],q['quality_milli'],q['risk_milli'])
 def switch(a,i,j):
    q=a[:];q[i-1],q[j-1]=q[j-1],q[i-1];return q
 origin=z(ids);rows=[];expected=[]
 for i in range(124):
    a,b,c,d=R.sample(ids,4);x,y=sorted((a,b));u,v=sorted((c,d))
    if y-x<2 or v-u<2:continue
    joint=switch(switch(ids,x,y),u,v)
    total=z(joint);first=z(switch(ids,x,y));last=z(switch(ids,u,v))
    expected.append(tuple(t-b for t,b in zip(total,origin)))
    cross=[t+b-f-l for t,b,f,l in zip(total,origin,first,last)]
    interact_C+=cross[0]!=0;interact_G+=cross[1]!=0;interact_R+=cross[2]!=0
    rows.append((x,y,u,v))
 cases+=1;checks+=len(rows)
 raw='\n'.join([str(len(rows))]+[word(x)for x in rows])+'\n'
 z=subprocess.run(['bin/seamcouple-audit'],input=f.read_bytes()+raw.encode(),capture_output=True,timeout=2,check=True)
 parsed=[tuple(map(int,l.split()))for l in z.stdout.decode().splitlines()]
 assert parsed==expected,(seed,parsed[:4],expected[:4])
pressure=[]
for hard in (False,True):
 n=96;i,j,k,l=22,77,23,85;ids=list(range(1,n+1))
 W=[(1,n)]*n if not hard else [(x,x)for x in ids]
 for a,b in ((i,j),(k,l)):W[a-1]=W[b-1]=(a,b)
 V=[(2,55,1,1000)for x in ids]
 if hard:
    for x,o in ((i,100),(j,162),(k,200),(l,145)):V[x-1]=(2,o,1,1000)
 def perform(p,q):
    a=ids.copy()
    if p:a[i-1],a[j-1]=a[j-1],a[i-1]
    if q:a[k-1],a[l-1]=a[l-1],a[k-1]
    return a
 base=cost(ids,V);t=perform(True,True);assert cost(t,V)==base
 G=[[0]*n for x in ids];RR=[[0]*n for _ in ids]
 for x,y in itertools.chain(zip(ids,ids[1:]),zip(t,t[1:])):G[x-1][y-1]=30
 G[j-1][l-1]=100
 f=D/('hard-coupled.in'if hard else 'loose-coupled.in')
 I=put(f,n,base if hard else 10**12,V,G,RR,[],W)
 a,b,c,d=[I.judge(word(perform(p,q)).encode())for p,q in itertools.product((False,True),repeat=2)]
 assert a['valid']and b['valid']and b['score']<a['score']<d['score'],(hard,a,b,c,d)
 if hard:assert not c['valid']
 else:assert c['valid']and c['score']<a['score']
 o,v,m=run(f,I,ids)
 assert v==t and o['cost']==base and m[1]=='1' and int(m[5])>=1,(hard,o,v,m)
 pressure.append(dict(case=f.name,input_sha256=hash(f),expected=d,found=o,
       single_scores=[b['score'],c['score']if c['valid']else None],root=a['score'],trace=m))
ordinary=[]
for row in map(json.loads,Path('bench_evidence/shadow-early/roots.jsonl').read_text().splitlines()):
 f=Path('bench_evidence/post-H07/inputs')/row['case']['file'];assert hash(f)==row['case']['sha256']
 I=Instance(f);a=list(map(int,row['roots'][0]['order'].split()));base=I.judge(word(a).encode())
 q,path,m=run(f,I,a);assert q['score']+1e-12>=base['score']
 ordinary.append(dict(case=f.name,phase=row['seconds'],base=base['score'],gained=q['score']-base['score'],trace=m))
j=dict(micro_sets=cases,verified_four_slot_moves=checks,cost_interactions=interact_C,quality_interactions=interact_G,risk_interactions=interact_R,
    pressure=pressure,ordinary_positive=sum(x['gained']>1e-12 for x in ordinary),ordinary=ordinary)
(D/'summary.json').write_text(json.dumps(j,indent=2)+'\n')
print(json.dumps({k:v for k,v in j.items()if k!='ordinary'}),flush=True)
