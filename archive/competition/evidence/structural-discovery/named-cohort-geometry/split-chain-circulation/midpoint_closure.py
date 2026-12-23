from split_flow import *
import sys,json
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from type_cactus import cmp_score
def upperlog(A,B):
 # Exact rational upper on log(A/B) for any positive rational A/B.
 if A==B:return Fraction(0)
 z=Fraction(abs(A-B),A+B);v=z;lo=Fraction(0);z2=z*z;K=12
 for i in range(K):lo+=2*v/(2*i+1);v*=z2
 return lo+2*v/((2*K+1)*(1-z2)) if A>B else -lo
def solve():
 Z=json.loads(Path('native-split-certificates.json').read_text());P=data();B=Z['midpoint'];U=Z['mid_upper_example'];raw=U['primal_dual'];ac,mg,ar=raw['prices'];a=U['tangent_anchor'];b=Z['mid_best']['tr'];T=set(raw['selected']);base=raw['tr'];h=P.Q+a[1];D=500000*B*h;k=P.k
 gap=upperlog(h,P.Q+b[1])-Fraction(a[0]-b[0],B)-Fraction(a[2]-b[2],500000)
 CUT=sum(z*w for z,w in zip((ac,mg,ar),a))+U['mu']*(B-a[0])+D*gap
 cut=CUT.numerator//CUT.denominator;ticket=cut-raw['value'];assert ticket>=0
 A=sorted(set(P.pa));Ax={x:i+1 for i,x in enumerate(A)};Bv=sorted(set(P.pb));Bx={x:len(A)+2+i for i,x in enumerate(Bv)};phi=raw['node_potential'];dir=[-1 if i in T else 1 for i in range(k)]
 rent=[dir[i]*(ac*P.unary[i]-mg*P.gain[i]+ar*P.discount[i]+phi[Ax[P.pa[i]]]-phi[Bx[P.pb[i]]])for i in range(k)];assert min(rent)>=0;free=sorted((z,i)for i,z in enumerate(rent)if z<=ticket)
 K=[[P.e[0]*(min(P.pa[i],P.pa[j])+min(P.pb[i],P.pb[j]))for j in range(k)]for i in range(k)]
 lin=[dir[i]*(P.unary[i]+sum(K[i][j]for j in T if j!=i)) for i in range(k)]
 cnt=Counter();best=tuple(b);bestset=tuple(Z['mid_best']['selected']);choices=[];tie=0
 def rec(start,spent,bal,c,g,r):
  nonlocal best,bestset,tie
  cnt['partial_masks']+=1
  if cnt['partial_masks']>500000:raise RuntimeError('pre-set short cap')
  if bal==0:
   cnt['right_volume_masks']+=1
   if c<=B:
    cnt['also_hard_budget']+=1
    if ac*c+mg*g+ar*r<=cut:
     cnt['also_tangent_cut']+=1;score=cmp_score((c,g,r),best,P.Q,B)
     if score>=0:
      if score>0:best=(c,g,r);bestset=tuple(sorted(T.symmetric_difference(choices)));tie=0
      tie+=1
  for z in range(start,len(free)):
   w,i=free[z]
   if spent+w>ticket:break
   di=dir[i];dc=lin[i]+sum(di*dir[j]*K[i][j]for j in choices)
   choices.append(i);rec(z+1,spent+w,bal+di,c+dc,g-di*P.gain[i],r+di*P.discount[i]);choices.pop()
 rec(0,0,0,*base);word=P.canonical(bestset);assert P.direct(word)==best and best[0]<=B
 def sc(v):return (100*(P.Q+v[1])/(P.Q+100000*(P.n-1))*exp(-v[0]/B-v[2]/500000))
 ret=dict(same_arithmetic_midpoint=B,all_split_subsets=str(comb(k,P.s)),upper_log_uses_12_atanh_pairs=True,additional_priced_flows=0,item_rent_floor_cut=ticket,raw_tangent_cut=cut,residual_item_rents=rent,num_positive_item_rents=sum(w>0 for w in rent),num_flip_eligible_items=len(free),stats=cnt,orig_witness=b,score_before=sc(b),certified_best=best,certified_score=sc(best),num_equal_optimal_split_subsets=tie,selected=bestset,word=word,slack=B-best[0],priced_mid_seed_to_final_hamming=len(T.symmetric_difference(bestset)),native_sha256=Z['native_raw_sha256'],note='Stored .in.gz has the engineered active B; replace only the header B by same_arithmetic_midpoint for this second native instance.')
 Path('midpoint-exact.json').write_text(json.dumps(ret,indent=1)+'\n');print({k:v for k,v in ret.items()if k not in ('word','selected','residual_item_rents')})
if __name__=='__main__':solve()
