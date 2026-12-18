"""Score-decomposition review only: one old certified 736-row neighborhood. All score signs/weight endpoints are rationally enclosed; no new solver or CF runs."""
from fractions import Fraction as F
from collections import Counter
import sys,contextlib,io,json
from verify_T627_all_true_pin_fourcuts import audit
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
from verify_T541_true_scores import sign_bounds
def run(T):
 P=next(x['root']for x in T if x['case']=='dev3-mix500');g=graph('mix',500);C,T0,E,*_=evaluate(g,P);B=g[2]
 with contextlib.redirect_stdout(io.StringIO()):_,rows,_=audit(T)
 ct=Counter();saves=[];uppers=[];ER=[];qonly=[];r0=[]
 for raw,(c,t,e),cut,_ in rows:
  dc,dt,de=c-C,t-T0,e-E;tri=((dt>0)-(dt<0),(dc<0)-(dc>0),(de<0)-(de>0));ct[tri]+=1;ER.append((de,cut));assert dt!=0 and dc!=0 and de>0
  lo,hi=sign_bounds(t,0,0,T0,0,0,B,6);ratio=sorted((lo*B/dc,hi*B/dc));(uppers if dc<0 else saves).append((*ratio,cut));r0.append((lo-F(dc,B),hi-F(dc,B),cut));assert hi-F(dc,B)<0
  if dt>0:qonly.append((dt,dc,de,cut))
  for coeff in (F(18,1000),F(529,100)):assert hi-coeff*dc/B<0
 assert ct=={(-1,-1,-1):674,(-1,1,-1):61,(1,-1,-1):1}and len(rows)==736 and min(ER)[0]==56 and max(ER)[0]==3242
 # At risk weight zero these are all inequalities log(T/T0)-alpha*dC/B<0. As risk everywhere worsens, the same open alpha interval works for every nonnegative risk coefficient.
 s=max(saves,key=lambda x:x[0]);u=min(uppers,key=lambda x:x[1]);assert all(a[1]<s[0]for a in saves if a!=s)and all(a[0]>u[1]for a in uppers if a!=u)
 assert s[2]==(28,370,1,138,147)and u[2]==(358,365,1,372,14)
 best=max(r0,key=lambda x:x[0]);assert all(b[1]<best[0]for b in r0 if b!=best)
 assert qonly==[(3662,46475724296,1934,(28,370,1,138,147))]
 print('integer signs for quality,cheapness,low-risk:',dict(ct));print('risk worsens across all, range in thousands',min(ER),max(ER),'single quality gain',qonly)
 print('risk erased: exact lower/upper alpha thresholds for all 736 losses, intervals display decimal approximations',s[2],float(s[0]),float(s[1]),u[2],float(u[0]),float(u[1]))
 print('risk erased/no fee deformation official alpha=1 best still loses log',best[2],float(best[0]),float(best[1]));print('all nonnegative risk coefficients and 0.018<=alpha<=5.29: strict by rational endpoint checks')
if __name__=='__main__':
 with open(sys.argv[1],encoding='utf-8-sig')as f:run([json.loads(x)for x in f if x.strip()])
