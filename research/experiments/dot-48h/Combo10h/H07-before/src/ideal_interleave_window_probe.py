"""One independent 160-task case where passive side concatenation violates a true window."""
from pathlib import Path
import subprocess,sys,json
sys.path.insert(0,'bench_evidence')
from judge import Instance
root=Path('evidence/ideal-interleave-proof')
word=lambda q:' '.join(map(str,q))
n=160;a=list(range(1,n+1));first=a[:4];middle=a[24:80];movers=a[110:130]
A=set(first+middle+movers);p=len(A)
goal=first+movers+middle+[x for x in a if x not in A];assert len(set(goal))==n
rank={x:i for i,x in enumerate(goal,1)};W=[(min(x,rank[x]),max(x,rank[x]))for x in a]
E=set(zip(goal,goal[1:]));S=[[100 if (x,y)in E else 1 for y in a]for x in a]
V=[(1,1,1,1)]*n;B=n*(n+3)//2;D=[]
f=root/'true-window-failure.in';f.write_text('\n'.join(map(word,[(n,1,B),*V,*S,*([[0]*n]*n),(len(D),),*D,*W]))+'\n')
I=Instance(f)
q=subprocess.run(['bin/idealinterleave-replay'],input=f.read_text()+word(a)+f'\n{p}\n'+word(sorted(A))+'\n',text=True,capture_output=True,check=True,timeout=7)
old=I.judge(word(a).encode());inter=I.judge(q.stdout.encode());target=I.judge(word(goal).encode())
passive=I.judge(word([x for x in a if x in A]+[x for x in a if x not in A]).encode())
assert not passive['valid']and old['valid']and inter==target and inter['score']>old['score'] and inter['cost']==B
z=dict(n=n,exchanged=20,root=old,passive=passive,actual=inter,trace=q.stderr.strip())
(root/'true-window-failure.json').write_text(json.dumps(z,indent=2)+'\n');print(z)
