"""Independently verify the closure-pair characterization and a blind five-task transport."""
from pathlib import Path
import random,itertools,json,subprocess,math,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/closure-bank-proof');D.mkdir(exist_ok=True,parents=True)
R=random.Random(94843192179)
word=lambda p:' '.join(map(str,p))
cnt=0;count_valid=0;verified_new=0;mixed=0
for t in range(900):
   n=R.randrange(4,12);p=R.randrange(1,n);a=list(range(n));R.shuffle(a)
   A=sum(1<<x for x in a[:p])
   U=(1<<n)-1
   anc=[0]*n
   for i in range(n):
      x=a[i]
      for j in range(i):
         if R.random()<.23:anc[x]|=(1<<a[j])|anc[a[j]]
   des=[sum(1<<j for j in range(n)if anc[j]>>i&1)for i in range(n)]
   for q in range(1<<n):
      if q.bit_count()!=p:continue
      gain=q&~A;gone=A&~q
      exact=all(anc[x]&~q==0 for x in range(n)if q>>x&1)
      ok_up=all(anc[x]&~(A|gain)==0 for x in range(n)if gain>>x&1)
      ok_down=all(des[x]&A&~gone==0 for x in range(n)if gone>>x&1)
      compatible=all(anc[x]&gone==0 for x in range(n)if gain>>x&1)
      rule=ok_up and ok_down and compatible
      assert rule==exact
      cnt+=1;count_valid+=exact;verified_new+=exact and q!=A; mixed+= exact and gain.bit_count()>=3
def write(f,n,B,S,W,A):
 f.write_text('\n'.join(map(word,[(n,1,B),*[(1,1,1,1)]*n,*S,*([[0]*n]*n),(len(A),),*A,*W]))+'\n')
 return Instance(f)
def replay(f,I,a,program,p):
 raw=f.read_bytes()+(word(a)+'\n'+str(p)+'\n').encode()
 z=subprocess.run([program],input=raw,capture_output=True,check=True,timeout=6)
 J=I.judge(z.stdout);assert J['valid']
 return J,list(map(int,z.stderr.decode().split()[1:])),list(map(int,z.stdout.split()))
tests=[]
for rep,n in enumerate((102,112,120,128,142,150,160,182)):
 a=list(range(1,n+1));p=n//2;L=list(range(p-6,p-1));Y=list(range(p+2,p+7));mask=set(L+Y)
 B=n*(n+3)//2
 A=[];W=[(x,x)for x in a]
 for x in mask:W[x-1]=(L[0],Y[-1])
 for z in (L[:2],L[2:],Y):
    A.extend(zip(z,z[1:]))
 T=a[:]
 for i,j in zip(L,Y):T[i-1]=j;T[j-1]=i
 arcs=set(zip(T,T[1:]));A0=set(zip(a,a[1:]))
 S=[[100 if(x,y)in arcs else 62 if(x,y)in A0 else 0 for y in a]for x in a]
 f=D/f'five-task-{rep}.in';I=write(f,n,B,S,W,A)
 old=I.judge(word(a).encode());target=I.judge(word(T).encode())
 fixed=replay(f,I,a,'bin/closurebank-replay',p)
 one=replay(f,I,a,'bin/closurebank-one-replay',p)
 blind=replay(f,I,a,'bin/closurebank-replay',0)
 assert target['valid']and target['cost']==B and target['quality_milli']==1000*(n+100*(n-1))
 assert one[0]['score']<target['score'] and fixed[0]==target and fixed[2]==T
 assert fixed[1][1:4]==[p,5,3],fixed
 tests.append(dict(n=n,B=B,single=one[0]['score'],source_score=old['score'],all_score=target['score'],
       fixed_stats=fixed[1],automatic=blind[0]['score'],automatic_hit=blind[0]==target,auto_stats=blind[1]))
assert sum(x['automatic_hit']for x in tests)>=6
summary=dict(prefix_domains=900,same_cardinality_tests=cnt,legal_ideals=count_valid,distinct_legal_ideals=verified_new,
   moves_of_at_least_3=mixed,deterministic_pool_witnesses=len(tests),automatic_target_hits=sum(x['automatic_hit']for x in tests),
   details=tests,scope='closure characterization of fixed-size DAG ideals; necessary set-level window checks only; actual decoder recomputes geometry and hard B independently')
(D/'summary.json').write_text(json.dumps(summary,indent=2)+'\n')
print(json.dumps({k:v for k,v in summary.items()if k!='details'}),flush=True)
