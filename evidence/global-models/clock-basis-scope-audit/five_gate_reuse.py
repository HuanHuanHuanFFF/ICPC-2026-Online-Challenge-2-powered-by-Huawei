"""No search solver. Read the 132 previously sealed native feasible primal words
and move ONE known cash clock successively across adjacent original-window-legal
outsiders. Retain disjoint observation lower-bound witnesses. Same fixed B."""
import gzip,json,hashlib
from itertools import combinations
from pathlib import Path
from collections import Counter
src=Path(__file__).resolve().parent.parent/'native-clock-basis'
def parse():
 data=gzip.decompress((src/'five-clock-native-500.in.gz').read_bytes());i=iter(data.decode().splitlines());n,L,B=map(int,next(i).split());v=[tuple(map(int,next(i).split()))for _ in range(n)]
 for t in range(2*n):next(i)
 ed=[tuple(int(x)-1 for x in next(i).split())for _ in range(int(next(i)))];w=[tuple(int(x)-1 for x in next(i).split())for _ in range(n)];return hashlib.sha256(data).hexdigest(),L,B,v,ed,w
sha,L,B,V,E,W=parse();H=[1,2,3,4,5];Eset=set(E)
def fee(pi):
 l=L;v=0
 for u in pi:_,o,p,q=V[u];v+=p*l+q*o;l+=o
 return v
def legal(pi):
 n=len(W);assert sorted(pi)==list(range(n));pos={u:t for t,u in enumerate(pi)};return all(pos[u]<pos[v]for u,v in E)and all(a<=pos[u]<=b for u,(a,b)in enumerate(W))
def run():
 st=Counter();kinds=['hard_membership','true_fee_inside_hard'];book={k:{h:{}for h in H}for k in kinds}
 for row in json.loads(gzip.decompress((src/'native-closure-results.json.gz').read_bytes())):
  if 'C'not in row:continue
  st['previously_recorded_realizable_cases']+=1;pi=row['native_word'];assert legal(pi);assert row['C']==fee(pi)
  for h in H:
   for sig in(-1,1):
    p=pi.copy();s=p.index(h);c=row['C']
    while True:
     t=s+sig
     if not(0<=t<len(W)):break
     x=p[t]
     if x in H or(h,x)in Eset or(x,h)in Eset or not(W[x][0]<=s<=W[x][1]and W[h][0]<=t<=W[h][1]):break
     _,oh,ph,_=V[h];_,ox,px,_=V[x];v=c-sig*(oh*px-ox*ph)
     if (v<=B)!=(c<=B):kind='hard_membership'
     elif max(c,v)<=B and c!=v:kind='true_fee_inside_hard'
     else:kind=None
     if kind is not None and x not in book[kind][h]:
      book[kind][h][x]=dict(monitor=h,outsider=x,monitor_old_pos=s,monitor_new_pos=t,C_before=c,C_after=v,original_word=p[:])
     p[s],p[t]=p[t],p[s];s=t;c=v;st['legal_adjacent_one_clock_steps']+=1
 ret={'unchanged_native_input_sha256':sha,'B':B,'stats':dict(st),'observed_outsider_alternatives':{},'chosen':{}}
 for kind in kinds:
  g=book[kind];ret['observed_outsider_alternatives'][kind]={h:len(t)for h,t in g.items()};order=sorted(H,key=lambda h:len(g[h]))
  def visit(i,taken):
   if i==len(H):return []
   h=order[i]
   for x,y in combinations(sorted(set(g[h])-taken),2):
    opts=visit(i+1,taken|{x,y})
    if opts is not None:return [g[h][x],g[h][y]]+opts
   return None
  rows=visit(0,set());assert rows is not None;ret['chosen'][kind]=sorted(rows,key=lambda d:(d['monitor'],d['outsider']))
 return ret
def verify(ret):
 assert ret['B']==B and ret['unchanged_native_input_sha256']==sha
 out={}
 for k,l in ret['chosen'].items():
  assert len(l)==10 and Counter(a['monitor']for a in l)==Counter({u:2 for u in H})and len({a['outsider']for a in l})==10 and all(a['outsider']not in H for a in l)
  for z in l:
   p=z['original_word'];q=p.copy();s=z['monitor_old_pos'];t=z['monitor_new_pos'];assert abs(s-t)==1 and p[s]==z['monitor']and p[t]==z['outsider'];q[s],q[t]=q[t],q[s];assert legal(p)and legal(q)
   c=fee(p);v=fee(q);assert c==z['C_before']and v==z['C_after']and c!=v
   assert ((c<=B)!=(v<=B))if k=='hard_membership'else max(c,v)<=B
  out[k]=[(a['monitor'],a['outsider'])for a in l]
 return out
if __name__=='__main__':
 v=run();raw=json.dumps(v,separators=(',',':')).encode();Path('five-budget-stars.json.gz').write_bytes(gzip.compress(raw,mtime=0));v=json.loads(gzip.decompress(Path('five-budget-stars.json.gz').read_bytes()));z=verify(v);diagnostic=dict(verified_true_full_words=40,verified_stars=z,step_counts=v['stats'],encountered_alternative_counts=v['observed_outsider_alternatives']);Path('five-budget-star-replay.json').write_text(json.dumps(diagnostic,indent=1)+'\n');print(diagnostic)
