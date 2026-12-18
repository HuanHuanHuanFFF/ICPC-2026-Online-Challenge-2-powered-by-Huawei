"""Separately verify the monotone rank-layer ideal chain and exercise real complete decoding."""
from pathlib import Path
from statistics import mean
import json,sys,subprocess,hashlib,random
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/companion-ideals-proof');D.mkdir(exist_ok=True,parents=True)
R=random.Random(239527182)
word=lambda x:' '.join(map(str,x))
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def raw(f,n,B,V,G,Ri,arcs,W):
 f.write_text('\n'.join(map(word,[(n,1,B),*V,*G,*Ri,(len(arcs),),*arcs,*W]))+'\n')
 return Instance(f)
aged=stages=0
for seed in range(280):
    n=R.randrange(7,46);ids=list(range(1,n+1));A=ids.copy();R.shuffle(A)
    arcs=[(x,y)for i,x in enumerate(A)for y in A[i+1:]if R.random()<.16]
    pres={x:{u for u,y in arcs if y==x}for x in ids}
    B=[]
    for _ in ids:
       p=set(B);live=[x for x in ids if x not in p and pres[x]<=p]
       assert live;B.append(R.choice(live))
    values={x:(R.randrange(1,50),R.randrange(1,80))for x in ids}
    for t in range(1,n):
        S,T=set(A[:t]),set(B[:t])
        add=[x for x in B[:t]if x not in S]
        sub=[x for x in A[:t][::-1]if x not in T]
        assert len(add)==len(sub)
        for k in range(len(add)+1):
            p=(S-set(sub[:k]))|set(add[:k]);stages+=1
            assert len(p)==t and all((b not in p or a in p)for a,b in arcs)
            C=sum(values[a][0]*values[b][1]for a in p for b in set(ids)-p)
            assert C==sum(values[a][0]for a in p)*sum(values[b][1]for b in set(ids)-p)
        if add:aged+=1
def run(f,I,a,b):
    data=f.read_bytes()+(word(a)+'\n'+word(b)+'\n').encode()
    z=subprocess.run(['bin/companionideals-final-replay'],input=data,capture_output=True,check=True,timeout=5)
    q=I.judge(z.stdout);assert q['valid'],(f,z.stderr,q)
    ss=z.stderr.decode().strip().split()[1:]
    return q,list(map(int,z.stdout.split())),ss
ordinary=[]
for row in map(json.loads,Path('bench_evidence/shadow-early/roots.jsonl').read_text().splitlines()):
 f=Path('bench_evidence/post-H07/inputs')/row['case']['file'];assert sha(f)==row['case']['sha256']
 a,b=[list(map(int,r['order'].split()))for r in row['roots']]
 I=Instance(f);qa,qb=[I.judge(word(z).encode())for z in [a,b]]
 q,s,m=run(f,I,a,b);t=int(m[4])
 ordinary.append(dict(name=f.name,time=row['seconds'],trace=m,root=qa['score'],scout=qb['score'],actual=q['score'],
     improvement=q['score']-qa['score'],changed_prefix=bool(t)and set(s[:t])!=set(a[:t]),
     novel_between_parents=bool(t)and set(s[:t]) not in (set(a[:t]),set(b[:t])),
     root_words_sha=[hashlib.sha256(word(z).encode()).hexdigest()for z in [a,b]]))
witness=[]
for typ in ('different-scout','four-task-packet','interior-prefix'):
 n=72;ids=list(range(1,n+1));target=ids.copy();W=[(1,n)]*n;W[35]=(36,36)
 Y=[25,26]if typ!='four-task-packet'else [22,23,24,25]
 X=[51,52]if typ!='four-task-packet'else [50,51,52,53]
 for x,y in zip(X,Y):target[x-1],target[y-1]=target[y-1],target[x-1]
 hint=target.copy()
 if typ=='interior-prefix':
    moved=hint.pop(62);p=hint.pop(17);hint.insert(32,moved);hint.insert(62,p)
    # Restore identical fixed needle placement; both insertions/removals above it net 0.
 else:hint[3],hint[8]=hint[8],hint[3];hint[63],hint[68]=hint[68],hint[63]
 V=[(4,2*x%37,1+x%13,1)for x in ids]
 arcs=list(zip(X,X[1:]))+list(zip(Y,Y[1:]))
 G=[[0]*n for _ in ids];Ri=[[0]*n for _ in ids]
 for x,y in zip(ids,ids[1:]):G[x-1][y-1]=25
 for x,y in zip(target,target[1:]):G[x-1][y-1]=100
 f=D/(typ+'.in');I=raw(f,n,10**12,V,G,Ri,arcs,W)
 aa,bb,opt=[I.judge(word(z).encode())for z in (ids,hint,target)];assert all(q['valid']for q in (aa,bb,opt))
 q,s,m=run(f,I,ids,hint);t=int(m[4])
 witness.append(dict(name=typ,source_sha256=sha(f),root=aa['score'],scout=bb['score'],target=opt['score'],got=q['score'],matched=s==target,
      distinct_from_both=bool(t)and set(s[:t]) not in (set(ids[:t]),set(hint[:t])),
      trace=m))
a=dict(independent_graphs=280,lawful_interpolation_steps=stages,nontrivial_cuts=aged,
       ordinary_complete=sum(int(z['trace'][0])for z in ordinary),ordinary_direct=sum(x['improvement']>1e-12 for x in ordinary),
       ordinary_novel=sum(x['novel_between_parents']for x in ordinary),
       ordinary_delta=mean(x['improvement']for x in ordinary),ordinary=ordinary,wide=witness)
(D/'summary.json').write_text(json.dumps(a,indent=2)+'\n')
print(json.dumps({k:v for k,v in a.items()if k!='ordinary'},indent=2),flush=True)
