from owned_word_repair import *
from unary_rent import at_first_rent
def check(a,s):
 n,L,B,O,p,q,Q,G,R,E,w,sha=parse(root/'field-owned'/'raw'/s['file']);assert sha==s['input_sha'];pi=source_seed(w,E,O,p);tar=tuple(s['winner']);H=Stair(pi,tar);M=WordFlow(n,E,[(u,v,1)for v in pi for u in bits(H.pred[v])]);W=a['arc']
 r=at_first_rent(M,W,w);v=dict(file=s['file'],selected_original_arc=W,prev_unconstrained_cut_min=a['minimum_after_original_DAG_before_windows'],prev_one_partition_gave_date_witness='witness'in a,**r)
 if 'witness'in r:
  zz=physical(r['witness'],w,E,O,p,q,L,G,R);assert zz
  c,g,risk=zz;v.update(actual_native_C_Gm_Rm=zz,B=B,affordable=c<=B,true_score_if_affordable=100*(Q+g)/(Q+100000*(n-1))*exp(-c/B-risk/500000) if c<=B else None)
 return v
if __name__=='__main__':
 a=json.loads((Path(__file__).parent/'native-owned-word-repair.json').read_text());s=json.loads((root/'after-0925/adjacent-gap-frontier/native-owned-gap.json').read_text());print(json.dumps([check(x,y)for x,y in zip(a,s)],indent=2))
