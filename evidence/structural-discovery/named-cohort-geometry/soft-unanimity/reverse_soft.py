"""Independent original-suffix recurrence; no forward SoftHull, abstract-prefix logic or its complete-path price oracle."""
import json,sys
from pathlib import Path
from functools import lru_cache
from collections import Counter
root=Path(__file__).resolve().parents[2];sys.path.insert(0,str(root));sys.path.insert(0,str(root/'after-0925/adjacent-gap-frontier'))
from owned_field import parse
from gap_language import source_seed
def ids(S):
 while S:q=S&-S;v=q.bit_length()-1;yield v;S-=q
def replay(rec,out):
 n,L,B,O,p,q,Q,G,R,E,w,sha=parse(root/'field-owned/raw'/rec['file']);assert sha==out['sha'];A=source_seed(w,E,O,p);T=tuple(rec['winner']);ta={v:i for i,v in enumerate(T)};full=(1<<n)-1;suc=[0]*n;D=[0]*n
 for i,v in enumerate(A):
  for j in A[i+1:]:
   if ta[v]<ta[j]:suc[v]|=1<<j
 for u,v in E:D[u]|=1<<v
 def one(t):
  K=t['k'];c,g,r=t['raw_witness'];H=Q+g;M=(500000*H,-500000*B,B*H)if t['all_within_B']else(1,0,0)
  slope=lambda a,b,d:M[0]*a+M[1]*b+M[2]*d
  @lru_cache(None)
  def choices(S,debt):
   pos=n-S.bit_count()-1
   if pos<0:return ()
   return tuple((v,(suc[v]&~S).bit_count())for v in range(n)if not(S>>v&1)and w[v][0]<=pos<=w[v][1]and not D[v]&~S and (suc[v]&~S).bit_count()<=K-debt)
  cur={(0,-1,0):(1,0,0,0,1,None)};PS={0:0};num=0
  for _ in range(n):
   nxt={}
   for (S,tail,debt),(count,lo,hi,pr,co,p2)in cur.items():
    for v,dk in choices(S,debt):
     T=S|1<<v;k=T,v,debt+dk;PS[T]=PS[S]+p[v];dc=L*p[v]+q[v]*O[v]+PS[S]*O[v];dg=0 if tail<0 else G[v][tail];dr=0 if tail<0 else R[v][tail]
     delta=slope(dc,dg,dr);vpr=pr+delta;vp2=None if p2 is None else p2+delta;old=nxt.get(k);num+=1
     if old is None:nxt[k]=(count,lo+dc,hi+dc,vpr,co,vp2)
     else:
      nc,l,h,mp,eq,mp2=old;distinct=sorted(set(v for v in (vpr,vp2,mp,mp2)if v is not None));nxt[k]=nc+count,min(l,lo+dc),max(h,hi+dc),min(mp,vpr),co if vpr<mp else (eq if vpr>mp else eq+co),distinct[1] if len(distinct)>1 else None
   cur=nxt
  hist=Counter()
  for (S,tt,dd),v in cur.items():assert S==full;hist[dd]+=v[0]
  lo=min(x[1]for x in cur.values());hi=max(x[2]for x in cur.values());mp=min(x[3]for x in cur.values());eq=sum(v[4]for v in cur.values()if v[3]==mp)
  assert {str(k):str(v)for k,v in hist.items()}==t['original_schedule_count_by_exact_spend']and lo==t['raw_Cmin']and hi==t['raw_Cmax']
  pi=t['winner'];Otot=L;cnt=gain=risk=0
  for j,v in enumerate(pi):
   cnt+=Otot*p[v]+O[v]*q[v];Otot+=O[v]
   if j:gain+=G[pi[j-1]][v];risk+=R[pi[j-1]][v]
  assert (cnt,gain,risk)==(c,g,r) and slope(c,g,r)==mp and eq==1
  runner=min((v for z in cur.values()for v in (z[3],z[5])if v is not None and v>mp),default=None)
  if not t['all_within_B']:assert lo<=B and (runner is None or B<runner)
  return dict(k=K,independent_reverse_transitions=num,independent_exact_count_by_spend={str(k):str(v)for k,v in sorted(hist.items())},all_true_C_extrema_reproduced=True,mode='true tangent'if t['all_within_B']else'no second native invoice fits hard B',min_price_ways=eq,price=mp,next_distinct_native_price=runner)
 return dict(file=rec['file'],replay=[one(t)for t in out['trials']if 'skip'not in t])
if __name__=='__main__':
 first=json.loads((root/'after-0925/adjacent-gap-frontier/native-owned-gap.json').read_text());second=json.loads(Path('owned-soft.json').read_text());print(json.dumps([replay(a,b)for a,b in zip(first,second)],indent=2))
