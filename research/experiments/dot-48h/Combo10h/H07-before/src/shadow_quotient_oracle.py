"""Specialize neither solver nor testcase order to official inputs; all graphs here are synthetic."""
from pathlib import Path
import sys,subprocess,json,random,itertools
sys.path.insert(0,'bench_evidence')
from judge import Instance
r=Path('evidence/shadow-quotient-proof');r.mkdir(parents=True,exist_ok=True)
R=random.Random(1079071204098)
word=lambda t:' '.join(map(str,t))
def make(label,a,V,W,D,S,Ri,B):
 n=len(a);f=r/(label+'.in')
 f.write_text('\n'.join(map(word,[(n,1,B),*V,*S,*Ri,(len(D),),*D,*W]))+'\n')
 return f,Instance(f)
def cost(V,w):
 o=1;c=0
 for i in w:_,a,b,d=V[i-1];c+=o*b+a*d;o+=a
 return c
def words(a,b):
 ix={x:i for i,x in enumerate(a)};seen=set();cs=[]
 for i in range(len(a)):
    c=[];j=i
    while j not in seen:seen.add(j);c.append(j);j=ix[b[j]]
    if len(c)>1:cs.append(c)
 for mask in itertools.product((0,1),repeat=len(cs)):
    q=a[:]
    for c,s in zip(cs,mask):
      if s:
       for j in c:q[j]=b[j]
    yield q
def sol(f,I,a,b,mode=0):
 z=subprocess.run(['bin/shadowswaps-replay'],input=f.read_text()+word(a)+'\n'+word(b)+'\n'+str(mode)+'\n',text=True,capture_output=True,timeout=6,check=True)
 q=I.judge(z.stdout.encode());assert q['valid'],(q,z.stderr)
 return q,z.stderr.strip()
a1=[]
for i in range(470):
 n=R.randrange(7,18);a=list(range(1,n+1));b=a[:];R.shuffle(a);R.shuffle(b);a0={x:i for i,x in enumerate(a,1)}
 V=[(R.randrange(100),R.randrange(50001),R.randint(1,10000),R.randint(1,10000))for _ in a]
 D=[(x,y)for x in a for y in a if a0[x]<a0[y]and R.random()<(.25 if i%2 else .03)]
 W=[(R.randint(1,a0[x]),R.randint(a0[x],n))for x in range(1,n+1)]
 G=[[R.randrange(101)for _ in a]for _ in a];RR=[[f'{R.randrange(1001)/1000:.3f}'for _ in a]for _ in a]
 B=max(cost(V,a),cost(V,b))if i%3==0 else cost(V,a)
 f,I=make('last',a,V,W,D,G,RR,B)
 score=[I.judge(word(q).encode())for q in words(a,b)]
 wanted=max(x['score']for x in score if x['valid'])
 q,t=sol(f,I,a,b);assert abs(wanted-q['score'])<1e-9,(i,n,wanted,q,t,a,b)
 donor=I.judge(word(b).encode());old=I.judge(word(a).encode())
 a1.append(dict(case=i,n=n,all=len(score),legals=sum(x['valid']for x in score),donor=donor['valid'],reason=donor.get('reason'),useful=wanted>old['score']+1e-9,trace=t))
n=100;u=list(range(1,n+1));D=[];W=[(x,x)for x in u];goal=u[:]
for part in [12,31,64,83]:
 lo=part-1;S=u[lo:lo+4];D.extend([(S[0],S[1]),(S[2],S[3])])
 for x in S:W[x-1]=(lo+1,lo+4)
 goal[lo:lo+4]=[S[2],S[3],S[0],S[1]]
edges=set(zip(goal,goal[1:]))
f,I=make('blind-implication',u,[(1,1,1,1)]*n,W,D,[[100 if (i,j)in edges else 1 for j in u]for i in u],[[0]*n for _ in u],n*(n+3)//2)
q,t=sol(f,I,u,u,1);old=I.judge(word(u).encode());oracle=I.judge(word(goal).encode())
e=dict(old=old,actual=q,target=oracle,trace=t)
s={'small':dict(cases=len(a1),profiles=sum(q['all']for q in a1),valid=sum(q['legals']for q in a1),donor_invalid=sum(not q['donor']for q in a1),
                invalid_donor_but_useful=sum(not q['donor']and q['useful']for q in a1)), 'blind':e}
(r/'summary.json').write_text(json.dumps(s,indent=2)+'\n')
(r/'small.jsonl').write_text('\n'.join(map(json.dumps,a1))+'\n')
print(json.dumps(s),flush=True)
