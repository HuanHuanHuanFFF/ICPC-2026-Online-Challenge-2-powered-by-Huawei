import json,gzip,hashlib
from pathlib import Path
from collections import Counter
from itertools import combinations
from clock_basis import Basis,det,pairfee
from cut_clock import ClockCut
from literal_native_dp import DP
from native_fixture import make,save_native
def legal(pi,E,W):
 assert sorted(pi)==list(range(len(W)));a={u:j for j,u in enumerate(pi)};return all(a[u]<a[v]for u,v in E)and all(s<=a[u]<=t for u,(s,t)in enumerate(W))
def intervals(ss):
 result=[]
 for x in sorted(ss):
  if result and result[-1][-1]+1==x:result[-1][-1]=x
  else:result.append([x,x])
 return result
def main():
 V,E,W,H,bands,template,Q,R=make();n=len(V);c0=sum(41*p+(1+i*29%73)*o for i,(o,p)in enumerate(V));B=Basis(V,E);assert B.chain==H and not B.H
 assert legal(template,E,W)and B.value(template)==pairfee(V,template);ar=DP(V,E,W,H,c0)
 results=[];groups={};configs=[]
 for typ,word in [('unmarked',[]),('mixed-three',Q),('two-external',R)]:
  routes=[(0,[[u]for u in H],None)]if not word else ([(0,[Q]+[[u]for u in H[2:]],0)]if typ=='mixed-three'else[(g,[[u]for u in H[:g]]+[R]+[[u]for u in H[g:]],g)for g in range(6)])
  lo,hi=(max(W[u][0]-i for i,u in enumerate(word)),min(W[u][1]-i for i,u in enumerate(word)))if word else(0,-1)
  groups[typ]={'labels':word,'raw_possible_start_range':[lo,hi]if word else None}
  for gap,bs,which in routes:
   root=ClockCut(W,E,bs,B.U,B.offset+c0);dp=ar.prepare(word,gap if typ=='two-external'else None)
   configs.append(dict(type=typ,gap=gap,closure_feasible=root.ok,closure_nodes=len(root.K.G),unforced_closure_nodes=len(root.free)if root.ok else None))
   for s in [None]+list(range(lo,hi+1)):
    x=root.solve(which if s is not None else None,s);exact=ar.run(dp,s)
    assert (x is None)==(exact is None),(typ,gap,s,exact)
    row=dict(type=typ,gap=gap,clock=s)
    if x:
     c,loc,pi=x;assert c==exact==c0+pairfee(V,pi)==c0+B.value(pi)and legal(pi,E,W),(typ,gap,s,c,exact)
     if word:
      z=pi.index(word[0]);assert list(pi[z:z+len(word)])==word and(s is None or z==s)
      if typ=='two-external':assert sum(pi.index(u)<z for u in H)==gap
     row.update(C=c,clock_vector=loc,native_word=pi)
    results.append(row)
 anchored=[p['C']for p in results if p['type']=='mixed-three'and p['clock']is not None and 'C'in p];budget=(min(anchored)+max(anchored))//2;assert min(anchored)<budget<max(anchored)
 for typ,vals in groups.items():
  rows=[p for p in results if p['type']==typ and 'C'in p and p['clock']is not None];s={r['clock']for r in rows};a={r['clock']for r in rows if r['C']<=budget}
  vals.update(geometric_starts=intervals(s),affordable_starts=intervals(a),geometry_count=len(s),affordable_count=len(a),overall_minimum=min((p['C']for p in results if p['type']==typ and 'C'in p),default=None))
  if typ=='two-external':vals['possible_insertion_gaps']=[p['gap']for p in results if p['type']==typ and p['clock']is None and 'C'in p]
 evidence=json.dumps(results,separators=(',',':')).encode();Path('native-closure-results.json.gz').write_bytes(gzip.compress(evidence,mtime=0))
 h=save_native(V,E,W,budget);nq=sum(1 for p in results if 'C'in p)
 out={'n':n,'zero_based_landmarks':H,'max_antichain':1+max(len(s)for s in bands),'distinct_native_profiles':len(set(V)),'raw_dag_arrows':len(E),'raw_input_uncompressed_sha256':h,'bare_static_quotes_before':B.base,'remaining_static_quotes':B.paid,'slope_component_counts':[len(B.groups[h])for h in H],'weighted_gains':[B.gain[u]for u in H],'native_c0':c0,'basis_intercept':B.offset,'hard_B':budget,'native_template':template,'groups':groups,'conditional_cut_and_dp_cases':len(results),'realizable_conditional_cases':nq,'infeasible_conditional_cases':len(results)-nq,'configs':configs,'native_records_uncompressed_sha256':hashlib.sha256(evidence).hexdigest()}
 Path('five-clock-summary.json').write_text(json.dumps(out,indent=1)+'\n');print({k:v for k,v in out.items()if k not in ('native_template','configs')})
if __name__=='__main__':main()
