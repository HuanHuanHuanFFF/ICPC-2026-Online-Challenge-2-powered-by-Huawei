from pathlib import Path
import subprocess,json,sys,itertools
sys.path.insert(0,'bench_evidence')
from judge import Instance
r=Path('evidence/stable-ideal-proof');r.mkdir(parents=True,exist_ok=True)
word=lambda x:' '.join(map(str,x))
def test(n):
 a=list(range(1,n+1));p=2 if n==4 else round(n*.54)
 x0=p-1;chunk=a[x0-1:x0+3];x,y,z,w=chunk
 b=a[:x0-1]+[y,w,x,z]+a[x0+3:]
 V=[(1,0,1,1)]*n;W=[(i,i)for i in a]
 for i,O,P,Q in zip(chunk,(1,1,1,1),(1,2,2,1),(1,1,1,1)):
    V[i-1]=(1,O,P,Q);W[i-1]=(x0,x0+3)
 D=[(x,z),(y,z)]
 B=sum(sum(V[k-1][1]for k in a[:i])*V[u-1][2]+V[u-1][2]+V[u-1][1]*V[u-1][3]for i,u in enumerate(a))
 H=set(zip(b,b[1:]));S=[[100 if (u,v)in H else 1 for v in a]for u in a]
 f=r/(f'stable-hard-{n}.in');f.write_text('\n'.join(map(word,[(n,1,B),*V,*S,*([[0]*n]*n),(len(D),),*D,*W]))+'\n')
 I=Instance(f)
 def eval(q):
    return I.judge(word(q).encode())
 old=eval(a);t=eval(b);assert old['valid']and t['valid']and old['cost']==B==t['cost']
 out=[]
 for arm in (0,1,2):
    q=subprocess.run(['bin/stableideal-replay'],input=f.read_text()+word(a)+f'\n{p} {w} {arm}\n',text=True,capture_output=True,check=True,timeout=6)
    j=I.judge(q.stdout.encode());assert j['valid']
    if arm==0:assert j==old and 'decoded 0' in q.stderr,(j,old,q.stderr)
    else:assert j==t,(j,t,q.stderr)
    out.append(dict(arm=arm,result=j,trace=q.stderr.strip()))
 if n>4:
    q=subprocess.run(['bin/stableideal-blind'],input=f.read_text()+word(a)+'\n',text=True,capture_output=True,check=True,timeout=6)
    j=I.judge(q.stdout.encode());assert j==t and q.stderr.split()[5]=='1',(j,t,q.stderr)
    out.append(dict(arm='blind',result=j,trace=q.stderr.strip()))
 words=[eval(a[:x0-1]+list(u)+a[x0+3:])for u in itertools.permutations(chunk)]
 assert t==max((j for j in words if j['valid']),key=lambda q:q['score'])
 return dict(n=n,cut=p,old=old,target=t,exhausted=len(words),feasible=sum(j['valid']for j in words),arms=out)
s=[test(4),test(160)]
(r/'summary.json').write_text(json.dumps(s,indent=2)+'\n');print(json.dumps(s),flush=True)
