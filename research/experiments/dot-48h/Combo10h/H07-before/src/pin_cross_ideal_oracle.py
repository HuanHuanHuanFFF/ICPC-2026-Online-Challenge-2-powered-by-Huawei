"""Blind witness: the chosen fixed slot is inferred from input, not provided to the decoder."""
from pathlib import Path
import subprocess,sys,json,itertools
sys.path.insert(0,'bench_evidence')
from judge import Instance
d=Path('evidence/pin-cross-ideal-proof');d.mkdir(parents=True,exist_ok=True)
word=lambda x:' '.join(map(str,x))
n=130;pin=65;a=list(range(1,n+1))
L=list(range(56,65));R=list(range(66,75))
target=a[:55]+R+[pin]+L+a[74:]
W=[(i,i)for i in a]
for i in L+R:W[i-1]=(56,74)
D=[*zip(L,L[1:]),*zip(R,R[1:])]
E=set(zip(target,target[1:]));G=[[100 if (u,v)in E else 1 for v in a]for u in a]
V=[(1,1,1,1)]*n;B=n*(n+3)//2
f=d/'fixed-position.in';f.write_text('\n'.join(map(word,[(n,1,B),*V,*G,*([[0]*n]*n),(len(D),),*D,*W]))+'\n')
I=Instance(f)
z=subprocess.run(['bin/pincrossideal-replay'],input=f.read_text()+word(a)+'\n',text=True,capture_output=True,check=True,timeout=6)
q=list(map(int,z.stdout.split()));j=I.judge(z.stdout.encode());k=I.judge(word(a).encode());t=I.judge(word(target).encode())
assert q==target and j==t and j['valid']and j['cost']==B and q[pin-1]==pin and set(q[:pin-1])!=set(a[:pin-1]),(q,z.stderr,j,t)
assert 'PINCROSS pick 64' in z.stderr,z.stderr
s=dict(n=n,actual_fixed=pin,former_prefix_count=pin-1,exchanged=len(set(q[:pin-1])-set(a[:pin-1])),
       old=k,new=j,trace=z.stderr.strip(),maximum_quality_certificate='all n-1 adjacency arcs have score 100; all tasks O=p=q=1 so cost is fixed; risks zero')
(d/'summary.json').write_text(json.dumps(s,indent=2)+'\n');print(json.dumps(s),flush=True)
