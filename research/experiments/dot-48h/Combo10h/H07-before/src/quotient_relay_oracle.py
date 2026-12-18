"""Independently enumerate exact relative-cycle walks using 3 owned synthetic parents."""
from pathlib import Path
import sys,itertools,random,subprocess,json,functools
sys.path.insert(0,'bench_evidence')
from judge import Instance
R=random.Random(48174886)
base=Path('evidence/quotient-relay-proof');base.mkdir(parents=True,exist_ok=True)
def word(x):return ' '.join(map(str,x))
def case(n):
 a=tuple(range(1,n+1));b=tuple(R.sample(a,n));c=tuple(R.sample(a,n))
 rank=[{x:i for i,x in enumerate(p,1)}for p in (a,b,c)]
 D=[(x,y)for x in a for y in a if all(k[x]<k[y]for k in rank)and R.random()<.35]
 G=[[R.randrange(101)for _ in a]for _ in a]
 Z=[[f'{R.randrange(101)/1000:.3f}'for _ in a]for _ in a]
 V=[(R.randrange(22),1,1,1)for _ in a]
 W=[(R.randint(1,min(k[x]for k in rank)),R.randint(max(k[x]for k in rank),n)) for x in a]
 B=n*(n+3)//2
 f=base/'last.in';f.write_text('\n'.join(map(word,[(n,1,B),*V,*G,*Z,(len(D),),*D,*W]))+'\n')
 return f,Instance(f),a,b,c
def children(a,b):
 pos={x:i for i,x in enumerate(a)};done=set();parts=[]
 for i in range(len(a)):
    z=[];j=i
    while j not in done:done.add(j);z.append(j);j=pos[b[j]]
    if len(z)>1:parts.append(z)
 for bits in itertools.product([False,True],repeat=len(parts)):
    w=list(a)
    for t,s in zip(bits,parts):
       if t:
          for j in s:w[j]=b[j]
    yield tuple(w)
def bests(I,a,b,c):
 @functools.cache
 def value(x):
    q=I.judge(word(x).encode());return q['score'] if q['valid']else -1.
 ap,bp,cp=map(value,(a,b,c));assert min(ap,bp,cp)>=0
 start=max(ap,bp,cp);ab=[]
 for z in children(a,b):
    v=value(z)
    if v>=0 and z not in (a,b):ab.append((z,v))
 allpairs=max([start]+[value(z) for x,y in ((a,b),(a,c),(b,c))for z in children(x,y)])
 upper=nonlow=allpairs;example=None;buckets={}
 for h,v in ab:
    shape=sum(x!=y for x,y in zip(a,h));N=sum(x!=y for x,y in zip(a,b));k=min(4,shape*5//(N+1))
    if k not in buckets or v>buckets[k][1]:buckets[k]=(h,v)
    stage=max([start,v]+[value(z)for z in children(h,c)])
    if v>=max(ap,bp)-1e-13:nonlow=max(nonlow,stage)
    if stage>upper+1e-13:upper=stage;example=(h,v)
 best=max([start]+[max([v]+[value(z)for z in children(h,c)]) for h,v in ab])
 limited=max([start]+[max([v]+[value(z)for z in children(h,c)]) for h,v in buckets.values()])
 selective=max([start]+[max([v]+[value(z)for z in children(h,c)]) for h,v in sorted(ab,key=lambda q:-q[1])[:1]])
 return dict(parentScores=(ap,bp,cp),bestDirectPair=allpairs,afterAllRelay=best,afterAllIncludingDirect=upper,onlyHighIntermediates=nonlow,limited=limited,bestOnly=selective,example=example)
def invoke(f,I,a,b,c,mode):
 q=subprocess.run(['bin/quotientrelay-replay'],input=f.read_text()+word(a)+'\n'+word(b)+'\n'+word(c)+'\n'+str(mode)+'\n',text=True,capture_output=True,check=True,timeout=8)
 h=I.judge(q.stdout.encode());assert h['valid']
 return h,q.stderr.strip()
run=[];witness=None
for i in range(420):
 f,I,a,b,c=case(R.randrange(8,16));d=bests(I,a,b,c)
 q,s=invoke(f,I,a,b,c,3)
 assert abs(q['score']-d['afterAllRelay'])<1e-9,(i,d,q,s)
 d['proofCPU']=s;run.append(d)
 if not witness and d['limited']>max(d['bestDirectPair'],d['onlyHighIntermediates'],d['bestOnly'])+1e-8:
    k,klog=invoke(f,I,a,b,c,0);h,hlog=invoke(f,I,a,b,c,2)
    if abs(k['score']-d['limited'])<1e-9 and k['score']>h['score']+1e-8:
       f2=base/'relay-only.in';f2.write_bytes(f.read_bytes())
       (base/'relay-only.parents').write_text(word(a)+'\n'+word(b)+'\n'+word(c)+'\n')
       witness=dict(analysis=d,actual=k,trace=klog,bestOnly=h,bestOnlyTrace=hlog)
assert witness is not None
stats={'n':len(run),'strict_gain_vs_all_pairs':sum(d['afterAllRelay']>d['bestDirectPair']+1e-9 for d in run),
       'requires_lower_than_best_original_ab':sum(d['afterAllRelay']>d['onlyHighIntermediates']+1e-9 for d in run),
       'five_distance_bins_gain':sum(d['limited']>d['bestDirectPair']+1e-9 for d in run),
       'witness':witness}
(base/'summary.json').write_text(json.dumps(stats,indent=2)+'\n')
(base/'cases.jsonl').write_text('\n'.join(map(json.dumps,run))+'\n')
print(json.dumps(stats),flush=True)
