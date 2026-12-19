from pathlib import Path
import gzip,json,subprocess as sp,sys,tempfile
from fractions import Fraction as F
from itertools import combinations
from audit import tiny,bill,write
from bands_audit import patch
def small(exe,total=96):
 counts={'cases':total,'physical_paid':0,'positives_at_chosen_price':0,'winning_extreme_ratios_checked':0}
 with tempfile.TemporaryDirectory(prefix='cf-price-') as tmp:
  tmp=Path(tmp)
  for seed in range(total):
   n=5+seed%8;wmax=1+seed%4;p,J,L,B,S,R,E,W=tiny(n,9181000+seed);src=tmp/'x.in';root=tmp/'x.out';write(src,J,L,B,S,R,E,W);root.write_text(' '.join(str(x+1) for x in p)+'\n')
   num,den=[(0,1),(1,2),(1,1),(2,1),(16,1),(7,5)][seed%6]
   r=json.loads(sp.check_output([exe,src,root,str(wmax),str(num),str(den)]))
   base=bill(p,J,L,S,R,E,W);X=sum(t[0] for t in J)+base[2]
   if X==0:continue
   moves=[(a,b,w) for w in range(1,wmax+1) for a in range(n-w+1) for b in range(a+w,n-w+1)]
   supports={x:set(range(x[0],x[0]+x[2]))|set(range(x[1],x[1]+x[2])) for x in moves};ls=[];us=[];npos=ns=anyg=anys=0
   groups=[(x,) for x in moves]+[(x,y) for x,y in combinations(moves,2) if not supports[x]&supports[y]]
   for v in groups:
    z=bill(patch(p,v),J,L,S,R,E,W)
    if not z[0]:continue
    h=500000*(z[2]-base[2])-X*(z[3]-base[3]);c=z[1]-base[1]
    tp=den*B*h-num*500000*X*c>0
    if len(v)==1:anys+=tp
    else:anyg+=tp
    if z[1]>B:continue
    counts['physical_paid']+=1
    if not tp:continue
    counts['positives_at_chosen_price']+=1
    if len(v)==1:ns+=1
    else:npos+=1
    if c>0:ls.append(F(h,c))
    if c<0:us.append(F(h,c))
   assert (ns,npos)==(r['single_positive_tangent'],r['positive_tangent']) and (anys,anyg)==(r['geometry_single_positive_tangent_ignoring_B'],r['geometry_positive_tangent_ignoring_B']), (seed,r)
   for v,func,k in [(ls,max,'lower_violated_ratio'),(us,min,'upper_violated_ratio')]:
    rr=r[k];assert (func(v) if v else None)==(F(rr['h'],rr['abs_dC']) if rr else None);counts['winning_extreme_ratios_checked']+=bool(v)
 return counts
def summary():
 ps=lambda path:{x['case']:x for x in map(json.loads,gzip.open(path,'rt'))};lo=ps('price-0-dev.jsonl.gz');hi=ps('price-16-dev.jsonl.gz');ref=ps('all-phases-width4-dev.jsonl.gz');out=[]
 for c,r in sorted(ref.items()):
  a,b=lo[c],hi[c];assert a['upper_violated_ratio'] is None and b['lower_violated_ratio'] is None
  assert r['single_positive_tangent']==r['positive_tangent']==0;v=a['lower_violated_ratio'];u=b['upper_violated_ratio'];assert u
  lb=F(r['B']*v['h'],500000*r['X']*v['abs_dC']) if v else F(0);ub=F(r['B']*u['h'],500000*r['X']*u['abs_dC'])
  assert lb<=1<=ub and ub<16
  out.append({'case':c,'interval_exact':[str(lb),str(ub)],'left':float(lb),'right':float(ub),'lower_witness':v,'upper_witness':u})
 return out
if __name__=='__main__':
 h=small(sys.argv[1]);print(h);Path('price-audit.json').write_text(json.dumps({'small':h,'native_prices':summary()},sort_keys=True,indent=2)+'\n')
