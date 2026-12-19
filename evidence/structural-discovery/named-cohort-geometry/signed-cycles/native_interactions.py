"""An explicit original-task construction representing prescribed signed binary unary and pair fees.
Interaction segment has 4 physical ranks, each variable calibration has 3. No DAG/windows needed.
This is a scheduling representation theorem, not an algorithm for an unrelated optimization problem.
"""
from collections import defaultdict
from cycle_formula import CycleGeometry
def encode(fields,pairs,pad=None):
 k=len(fields);tau=[];O=[];p=[];delta=[];sl=defaultdict(list);leak=[0]*k
 def var(t,o,price,x,y):
    i=len(tau);tau.append(t);O.append(o);p.append(price);delta.append((x,y));sl[t].append(i)
 def fixed(o,price):
    tau.append(None);O.append(o);p.append(price);delta.append((0,0))
 for (i,j),J in sorted(pairs.items()):
    if not(0<=i<j<k):raise ValueError("expected distinct, increasing pairs")
    if not J:continue
    a=abs(J);s=1 if J>0 else -1
    var(i,0,2,a,0);var(j,0,2,0,s);var(i,a,2,-a,0);var(j,0,2+s,0,-s)
    leak[i]+=4*a;leak[j]-=J
 for i,h in enumerate(fields):
    z=h-leak[i];s=-1 if z>0 else 1
    var(i,0,2,0,s);fixed(abs(z),1);var(i,0,2+s,0,-s)
 size=len(tau)
 if pad is not None:
    if pad<size:raise ValueError("pad below exact construction length")
    for i in range(pad-size):fixed(i%5+1,1)
 n=len(tau)
 if n>500 or min(O,default=0)<0 or max(O,default=0)>50000 or not all(1<=z<=10000 for z in p):raise ValueError("CF physical parameter limit")
 A=tuple(range(n));B=list(A)
 for t,I in sl.items():
    for a,b in zip(I,I[1:]+I[:1]):B[a]=b
 B=tuple(B)
 assert all((O[B[i]]-O[i],p[B[i]]-p[i])==delta[i] for i in range(n))
 return dict(n=n,unpainted_size=size,tau=tuple(tau),slots=dict(sl),O=tuple(O),p=tuple(p),q=(1,)*n,L0=1,w=((0,n-1),)*n,e=(),A=A,B=B,fields=tuple(fields),pairs=dict(pairs),leak=tuple(leak))
def physical(data,x):
 return tuple(data['B'][i] if t is not None and x[t] else data['A'][i] for i,t in enumerate(data['tau']))
def original_fee(data,pi):
 pre=data['L0'];val=0;O=data['O'];p=data['p'];q=data['q']
 for v in pi:val+=pre*p[v]+O[v]*q[v];pre+=O[v]
 return val
def target(data,x):
 return sum(a*s for a,s in zip(data['fields'],x))+sum(v*x[i]*x[j] for (i,j),v in data['pairs'].items())
