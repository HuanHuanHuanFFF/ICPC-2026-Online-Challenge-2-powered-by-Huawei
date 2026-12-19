from split_flow import *
import gzip,hashlib,json,sys
from pathlib import Path
from fractions import Fraction
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from type_cactus import cmp_score
def stable(x):return hashlib.sha256(x).hexdigest()
def score(P,tr,B):
 c,g,r=tr;return (100*(P.Q+g)/(P.Q+100000*(P.n-1))*exp(-c/B-r/500000))
def pack(P,B):
 n=P.n;k=P.k;w=P.w0;z=P.end
 rows=[f'{n} {P.L0} {B}']+[f'5 {x} {p} {q}'for x,p,q in zip(P.O,P.p,P.q)]
 for i in range(n):
  g=['0' if j==i else '1'for j in range(n)]
  if i<2*k and i%2==0:g[i+1]=str(1+P.gain[i//2]//1000);assert P.gain[i//2]%1000==0
  rows.append(' '.join(g))
 for i in range(n):
  r=['0.000'if j==i else '0.650'for j in range(n)]
  if i<2*k and i%2==0:r[i+1]='0.%03d'%(650-P.discount[i//2])
  rows.append(' '.join(r))
 e=[(2*i,2*i+1)for i in range(k)]+[(2*i,w)for i in range(k)]+[(2*i+1,z)for i in range(k)]+[(w,z)]
 pos=2*k-P.s;win=[(0,n-1)for v in range(2*k)]+[(pos,pos),(z,z)]
 rows+=[str(len(e))]+[f'{i+1} {j+1}'for i,j in e]+[f'{x+1} {y+1}'for x,y in win]
 raw=('\n'.join(rows)+'\n').encode();return raw
def cert(P,z,price):
 return dict(prices=price,value=z['value'],tr=z['tr'],selected=z['selected'],word=P.canonical(z['selected']),node_potential=z['net'].pot)
def main():
 P=data();a=12;f=P.priced(1,0,0,True);gain=P.priced(0,-1,0,True);cmin=f['tr'][0];cmax=gain['tr'][0];mid=(cmin+cmax)//2;H=P.Q+f['tr'][1];logs=[];active=None
 for j in range(8):
  pr=(500000,-500000*a,a*H);v=P.priced(*pr,True);hh=P.Q+v['tr'][1];logs.append(dict(H=H,tr=v['tr']))
  if hh==H:
   assert a*H<=v['tr'][0];active=v;activepr=pr;break
  H=hh
 assert cmin<=cmax;Bfile=active['tr'][0] if active else mid
 raw=pack(P,Bfile);Path('native-split-500.in.gz').write_bytes(gzip.compress(raw,mtime=0))
 cond=f['net'].toggles(f['items']);prices=[]
 for i,c in cond.items():
  gap,chosen=c;assert (i in chosen)!=(i in f['selected']) and P.direct(P.canonical(chosen))[0]==cmin+gap
  prices.append([cmin+(gap if i not in f['selected'] else 0),cmin+(gap if i in f['selected'] else 0)])
 for X in prices:assert min(X)==cmin
 midanchor=min([z for z in [f,gain,active]if z is not None and z['tr'][0]<=mid],key=lambda z: -score(P,z['tr'],mid));anchor=midanchor['tr'];H=P.Q+anchor[1];base=500000*H;logs2=[];best=midanchor;ub=None;ubrec=None;lo=None;hi=None
 for it in range(20):
  if it==0:mu=0
  elif hi is None:mu=max(2*lo if lo else 0,max(1,500000*(mid//a-H)))
  else:
   if lo is None:break
   mu=(lo+hi)//2
   if mu in (lo,hi):break
  pr=base+mu,-500000*mid,mid*H;z=P.priced(*pr,True);v=z['tr'];value0=sum(t*u for t,u in zip(pr,anchor));gap=Fraction(value0-z['value']+mu*(mid-anchor[0]),500000*mid*H);assert gap>=0
  if ub is None or gap<ub:ub=gap;ubrec=dict(mu=mu,tangent_anchor=anchor,primal_dual=cert(P,z,pr))
  if v[0]<=mid and cmp_score(v,best['tr'],P.Q,mid)>0:best=z
  if v[0]<=mid:hi=mu
  else:lo=mu
  logs2.append(dict(mu=mu,tr=v,upper_log_gap_from_anchor=[gap.numerator,gap.denominator]))
  if mu==0 and hi==0:break
 scaled_ub=score(P,anchor,mid)*exp(float(ub));baseB=score(P,best['tr'],mid);A=cert(P,active,activepr) if active else None
 out=dict(seed=787113,synthetic=True,n=P.n,k=P.k,exact_split_count=P.s,native_raw_sha256=stable(raw),native_file_bytes=len(raw),native_edges=3*P.k+1,closed_and_split_contacts='pairs[i]=[min C for chain i split at marker,min C for chain i whole before marker]. Whole true contact support is equivalent to whole-side threshold; split is sufficient, not necessarily required, for absence of A_i->B_i.',split_whole_fee_by_pair=prices,raw_floor=f['tr'],raw_gain_only=gain['tr'],cmin_cert=cert(P,f,[1,0,0]),active_iterations=logs,active_certificate=A,active_budget=Bfile if active else None,active_score=score(P,active['tr'],Bfile)if active else None,active_sets_within_pure_fee_range=sum(x[0]<=Bfile and x[1]<=Bfile for x in prices),midpoint=mid,mid_anchor=anchor,midpoint_priced_queries=logs2,mid_best=dict(tr=best['tr'],selected=best['selected'],word=P.canonical(best['selected']),score=baseB),mid_upper_example=ubrec,mid_upper_score=scaled_ub,mid_remaining_score_gap=scaled_ub-baseB,fees_for_83_of_249_sets=str(comb(P.k,P.s)),original_score_normalizer=P.Q+100000*(P.n-1))
 Path('native-split-certificates.json').write_text(json.dumps(out,indent=1)+'\n')
 print(json.dumps({k:out[k]for k in ('n','native_edges','raw_floor','raw_gain_only','active_iterations','active_budget','active_score','midpoint','mid_anchor','mid_remaining_score_gap','fees_for_83_of_249_sets')}));print('mid',out['mid_best']['tr'],out['mid_best']['score'],'upper',out['mid_upper_score'],'num query',len(logs2),'active B cond',out['active_sets_within_pure_fee_range'])
if __name__=='__main__':main()
