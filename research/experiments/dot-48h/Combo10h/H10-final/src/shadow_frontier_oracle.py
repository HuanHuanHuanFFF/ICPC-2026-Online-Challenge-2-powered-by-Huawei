"""Wide-window blind and guided corridor tests; never used for production choices."""
from pathlib import Path
import json,random,sys,subprocess,hashlib
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/shadow-frontier-proof');D.mkdir(exist_ok=True,parents=True)
word=lambda x:' '.join(map(str,x))
def raw(f,n,B,V,G,Ri,arcs,W):
 f.write_text('\n'.join(map(word,[(n,1,B),*V,*G,*Ri,(len(arcs),),*arcs,*W]))+'\n')
 return Instance(f)
def run(I,f,a,s,kind):
 z=subprocess.run(['bin/shadowfrontier-'+kind],input=f.read_bytes()+(word(a)+'\n'+word(s)+'\n').encode(),
    capture_output=True,timeout=5,check=True)
 q=I.judge(z.stdout);assert q['valid'],(f,z.stderr,q)
 return dict(summary=q,word=list(map(int,z.stdout.split())),trace=z.stderr.decode().split())
report=[]
for scenario in ('rotation','pinned-swap','two-separated'):
 n={'rotation':62,'pinned-swap':67,'two-separated':75}[scenario]
 ids=list(range(1,n+1));p=ids.copy();V=[(5,4+(x*13)%37,1+x%3,1)for x in ids]
 W=[(1,n)]*n;arcs=[]
 if scenario=='rotation':
   v=p.pop(7);p.insert(50,v)
 elif scenario=='pinned-swap':
   p[8],p[51]=p[51],p[8];W[29]=(30,30)
 else:
   p[12],p[34]=p[34],p[12];p[42],p[68]=p[68],p[42]
 G=[[0]*n for _ in ids];Ri=[[0]*n for _ in ids]
 for x,y in zip(ids,ids[1:]):G[x-1][y-1]=20
 for x,y in zip(p,p[1:]):G[x-1][y-1]=100
 f=D/(scenario+'.in');I=raw(f,n,10**12,V,G,Ri,arcs,W)
 old=I.judge(word(ids).encode());target=I.judge(word(p).encode());assert old['valid'] and target['valid']
 local=run(I,f,ids,ids,'local')
 blind=run(I,f,ids,ids,'replay')
 guided=run(I,f,ids,p,'replay')
 A=[local,blind,guided]
 for u in A:
   u['matches_target']=abs(u['summary']['score']-target['score'])<2e-10
   u['movement']=sum(x!=y for x,y in zip(ids,u['word']))
   u['span']=max(abs(x-z)for z,x in enumerate(u.pop('word'),1))
 report.append(dict(kind=scenario,n=n,baseline=old['score'],target=target['score'],
     local=local,blind=blind,guided=guided,file_sha256=hashlib.sha256(f.read_bytes()).hexdigest()))
regular=[]
P=Path('batches/IntervalSpine-Pilot')
for row in map(json.loads,(P/'runs.jsonl').read_text().splitlines()):
 f=Path('inputs/frozen4')/row['frozen']['file'];assert hashlib.sha256(f.read_bytes()).hexdigest()==row['frozen']['sha256']
 I=Instance(f);a0=row['arms']['bin/cycleweirflex-live'];a=list(map(int,(P/a0['output']).read_text().split()))
 d=[]
 for ctl in ('local','replay'):
    q=run(I,f,a,a,ctl)
    d.append(dict(kind=ctl,score=q['summary']['score'],delta=q['summary']['score']-a0['score'],slots=sum(x!=y for x,y in zip(a,q['word'])),
                  trace=q['trace']))
 regular.append(dict(case=f.name,methods=d))
j=dict(wide=report,parked_champion_regular=regular,
       note='Each synthesized target is for diagnostic coverage only; production sees no witness or position identifier.')
(D/'summary.json').write_text(json.dumps(j,indent=2)+'\n');print(json.dumps(j),flush=True)
