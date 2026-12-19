from word_flow import *
from pathlib import Path
from math import exp
import json
sys.path.insert(0,str(root/'after-0925'/'unanimity-staircase'));sys.path.insert(0,str(root/'after-0925'/'adjacent-gap-frontier'))
from staircase import Stair
from landmarks import schedule,physical
from gap_language import source_seed
from ordered_blocks import OrderedBlocks
from owned_field import parse
def dated_part(vs,offset,w,arrows):
 k=len(vs)
 if not k:return ()
 m={u:i for i,u in enumerate(vs)};win=[(max(0,w[u][0]-offset),min(k-1,w[u][1]-offset))for u in vs];E=[(m[a],m[b])for a,b in arrows if a in m and b in m]
 x=schedule(win,E)
 return None if x is None else tuple(vs[i]for i in x)
def case(src):
 n,L0,B,O,p,q,Q,G,R,D,w,sha=parse(root/'field-owned'/'raw'/src['file']);assert sha==src['input_sha'];pi=source_seed(w,D,O,p);tar=tuple(src['winner']);H=Stair(pi,tar);ar=[(u,v)for v in pi for u in bits(H.pred[v])];M=WordFlow(n,D,[(u,v,1)for u,v in ar]);eds=sorted(((-2*G[u][v]+25*R[u][v],u,v)for u in pi for v in pi if u!=v and H.event(u,v)is None))[:32];picked=None
 for z,(_,u,v)in enumerate(eds):
  S=OrderedBlocks(w,D,[(u,v)])
  if S.valid:
   s=S.extrema()[0];geom=S.witness(s);assert geom and (u,v) in set(zip(geom,geom[1:]));picked=u,v,z,geom;break
 out=dict(file=src['file'],sha=sha,initial_anti_unanimity_scanned=z+1)
 if not picked:out['claim']='no original geometric candidate among first 32';return out
 u,v,z,geom=picked;raw=M.solve([u,v],dates=w);assert raw;x=raw['geometry_word'];t=raw['word_start'];le=x[:t];ri=x[t+2:];left=dated_part(le,0,w,ar);right=dated_part(ri,t+2,w,ar);e0=raw['lower']
 args=w,D,O,p,q,L0,G,R;po=H.x
 if H.pred[v]>>u&1:a,b=u,v;u0=0
 else:a,b=v,u;u0=1
 pure=(H.succ[a]&H.pred[b]).bit_count()+u0;native=physical(geom,*args)
 out.update(arc=(u,v),raw_milligain=G[u][v],raw_millirisk=R[u][v],unweighted_protected_comparisons=len(ar),minimum_without_protecting_raw_DAG=pure,minimum_after_original_DAG_before_windows=e0,mandatory_extra_vs_unprotected=pure!=e0,raw_window_geometry_witness_exists=True,raw_window_geometry_unoptimized_private_C=native[0],raw_original_B=B,all_open_cut_word_native_start=t,all_open_cut_word_passes_raw_dates=raw['witness_respects_raw_dates'])
 if left is None or right is None or any(not w[z][0]<=t+k<=w[z][1]for k,z in enumerate((u,v))):
  out['claim']='exact protected-DAG lower, cannot certify price under original dates from this mincut partition; raw geometry alone is feasible';return out
 word=left+(u,v)+right;val=physical(word,*args);assert val and M.value(word)==e0
 C,g,r=val
 out.update(claim='cut value attained with all original dates',actual_witness_fee_gain_risk=val,hard_B_witness=C<=B,actual_witness_score_if_affordable=100*(Q+g)/(Q+100000*(n-1))*exp(-C/B-r/500000) if C<=B else None,new_unanimity_violations=e0,witness=word)
 return out
if __name__=='__main__':print(json.dumps([case(s)for s in json.loads((root/'after-0925/adjacent-gap-frontier/native-owned-gap.json').read_text())],indent=2))
