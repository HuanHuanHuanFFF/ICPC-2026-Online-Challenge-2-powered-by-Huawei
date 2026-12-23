"""Choose the lexicographically first all-proof witness in a tiny predeclared domain."""
import itertools,collections,json,math,sys,bisect
from pathlib import Path
from oracleGates import cover
base=Path(__file__).resolve().parents[1]
def canon(p,g):
 used={x for t,q in g for x in q};free=iter(x for x in p if x not in used);gs=dict(g);z=[]
 while len(z)<len(p):
  if len(z) in gs:z+=gs[len(z)]
  else:z+=[next(free)]
 return tuple(z)
def inp(root,target,pin):
 n=len(root);A=set(zip(root,root[1:]));B=set(zip(target,target[1:]))
 def s(i,j):return 80 if (i,j) in A else 81 if (i,j) in B else 0
 data=[(n,1,1000000),*[(1,1,1,1) for _ in root],*[tuple(s(i,j) for j in root)for i in root],*[(0,)*n for i in root],(0,),*[(i,i)if i in (1,n,pin)else(1,n)for i in root]];return ''.join(' '.join(map(str,r))+'\n'for r in data)
def main():
 for n in (7,8,9):
  p=tuple(range(1,n+1));arcs0=set(zip(p,p[1:]))
  blockwards={p[:a]+p[c:d]+p[b:c]+p[a:b]+p[d:] for a in range(n+1) for b in range(a+1,n+1) for c in range(b,n+1) for d in range(c+1,n+1)}
  for mid in itertools.permutations(p[1:-1]):
   q=(1,*mid,n)
   if q in blockwards or cover(p,q,False)[0]!=2 or cover(p,q,True)[0]!=2:continue
   lis=[]
   for x in q:
    j=bisect.bisect_left(lis,x)
    if j==len(lis):lis.append(x)
    else:lis[j]=x
   if n-len(lis)<=2:continue
   aq=set(zip(q,q[1:]));core=aq|arcs0
   for pin in p[1:-1]:
    if q.index(pin)!=p.index(pin):continue
    for t in range(n-1):
     a=(t,q[t:t+2])
     if a[1] in arcs0 or pin in a[1]:continue
     can=canon(p,[a])
     if can.index(pin)==p.index(pin):continue
     for u in (p.index(pin)-1,p.index(pin)):
      b=(u,q[u:u+2])
      if b[1] in arcs0 or (set(a[1])&set(b[1])):continue
      gates=sorted((a,b));k=0;yes=True
      for j,w in gates+[(n,())]:
       if list(q[k:j])!=sorted(q[k:j]):yes=False;break
       k=j+len(w)
      if not yes:continue
      # All Hamiltonian paths that beat the root must live in the union because (n-2)*81 < (n-1)*80.
      wins=[];alllegal=0
      for z0 in itertools.permutations(p[1:-1]):
       z=(1,*z0,n)
       if z[pin-1]!=pin:continue
       alllegal+=1;es=set(zip(z,z[1:]));val=sum(80 if e in arcs0 else 81 if e in aq else 0 for e in es)
       if val>(n-1)*80:wins.append((z,val,cover(p,z,False)[0]))
      if not wins or any(k<2 for z,s,k in wins):continue
      (base/'tests/witness.in').write_text(inp(p,q,pin));(base/'tests/witness.root').write_text(' '.join(map(str,p))+'\n')
      result=dict(n=n,root=p,target=q,pin=pin,lead=a,projected=can,companion=b,public_union_arcs=sorted(core),ulam=n-len(lis),not_any_two_block_exchange=True,rootS=80*(n-1),valid_paths=alllegal,improvers=wins)
      print(json.dumps(result));(base/'raw/witness.json').write_text(json.dumps(result,indent=2));return
 raise AssertionError('no witness')
if __name__=='__main__':main()
