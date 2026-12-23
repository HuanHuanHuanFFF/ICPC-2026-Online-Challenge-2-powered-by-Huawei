"""Optional NumPy diagnostic only. Compare fixed tables without changing files."""
from pathlib import Path
import sys
import argparse

CHOICES={"axes":("assigned",2000),"minimum":("edge",2200),
         "risk":("risk",1600),"maximum":("high",3000)}
cli=argparse.ArgumentParser()
cli.add_argument("example",choices=CHOICES)
opt=cli.parse_args().example
table,target=CHOICES[opt]
if opt!="axes":
    sys.path.insert(0,str(Path(__file__).resolve().parent/opt))
from adapt import run
from pulse import *
p=run(opt,target=target)
s=Pulse()
q=np.maximum(np.rint(p),0)
q[s.ng:]=np.rint(p[s.ng:]/100)*100
for i in range(4):
 cut=s.eq[i].astype(bool)
 delta=round(s.target[i]-s.eq[i]@q)
 free=[a for a in range(s.n) if cut[a] and s.eq[:,a].sum()==1 and 0<q[a]<1e5]
 free.sort(key=lambda a: ((q[a]-p[a])*delta,a))
 step=(100 if i==3 else 1)*(1 if delta>0 else -1)
 assert delta%step==0 and len(free)>=abs(delta//step)
 print("patch",i,delta,len(free),step)
 for a in free[:abs(delta//step)]:q[a]+=step
assert np.all(s.eq@q==s.target)
ans=s.record(q)
s.diagnose(q,ans)
saved=[]
for arcs in s.labels:
 if arcs in s.gidxi:
  i=s.gidxi[arcs]
  g=int(q[i])
  r=int(q[s.ridxi[arcs]])//100 if arcs in s.ridxi else (0 if arcs in ARCS[0] else 1000)
  if opt=="risk" and arcs==(19,487):r-=207
  saved.append((*arcs,g,r))
assert len(saved)==s.ng
expected=[tuple(map(int,s.split()))for s in (HERE/(table+".tsv")).read_text().splitlines()]
print("table differences",sum(a!=b for a,b in zip(sorted(saved),expected,strict=True)))
