"""Exact all starts for the *one declared native pair and triple*, not a
benchmark. At most 39+6 possible clocks by actual raw rows, two modes each.
Full strong LP dual or simple interval Hall certificate for each.
"""
from doors500 import *
def hall(D):
 n=len(D)
 for a in range(n):
  R=[0]*n
  for lo,hi in D:
   if lo>=a:R[hi]+=1
  c=0
  for b in range(n):
   c+=R[b]
   if b>=a and c>b-a+1:return a,b,c
 raise ValueError('no Hall obstruction')
def blocks(S):
 b=[]
 for x in S:
  if b and x==b[-1][-1]+1:b[-1][1]=x
  else:b.append([x,x])
 return b
def main():
 V,A,B,E,W,x,y,template,Q=make();n=len(V);full=json.loads(Path('doors500.json').read_text());bound=full['hard_B'];result=[];summary={}
 for mark,uq in [('pair',Q['edge-on-clock']),('triple',Q['three-on-clock'])]:
  ids=[v for v,t in uq];a=max(W[v][0]-i for i,v in enumerate(ids));b=min(W[v][1]-i for i,v in enumerate(ids));cash={r:{}for r in range(a,b+1)}
  for rev in (False,True):
   T,off,XX=tables(V,A,B,rev);e=E+([(y,x)]if rev else[(x,y)])
   for s in range(a,b+1):
    d=W[:]
    for h,u in enumerate(ids):d[u]=(s+h,s+h)
    o=propagated(n,e,d);entry=dict(word=mark,start=s,mode=int(rev),ids=ids)
    if o is None:entry['obstruction']='propagated-empty-row';result.append(entry);continue
    D,order=o;sol=propose(T,D)
    if sol is None:entry['obstruction']='interval-Hall';entry['hall']=hall(D);result.append(entry);continue
    a0,alpha,beta=sol;pi,sw=uncross(a0,e);assert nativelegal(pi,e,d)and pi[s:s+len(ids)]==ids;C=off+sum(alpha)+sum(beta);assert C==sum(7*p+(u%7+1)*o for u,(o,p)in enumerate(V))+truepair(pi,V)
    entry.update(C=C,pi=pi,alpha=alpha,beta=beta);cash[s][int(rev)]=C;result.append(entry)
  gg=[s for s,v in cash.items()if v];ha=[s for s,v in cash.items()if v and min(v.values())<=bound];both=[s for s,v in cash.items()if len(v)==2 and max(v.values())<=bound];one=[s for s,v in cash.items()if sum(c<=bound for c in v.values())==1]
  summary[mark]=dict(ids=ids,raw_candidate_interval=[a,b],raw_candidate_starts=b-a+1,geometry=blocks(gg),affordable_union=blocks(ha),affordable_both_modes=blocks(both),affordable_exactly_one_mode=blocks(one),all_C_by_start=cash)
 z={'B':bound,'rows':result};data=json.dumps(z,separators=(',',':')).encode();Path('all-clock-price-duals.json.gz').write_bytes(gzip.compress(data,mtime=0))
 Path('all-clock-price-summary.json').write_text(json.dumps(summary,indent=1)+'\n');print({k:{i:j for i,j in v.items()if i!='all_C_by_start'}for k,v in summary.items()});print('price proofs',sum('C'in v for v in result),'no-geometry',sum('C'not in v for v in result))
if __name__=='__main__':main()
