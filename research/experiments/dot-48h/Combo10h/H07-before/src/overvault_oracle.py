"""Hard-budget compensated mixing, check full true score, independent deterministic holdouts."""
from pathlib import Path
import subprocess,sys,json,itertools,random,re
sys.path.insert(0,'bench_evidence')
from judge import Instance
out=Path('evidence/overvault-proof');out.mkdir(parents=True,exist_ok=True)
rng=random.Random(4820154920293)
def word(a):return ' '.join(map(str,a))
def make(k,case,custom):
 n=k*3+1;a=list(range(1,n+1));b=a[:];V=[(10,1,97,1)]*n;W=[(i,i) for i in a];D=[]
 S=[[1]*n for j in a];R=[[0.0]*n for j in a]
 for j in range(k):
    i=3*j+1;x=i+1;y=i+2;z=i+3;b[x-1],b[y-1]=y,x
    h=([24,-24,37][j%3] if custom else rng.randint(-40,65))
    V[x-1]=(14,max(0,-h),97,1);V[y-1]=(14,max(0,h),97,1)
    W[x-1]=W[y-1]=(x,y)
    D += [(i,x),(i,y),(x,z),(y,z)]
    g,h=([(36,82),(99,95),(34,83)][j%3]if custom else (rng.randrange(101),rng.randrange(101)))
    for v,w in [(i,x),(x,y),(y,z)]:S[v-1][w-1]=g
    for v,w in [(i,y),(y,x),(x,z)]:S[v-1][w-1]=h
 def price(word):
    o=4;q=0
    for x in word:
       _,od,p,extra=V[x-1];q+=o*p+od*extra;o+=od
    return q
 B=price(a)
 f=out/(case+'.in')
 f.write_text('\n'.join(map(word,[(n,4,B),*V,*S,*R,(len(D),),*D,*W]))+'\n')
 return f,a,b,price
def run(f,a,b,mode,bin):
 z=subprocess.run([bin],input=f.read_text()+word(a)+'\n'+word(b)+'\n'+str(mode)+'\n',text=True,capture_output=True,timeout=8,check=True)
 return Instance(f).judge(z.stdout.encode()),z.stderr.strip()
def test(k,label,custom):
 f,a,b,pr=make(k,label,custom);I=Instance(f);za=I.judge(word(a).encode());B=za['budget'];assert za['valid']
 expected=za['score'];valid=0;strict=0
 for select in itertools.product([False,True],repeat=k):
    t=a[:]
    for i,take in enumerate(select):
       if take:t[3*i+1],t[3*i+2]=t[3*i+2],t[3*i+1]
    q=I.judge(word(t).encode());valid+=q['valid']
    if q['valid']:expected=max(expected,q['score']);strict+=q['score']>za['score']
 o,s=run(f,a,b,0,'bin/overvault-replay')
 assert o['valid']and abs(o['score']-expected)<=1e-9,(label,za,expected,o,s)
 return dict(case=label,n=len(a),old=za,donor_cost=pr(b),best=o,span=k,legal=valid,over_donor=pr(b)>B,strict_children=strict),f,a,b
small=[]
for i in range(100):
 row,f,a,b=test(rng.randint(3,8),'last',False);small.append(row)
design,f,a,b=test(12,'owned-overbudget-joint',True)
blind={}
for name,bin in [('relaxed','bin/overvault-replay'),('strict','bin/overvault-replay-strict')]:
 blind[name]=[]
 for _ in range(3):
    r,t=run(f,a,b,1,bin);blind[name].append(dict(result=r,trace=t));assert r['valid']
assert design['over_donor']and design['best']['score']>design['old']['score']
summary=dict(fuzz=dict(cases=len(small),profiles=sum(2**x['span']for x in small),legal=sum(x['legal']for x in small),over_budget_donor=sum(x['over_donor']for x in small),overbudget_pair_strict_gain=sum(x['over_donor']and x['strict_children']>0 for x in small)),given_donor=design,blind_tilts=blind)
(out/'summary.json').write_text(json.dumps(summary,indent=2)+'\n')
(out/'small.jsonl').write_text('\n'.join(map(json.dumps,small))+'\n')
print(json.dumps(summary),flush=True)
