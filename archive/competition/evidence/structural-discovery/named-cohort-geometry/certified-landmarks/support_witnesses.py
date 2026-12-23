"""Replay both actual native words behind every strict static-tariff impossibility witness."""
from dense_replay import D,read,tr
from designed_500 import event_model,Frontier,Debt
from hashlib import sha256
import json
def run():
 args,Q,B,stats=read();G=json.loads((D/'native-hybrid-500.json').read_text());V=json.loads((D/'native-hybrid-independent.json').read_text());P=event_model(args[0],args[1]);A=Frontier(*args,P,P.chain()['chain']);N=Debt(A);alll,back,_=N.labels(12*370)
 native={(c,g,r):d for c,g,r,d in alll};out=[];pool={}
 for rec in V['two_native_schedule_convex_witnesses']:
  j=rec['budget_ticks'];x=G['capacities'][j];C,Gm,Rm=x['best_native_C_Gm_Rm'];assert x['tied_distinct_final_triples']==1
  A=tuple(rec['native_earlier']);BB=tuple(rec['native_later']);a,b,t=rec['mix_integer_weights'];assert a>0 and b>0 and t==a+b
  assert a*A[0]+b*BB[0]==t*C and a*A[1]+b*BB[1]>t*Gm and a*A[2]+b*BB[2]<=t*Rm
  keys=[]
  for v in [A,BB]:
   pi=back(native[v],v[2]);assert tr(pi,args)==v;hs=sha256(','.join(map(str,pi)).encode()).hexdigest();pool[hs]=list(pi);keys.append(hs)
  out.append(dict(ticks=j,true_original_optimum=x['winner_id'],strict_witness_ids=keys,weighted_fee_equal=True,weighted_risk_no_greater=True,weighted_milligain_strictly_higher=True))
 return dict(certificate=out,new_witness_words=pool)
if __name__=='__main__':print(json.dumps(run(),indent=2))
