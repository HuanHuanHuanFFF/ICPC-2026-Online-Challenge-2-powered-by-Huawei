"""Independent physical splice evaluation with external exact scoring."""
from pathlib import Path
import itertools,random,json,subprocess,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
R=random.Random(8399764139)
d=Path('evidence/prefix-salvage-proof');d.mkdir(exist_ok=True,parents=True)
word=lambda seq:' '.join(map(str,seq))
def exact_fee(vec,a,L):
 O=L;c=0
 for x in a:
   _,o,p,q=vec[x-1];c+=O*p+q*o;O+=o
 return c
def instance(name,n,B,L,vec,arcs,win,g,r):
 f=d/(name+'.in')
 f.write_text('\n'.join(map(word,[(n,L,B),*vec,*g,*r,(len(arcs),),*arcs,*win]))+'\n')
 return f,Instance(f)
def physical(a,b,p):
 for l in range(len(a)+1):
   if p and l>=p:break
   if set(a[:l])!=set(b[:l]):continue
   for r in range(max(l,p)+1,len(a)+1):
      if set(a[:r])!=set(b[:r]):continue
      yield a[:l]+b[l:r]+a[r:]
def run(f,I,a,b,p):
 pay=f.read_bytes()+(word(a)+'\n'+word(b)+'\n'+str(p)+'\n').encode()
 z=subprocess.run(['bin/prefixsalvage-replay'],input=pay,check=True,capture_output=True,timeout=5)
 check=I.judge(z.stdout);assert check['valid']
 yes,cnt,up,fromlow=map(int,z.stderr.decode().split()[1:])
 return check,yes,cnt,up,fromlow,list(map(int,z.stdout.split()))
total=0;passed=0;good=0;hidden_donor=0;valid_donor_overspent=0
for trial in range(440):
 n=R.randrange(6,23);a=list(range(1,n+1));R.shuffle(a)
 cuts=[0,*sorted(R.sample(range(1,n),R.randrange(0,min(4,n-1)+1))),n]
 b=[]
 for i,k in zip(cuts,cuts[1:]):
   z=a[i:k];R.shuffle(z);b+=z
 L=R.randrange(1,200001)
 ds=[(R.randrange(101),R.randrange(50001),R.randrange(1,10001),R.randrange(1,10001))for i in a]
 B=max(exact_fee(ds,a,L),exact_fee(ds,b,L))if trial%3!=2 else exact_fee(ds,a,L)
 w={x:i for i,x in enumerate(a,1)};u={x:i for i,x in enumerate(b,1)}
 arcs=[(x,y)for x,y in itertools.combinations(a,2)if u[x]<u[y]and R.random()<.22]
 win=[(R.randint(1,min(w[x],u[x])),R.randint(max(w[x],u[x]),n))for x in range(1,n+1)]
 G=[[R.randrange(101)for x in a]for y in a];rk=[[f'{R.randrange(1001)/1000:.3f}'for x in a]for y in a]
 f,I=instance('last',n,B,L,ds,arcs,win,G,rk)
 decide=[p for p in range(1,n)if set(a[:p])!=set(b[:p])]
 p=R.choice(decide)if decide and trial%2==0 else 0
 ref=[I.judge(word(path).encode()) for path in physical(a,b,p)]
 cand=[v for v in ref if v['valid']]
 total+=len(ref)
 got,yes,steps,gain,low,order=run(f,I,a,b,p)
 assert steps==len(ref)and bool(cand)==bool(yes),(n,p,steps,len(ref),yes,len(cand))
 if cand:
    best=max(x['score']for x in cand)
    assert abs(best-got['score'])<2e-9,(trial,p,best,got)
    if p:assert set(order[:p])==set(b[:p]) and set(order[:p])!=set(a[:p])
    old=I.judge(word(a).encode())
    assert bool(gain)==(got['score']>old['score']+2e-9)
    good+=gain
    valid_donor_overspent+=exact_fee(ds,b,L)>B
    hidden_donor+=int(gain and exact_fee(ds,b,L)>B)
 passed+=1
n=116;a=list(range(1,n+1));b=a[:20]+list(reversed(a[20:26]))+a[26:69]+list(reversed(a[69:87]))+a[87:]
target=b[:26]+a[26:];E=set(zip(target,target[1:]))
W=[(x,x)if not (21<=x<=26 or 70<=x<=87)else (21,26)if x<70 else (70,87) for x in a]
G=[[100 if (x,y)in E else 1 for y in a]for x in a]
B=n*(n+3)//2
f,I=instance('anchored',n,B,1,[(1,1,1,1)]*n,[],W,G,[[0]*n for _ in a])
A=I.judge(word(a).encode());D=I.judge(word(b).encode())
O,ok,num,high,low,order=run(f,I,a,b,23)
assert ok and high and low and D['score']<A['score']<O['score']
assert O==I.judge(word(target).encode()) and O['cost']==B
result=dict(cases=passed,profiles=total,nontrivial_improvements=good,legal_splice_despite_overbudget_donor=valid_donor_overspent,
    overbudget_donor_and_strict_gain=hidden_donor,wide=dict(n=n,anchor=23,original=A,donor=D,salvaged=O,evaluated=num),
    scope='one fixed receiver and one fixed, geometrically valid donor; all two equal-set cut words only; no performance claim')
(d/'summary.json').write_text(json.dumps(result,indent=2)+'\n')
print(json.dumps(result),flush=True)
