#!/usr/bin/env python3
"""Blind optional sufficient global certificate for a large gap in a native directed gain table.
Input: only a raw or gzipped CF2291A input. No incumbent, planted word, experiment metadata or family ID.
This deliberately abstains if it cannot prove uniqueness. It is NOT a general contest solver."""
import argparse,functools,gzip,hashlib,json,heapq,sys
from pathlib import Path
def milli(s):
 a,d,b=s.partition('.');return int(a)*1000+(int((b+'000')[:3]) if d else 0)
def parse(raw):
 z=iter(raw.decode('ascii').splitlines());n,L,B=map(int,next(z).split());Q=[];O=[];p=[];q=[]
 for _ in range(n):
  a,b,c,d=next(z).split();Q.append(milli(a));O.append(int(b));p.append(int(c));q.append(int(d))
 S=[[milli(v)for v in next(z).split()]for _ in range(n)];R=[[milli(v)for v in next(z).split()]for _ in range(n)]
 edges=[tuple(int(v)-1 for v in next(z).split())for _ in range(int(next(z)))];U=[tuple(int(a)-1 for a in next(z).split())for _ in range(n)];assert next(z,None)is None
 return n,L,B,Q,O,p,q,S,R,edges,U
def prove(raw):
 n,L,B,Q,O,p,q,S,R,ed,U=parse(raw)
 if n<2:return None,'degenerate order',None
 es=sorted(((S[i][j],i,j)for i in range(n)for j in range(n)if i!=j),reverse=True)
 top=es[:n-1];margin=top[-1][0]-es[n-1][0]
 if margin<=0:return None,'no strict edge-set gap',None
 succ={i:j for v,i,j in top};indeg={j for v,i,j in top};roots=set(range(n))-indeg
 if len(succ)!=n-1 or len(indeg)!=n-1 or len(roots)!=1:return None,'top edges are not a spanning directed path',None
 w=[];j=roots.pop();vis=set()
 while j not in vis:
  w.append(j);vis.add(j)
  if j not in succ:break
  j=succ[j]
 if len(w)!=n or w[-1]in succ:return None,'not a spanning path',None
 pos={i:j for j,i in enumerate(w)}
 if any(not(a<=pos[i]<=b)for i,(a,b)in enumerate(U))or any(pos[i]>=pos[j]for i,j in ed):return None,'top path violates dates or original arcs',None
 def cost(v):
  l=L;C=0
  for i in v:C+=l*p[i]+O[i]*q[i];l+=O[i]
  return C
 def cmp(i,j):return (O[i]*p[j]>O[j]*p[i])-(O[i]*p[j]<O[j]*p[i])
 C=cost(w)
 if C>B:return None,'top path violates hard budget',None
 LB=cost(sorted(range(n),key=functools.cmp_to_key(cmp)));assert LB<=C
 # Independent exact pair minima, valid even when the minimizing word misses original dates.
 assert LB==L*sum(p)+sum(O[i]*q[i]for i in range(n))+sum(min(O[i]*p[j],O[j]*p[i])for i in range(n)for j in range(i+1,n))
 H=sum(Q)+sum(v for v,i,j in top);RR=sum(R[i][j]for i,j in zip(w,w[1:]));Rlo=sum(heapq.nsmallest(n-1,(R[i][j]for i in range(n)for j in range(n)if i!=j)))
 if H<=0:return None,'nonpositive logarithm denominator',None
 # log(H/(H-margin)) >= margin/H; compare all terms as exact integers in milli-input units.
 A=margin*500000*B;Z=H*(500000*(C-LB)+B*(RR-Rlo))
 cert=dict(n=n,input_raw_sha256=hashlib.sha256(raw).hexdigest(),H_winner_milli=H,H_gap_for_distinct_word_milli=margin,C_winner=C,C_unconstrained_lower_bound=LB,R_winner_milli=RR,R_lower_bound_milli=Rlo,B=B,strict_integer_LHS=str(A),strict_integer_RHS=str(Z),bounds_cover_all_other_permutations=True)
 if A<=Z:return None,'bound too loose to certify unique optimum',cert
 return w,'strictly globally optimal',cert
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('input');p.add_argument('--word');p.add_argument('--certificate');a=p.parse_args();raw=Path(a.input).read_bytes()
 if raw[:2]==b'\x1f\x8b':raw=gzip.decompress(raw)
 w,status,cert=prove(raw);o={'status':status,'certificate':cert}
 if w is not None:
  text=(' '.join(str(i+1)for i in w)+'\n').encode();o['word_sha256']=hashlib.sha256(text).hexdigest()
  if a.word:Path(a.word).write_bytes(text)
 s=json.dumps(o,indent=2)+'\n'
 if a.certificate:Path(a.certificate).write_text(s)
 print(s,end='');sys.exit(0 if w is not None else 2)
