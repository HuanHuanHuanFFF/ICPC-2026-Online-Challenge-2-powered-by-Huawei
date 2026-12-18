import json,subprocess,sys
from pathlib import Path
sys.path.insert(0,'bench_evidence')
from judge import Instance

p=Path('evidence/windowtrellis-proof');p.mkdir()
def word(v):return ' '.join(map(str,v))
results={}
for variant in ['strict_face4','narrow_band3']:
 n=500;A=list(range(1,n+1));a=A[:];lo=100
 O=[0]+([1+(x-1)//4 for x in A]if variant=='strict_face4'else[1]*n)
 fee=lo*n+sum(O)+sum(O[x]*(n-x)for x in A)
 if variant=='strict_face4':
  for i in range(0,n,4):a[i:i+4]=a[i:i+4][::-1]
 else:
  for i in range(0,n-2,3):a[i:i+3]=[a[i+1],a[i+2],a[i]]
 S=set(zip(a,a[1:]));w=[(n,lo,fee)]+[(1,O[x],1,1)for x in A]+[[100 if(x,y)in S else 47 for y in A]for x in A]+[[0]*n]*n+[(0,)]+[(1,n)]*n
 f=p/(variant+'.in');f.write_text('\n'.join(map(word,w))+'\n');I=Instance(f)
 goal=I.judge(word(a).encode());base=I.judge(word(A).encode());assert goal['valid']
 mode=5 if variant=='strict_face4'else 1
 v=subprocess.run(['bin/windowtrellis-v3-replay'],input=f.read_text()+word(A)+f'\n10 0 400 {mode}\n',capture_output=True,text=True,check=True,timeout=7)
 got=I.judge(v.stdout.encode());assert got==goal,(variant,v.stderr,got,goal)
 results[variant]={'baseline':base,'best':got,'trace':v.stderr.strip()}
(p/'summary.json').write_text(json.dumps(results,indent=2)+'\n');print(json.dumps(results,indent=2))
