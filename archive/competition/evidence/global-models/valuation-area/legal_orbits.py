from area_rank import *
from pathlib import Path
import sys,json,hashlib
root=Path(__file__).resolve().parents[2];sys.path.insert(0,str(root));sys.path.insert(0,str(root/'after-0925/adjacent-gap-frontier'))
from owned_field import parse
from gap_language import source_seed
def one(name):
 n,L,B,O,p,q,Q,G,R,E,w,sha=parse(root/'field-owned/raw'/name);base=source_seed(w,E,O,p);out=[];proved=[]
 for m in (4,8,16,32):
  # Exactly four evenly spaced deterministic physical starts with the whole slice fitting.
  for j in range(4):
   start=(n-2*m+1)*j//3;seats=tuple(start+2*i for i in range(m));members=tuple(base[t]for t in seats);F=Gauge([(O[u],p[u])for u in members]);summary=[]
   for pi in (F.maxword,F.maxword[::-1]):
    counts=Counter();costs=[];words=[]
    for y in rotations(pi):
     word=list(base)
     for t,i in zip(seats,y):word[t]=members[i]
     pos={v:t for t,v in enumerate(word)};cal=all(l<=pos[v]<=r for v,(l,r)in enumerate(w));dag=all(pos[u]<pos[v]for u,v in E);time=L;C=0
     for u in word:C+=time*p[u]+O[u]*q[u];time+=O[u]
     counts['dates']+=cal;counts['arrows']+=dag;counts['fee']+=C<=B;counts['all']+=(cal and dag and C<=B);costs.append(C)
     words.append(hashlib.sha256(','.join(map(str,word)).encode()).hexdigest())
    summary.append(dict(counts=dict(counts),avgC=[sum(costs),m],witnesses_hash=hashlib.sha256(''.join(words).encode()).hexdigest()))
   cert=dict(m=m,start=start,area=[F.E.numerator,F.E.denominator],area_div_B=float(F.E/B),both_orbits_fully_original_legal=all(z['counts']['all']==m for z in summary),orbit_summary=summary)
   if cert['both_orbits_fully_original_legal']:
    assert Fraction(*summary[0]['avgC'])-Fraction(*summary[1]['avgC'])==2*F.E
    if F.E:proved.append(cert)
   out.append(cert)
 return dict(file=name,sha=sha,base_hash=hashlib.sha256(','.join(map(str,base)).encode()).hexdigest(),sixteen_predetermined_slices=out,num_certified_positive_slices=len(proved),largest_certified_full_domain_uniform_error_bound=max((z['area_div_B']for z in proved),default=0))
if __name__=='__main__':
 rs=[one(n)for n in ('wide-dag-0.in','narrow-zip-0.in')];Path('owned-legal-orbits.json').write_text(json.dumps(rs,indent=1)+'\n');print([(r['file'],r['num_certified_positive_slices'],r['largest_certified_full_domain_uniform_error_bound'],[(z['m'],z['start'],z['area'])for z in r['sixteen_predetermined_slices']if z['both_orbits_fully_original_legal']])for r in rs])
