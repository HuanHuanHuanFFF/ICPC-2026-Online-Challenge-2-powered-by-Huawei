"""Numerical optimizer suggests; integer/decimal arithmetic certifies the negative claim."""
from pathlib import Path
import csv,json,hashlib,itertools
from decimal import Decimal as D,ROUND_HALF_EVEN
import numpy as np
from scipy.optimize import linprog,minimize
H=Path(__file__).resolve().parent;S=H.parent/'closed-loop-panel/archive-first-family/balanced-126.csv'
def main():
 rr=list(csv.DictReader(S.open()));assert len(rr)==126 and all(x['output_legal']==x['process_within_caps']=='1'for x in rr);fam=sorted({x['family']for x in rr});offs={r['name']:D(r['online_total_points'])for r in rr};ids={r['name']:int(r['online_submission_id'])for r in rr};ns=sorted(offs,key=ids.get)
 Z={(r['name'],r['family']):D(r['local_original_score'])for r in rr};U=10**9
 z={k:int((v*U).quantize(D(1),rounding=ROUND_HALF_EVEN))for k,v in Z.items()};assert len(z)==126 and len(ns)==21 and len(fam)==6
 diff=lambda i,j:[z[i,f]-z[j,f]for f in fam]
 def pairs(N,cut):
  return[(i,j)if offs[i]>offs[j]else(j,i)for i,j in itertools.combinations(N,2)if offs[i]!=offs[j]and abs(offs[i]-offs[j])>=cut]
 res=dict(data=S.name,sha=hashlib.sha256(S.read_bytes()).hexdigest(),families=fam,chronological_sources=ns,tests={})
 for threshold in map(D,['0','0.10','0.25','0.50']):
  pp=pairs(ns,threshold);C=np.array([diff(i,j)for i,j in pp],dtype=float)/U;k=len(pp)
  primal=linprog([0]*6+[-1],A_ub=np.c_[-C,np.ones(k)],b_ub=np.zeros(k),A_eq=[[1]*6+[0]],b_eq=[1],bounds=[(0,None)]*6+[(None,None)],method='highs');assert primal.success
  dual=linprog([0]*k+[1],A_ub=np.c_[C.T,-np.ones(6)],b_ub=np.zeros(6),A_eq=[[1]*k+[0]],b_eq=[1],bounds=[(0,None)]*k+[(None,None)],method='highs');assert dual.success and abs(primal.x[-1]-dual.x[-1])<1e-7
  a=dict(pairs=k,primal_raw_margin=primal.x[-1],dual_raw_margin=dual.x[-1],candidate_primal=primal.x[:-1].tolist())
  if primal.x[-1]<0:
   coeff=np.maximum(dual.x[:-1],0)
   for mult in (10,20,50,100,200,500,1000,2000,5000,10000,100000,1000000):
    c=[int(round(v*mult))for v in coeff];s=sum(c); vec=[sum(c[q]*diff(*pp[q])[i]for q in range(k))for i in range(6)];upper=max(vec)+s
    if s>0 and upper<0 and -upper/(s*U)>=.97*-dual.x[-1]:break
   assert upper<0
   a['integer_certificate']=dict(weights=[dict(w=v,better=pp[i][0],worse=pp[i][1],observed_official_gap=str(offs[pp[i][0]]-offs[pp[i][1]]))for i,v in enumerate(c)if v],integer_weighted_family_differences_1e9=vec,outward_error_per_family_1e9=s,certified_bad_margin_at_least=-upper/(s*U),certified_radius_per_source_points=-upper/(2*s*U))
  res['tests'][str(threshold)]=a
 # Standardize each family using first-14 means and population SD; scale output similarly, pair mean squared loss.
 train,test=ns[:14],ns[14:]; X=np.array([[float(Z[n,f])for f in fam]for n in ns]);Y=np.array([float(offs[n])for n in ns]);mu=X[:14].mean(0);sd=X[:14].std(0);assert min(sd)>0;T=(X-mu)/sd;V=(Y-Y[:14].mean())/Y[:14].std();ix=list(itertools.combinations(range(14),2));A=np.vstack([T[i]-T[j]for i,j in ix]);b=np.array([V[i]-V[j]for i,j in ix]);u=np.ones(6)/6;fit=minimize(lambda w:np.mean((A@w-b)**2)+.05*sum((w-u)**2),u,jac=lambda w:2*A.T@(A@w-b)/len(b)+.1*(w-u),method='SLSQP',bounds=[(0,1)]*6,constraints=[{'type':'eq','fun':lambda w:w.sum()-1,'jac':lambda w:np.ones(6)}],options={'ftol':1e-13});assert fit.success
 def measure(scores):
  ans={}; lookup=dict(zip(ns,scores))
  for c in map(D,['0','0.10','0.25','0.50']):
   it=pairs(test,c);ans[str(c)]={'n':len(it),'wins':sum(lookup[i]>lookup[j]+1e-12 for i,j in it).__int__(),'ties':sum(abs(lookup[i]-lookup[j])<=1e-12 for i,j in it).__int__()}
  return ans
 res['future_seven']=dict(train=train,test=test,train_family_stds=sd.tolist(),weights=fit.x.tolist(),fit=measure(T@fit.x),uniform_raw=measure(X@u),uniform_normalized=measure(T@u))
 (H/'result.json').write_text(json.dumps(res,indent=2)+'\n')
if __name__=='__main__':main()
