from pathlib import Path
import argparse,itertools,json,subprocess as sp,tempfile,random
from audit import tiny,write,bill,score,pressure
def patch(pi,moves):
 p=pi[:]
 for a,b,w in moves:p[a:a+w],p[b:b+w]=p[b:b+w],p[a:a+w]
 return p
def rawaudit(d,bin,seed,wmax):
 n=4+seed%10;p,J,L,B,S,R,E,W=tiny(n,23190000+seed);src=d/'g.in';q=d/'p.out';write(src,J,L,B,S,R,E,W);q.write_text(' '.join(str(i+1) for i in p)+'\n')
 prof=json.loads(sp.check_output([bin,src,q,str(wmax)]));Q=sum(j[0] for j in J);base=bill(p,J,L,S,R,E,W);X=Q+base[2];sc=score(base,Q,n,B)
 moves=[(a,b,w) for w in range(1,wmax+1) for a in range(n-w+1) for b in range(a+w,n-w+1)]
 support={x: set(range(x[0],x[0]+x[2]))|set(range(x[1],x[1]+x[2])) for x in moves}
 r={'pairs':0,'geometry':0,'paid':0,'pos':0,'tpos':0,'both_badD':0,'budget_gain':0,'mixed_width_pos':0,'nonintegral_phase_pos':0}
 best=single=0;cnt=0;ts=0;bases={}
 for x in moves:
  z=bill(patch(p,[x]),J,L,S,R,E,W);bases[x]=z
  if z[0] and z[1]<=B:
   sg=score(z,Q,n,B)-sc;single=max(single,sg);cnt+=sg>1e-11
   ts+=X>0 and B*500000*(z[2]-base[2])-X*(500000*(z[1]-base[1])+B*(z[3]-base[3]))>0
 assert abs(prof['single_gain']-single)<1e-10 and prof['single_positive']==cnt
 if X:assert ts==prof['single_positive_tangent']
 for x,y in itertools.combinations(moves,2):
  if support[x]&support[y]:continue
  r['pairs']+=1;z=bill(patch(p,[x,y]),J,L,S,R,E,W)
  if not z[0]:continue
  r['geometry']+=1
  if z[1]>B:continue
  r['paid']+=1;v=score(z,Q,n,B)-sc
  if X and B*500000*(z[2]-base[2])-X*(500000*(z[1]-base[1])+B*(z[3]-base[3]))>0:r['tpos']+=1
  if v<=1e-11:continue
  r['pos']+=1;best=max(best,v)
  if not bases[x][0] or not bases[y][0]:r['both_badD']+=1
  if bases[x][1]>B or bases[y][1]>B:r['budget_gain']+=1
  if x[2]!=y[2]:r['mixed_width_pos']+=1
  if x[2]==y[2] and len({u%x[2] for u in (x[0],x[1],y[0],y[1])})!=1:r['nonintegral_phase_pos']+=1
 assert abs(best-prof['gain'])<1e-10 and r['pos']==prof['positive'] and r['both_badD']==prof['dag_rescue_positive'] and r['budget_gain']==prof['budget_rescue_positive'],(seed,r,prof)
 if X:assert r['tpos']==prof['positive_tangent'],(seed,r,prof)
 return r
if __name__=='__main__':
 ap=argparse.ArgumentParser();ap.add_argument('binary');ap.add_argument('out');ap.add_argument('--seeds',type=int,default=145);a=ap.parse_args()
 res={}
 with tempfile.TemporaryDirectory(prefix='cf-bands-audit-')as t:
  for k in range(a.seeds):
   x=rawaudit(Path(t),a.binary,k,1+k%4)
   for nm,val in x.items():res[nm]=res.get(nm,0)+val
 res['cases']=a.seeds;Path(a.out).write_text(json.dumps(res,indent=2,sort_keys=True)+'\n');print(res)
