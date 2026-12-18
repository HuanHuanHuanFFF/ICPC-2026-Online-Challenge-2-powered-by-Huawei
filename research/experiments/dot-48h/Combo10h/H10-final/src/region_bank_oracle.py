"""External exhaustive tests of the regional true-score product and a blind unsupported optimum."""
from pathlib import Path
import itertools,json,math,random,subprocess,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
d=Path('evidence/region-bank-proof');d.mkdir(exist_ok=True,parents=True)
R=random.Random(62034756821)
word=lambda x:' '.join(map(str,x))
def cost(a,V):
    o=1;s=0
    for x in a:
       _,O,p,q=V[x-1];s+=o*p+O*q;o+=O
    return s
def datum(f,n,B,V,S,Ri,A,W):
    f.write_text('\n'.join(map(word,[(n,1,B),*V,*S,*Ri,(len(A),),*A,*W]))+'\n')
    return Instance(f)
def apply(a,ed):
    b=list(a)
    for x,y in ed:b[x-1]=y
    return b
def execute(f,I,A,group=None):
    payload=word(A)+'\n'+str(len(group or []))+'\n'
    if group:
       for alts in group:
          payload+=str(len(alts))+'\n'
          for v in alts:payload+=str(len(v))+' '+word(itertools.chain.from_iterable(v))+'\n'
    p=subprocess.run(['bin/regionbank-replay'],input=f.read_bytes()+payload.encode(),capture_output=True,
          check=True,timeout=6)
    q=I.judge(p.stdout)
    assert q['valid'],q
    meta=list(map(int,p.stderr.decode().split()[1:]));return q,meta,list(map(int,p.stdout.split()))
count=0;legal=0;logical=0;better=0;comp=0
for t in range(208):
    j=R.randrange(2,5);n=j*9+2;a=list(range(1,n+1))
    P=[[9*k+2,9*k+4,9*k+6]for k in range(j)]
    W=[(x,x)for x in a];arc=[]
    for Z in P:
       for x in Z:W[x-1]=(Z[0],Z[-1])
    for i,l in enumerate(P):
       for later in P[i+1:]:
          for x in l:
            for y in later:
               if R.random()<.35:arc.append((x,y))
    V=[(R.randrange(101),R.randrange(50001),R.randrange(1,10001),R.randrange(1,10001))for _ in a]
    B=cost(a,V)+(R.randrange(2*10**9)if t%3==0 else 0)
    S=[[R.randrange(101)for _ in a]for _ in a];rr=[[f'{R.randrange(1001)/1000:.3f}'for _ in a]for _ in a]
    f=d/'last.in';I=datum(f,n,B,V,S,rr,arc,W)
    old=I.judge(word(a).encode());assert old['valid']
    menu=[]
    for ps in P:
       oracle=list(itertools.permutations(ps))
       menu.append([list(zip(ps,p))for p in R.sample(oracle[1:],R.randrange(2,5))])
    _=[];safe=[]
    for q in menu:
       vals=[]
       for r in q:
          A=apply(a,r);vals.append(cost(A,V)-old['cost'])
       _.append([0,*vals]);safe.append([[],*q])
    vals=[]
    for kset in itertools.product(*(range(len(x))for x in safe)):
       b=apply(a,itertools.chain.from_iterable(x[k]for x,k in zip(safe,kset)))
       measured=cost(b,V);count+=1
       assert measured==old['cost']+sum(x[k]for x,k in zip(_,kset))
       jx=I.judge(word(b).encode())
       if jx['valid']:vals.append(jx['score']);legal+=1
    got,meta,out=execute(f,I,a,menu)
    assert abs(got['score']-max(vals))<2e-9,(t,meta,got,max(vals))
    better+=bool(meta[0]);comp+=bool(meta[3]);logical+=1
# Two sharply separated regions, additional costs 6 and 4 with gains 9 and 7.
# Their different reward/fee ordering makes the budget-optimal single mode unsupported by ANY global scalar.
n=36;a=list(range(1,n+1));A=[5,8];B2=[20,22]
warmA=list(zip(A,A[::-1]));warmB=list(zip(B2,B2[::-1]))
words=[apply(a,ed)for ed in ([],warmA,warmB,warmA+warmB)]
V=[(1,30001,10000,1)for x in a]
for x,p in ((A[0],101),(A[1],99),(B2[0],101),(B2[1],99)):V[x-1]=(1,3*p+1,p,1)
fees=[cost(w,V)for w in words];assert [x-fees[0]for x in fees]==[0,6,4,10]
bound=fees[0]+6
E=[[0]*n for _ in a]
def marked(P,w):
    return [(w[i-2],w[i-1])for i in P]+[(w[i-1],w[i])for i in P]
for x,y in zip(a,a[1:]):E[x-1][y-1]=50
for P,w,increment in ((A,words[1],9),(B2,words[2],7)):
   for x,y in marked(P,a):E[x-1][y-1]=40
   for j,(x,y)in enumerate(marked(P,w)):E[x-1][y-1]=40+(increment if j==0 else 0)
W=[(min(A),max(A))if x in A else (min(B2),max(B2))if x in B2 else (x,x)for x in a]
f=d/'unsupported-price.in';I=datum(f,n,bound,V,E,[[0]*n for _ in a],[],W)
jj=[I.judge(word(w).encode())for w in words];assert jj[0]['valid'] and jj[1]['valid'] and jj[2]['valid']and not jj[3]['valid']
assert jj[1]['quality_milli']-jj[0]['quality_milli']==9000 and jj[2]['quality_milli']-jj[0]['quality_milli']==7000
assert jj[1]['score']>max(jj[0]['score'],jj[2]['score'])
assign=execute(f,I,a,[[warmA],[warmB]])
blind=execute(f,I,a,None)
assert assign[0]==blind[0]==jj[1]
proof=dict(random_domains=logical,physical_candidates=count,legal_candidates=legal,strict_products=better,multiple_regions_chosen=comp,
   unsupported=dict(n=n,base=jj[0],A=jj[1],B=jj[2],AB_valid=jj[3]['valid'],
       A_price_threshold=1500,B_price_threshold=1750,fixed=assign[1],blind=blind[1]),
   scope='exact physical product of independent supplied region options; blind global generation is a heuristic, one separate unsupported optimum is certified')
(d/'summary.json').write_text(json.dumps(proof,indent=2)+'\n')
print(json.dumps(proof),flush=True)
