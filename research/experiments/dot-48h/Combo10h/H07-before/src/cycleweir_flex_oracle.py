from pathlib import Path
import sys,subprocess,json
sys.path.insert(0,'bench_evidence')
from judge import Instance
p=Path('evidence/cycleweir-flex-proof');p.mkdir(exist_ok=True)
def word(x):return ' '.join(map(str,x))
n=39;A=list(range(1,n+1));D=A[:];D[2],D[4],D[6]=5,7,3;L=121;B=n*L+n*(n+1)//2
W=[(i,i)for i in A];W[2]=(3,7);W[4]=(3,5);W[6]=(5,7)
old=set(zip(A,A[1:]));new=set(zip(D,D[1:]))
S=[[100 if (x,y)in new else 39 if (x,y)in old else 1 for y in A]for x in A]
f=p/'ancestor-proposal-39.in';f.write_text('\n'.join(map(word,[(n,L,B)]+[(1,1,1,1)]*n+S+[[0]*n for _ in A]+[(1,),(2,5)]+W))+'\n')
I=Instance(f);results={}
for a in ('cycleweir-replay','cycleweirflex-replay'):
 x=subprocess.run(['bin/'+a],input=f.read_bytes()+word(A).encode()+b'\n0 210 0\n',capture_output=True,check=True,timeout=7)
 results[a]={'score':I.judge(x.stdout),'trace':x.stderr.decode().strip()}
z={'old':I.judge(word(A).encode()),'target':I.judge(word(D).encode()),'arms':results}
assert z['old']==results['cycleweir-replay']['score']
assert z['target']==results['cycleweirflex-replay']['score']
(p/'result.json').write_text(json.dumps(z,indent=2)+'\n');print(json.dumps(z))
