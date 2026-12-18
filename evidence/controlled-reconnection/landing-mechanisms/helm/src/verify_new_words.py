"""Pure Python cross-platform verifier, no compiler/third-party package/network. REPLAY scores via reverse-suffix fees starting from original input."""
from pathlib import Path
import json,sys
D=Path(__file__).resolve().parents[2];sys.path.insert(0,str(D));from REPLAY import Case,H
E=D/'helm/evidence';n=0
for p in (E/'haven/causal').glob('*/manifest.json'):
 d=p.parent;m=json.loads(p.read_text());I=Case(d/'case.in.gz');assert I.sha==m['input'];k=m['k'];words={a:(d/(a+'.out')).read_bytes()for a in m['scores']};js={a:I.score(b)for a,b in words.items()};assert js==m['scores']and all(j['valid']for j in js.values());assert all(H(w)==m['sha'][a]for a,w in words.items());assert all(set(w.split()[:k])==set(words['raw'].split()[:k])for a,w in words.items()if a!='guardian')
 assert js['weak']['score']<js['raw']['score']-1e-9 and js['branch']['score']>js['clamp']['score']+1e-9;n+=1;print(d.name,js['weak']['score']-js['raw']['score'],js['branch']['score']-js['clamp']['score'])
for p in(E/'park/witness').glob('*/report.json'):
 d=p.parent;m=json.loads(p.read_text());I=Case(d/'case.in.gz');assert I.sha==m['sha'];k=m['k'];P=(d/'warm.out').read_bytes();raw=set(P.split()[:k]);z=[]
 for a in m['all']:
  w=(' '.join(map(str,a['physical']))+'\n').encode();j=I.score(w);assert j['valid'] and H(w)==a['sha'] and abs(j['score']-a['score'])<1e-9 and raw==set(w.split()[:k]);z.append(j['score'])
 assert max(z[:3])-min(z[:3])<1e-8 and abs(z[5]-z[3]-m['scoreGap'])<1e-9;n+=1;print(d.name,z[5]-z[3])
print('verified',n,'witnesses')
for top in ('universal','lattice'):
 for p in (E/top/'witness').glob('*/certificate.json'):
  d=p.parent;m=json.loads(p.read_text());I=Case(d/'case.in.gz');assert I.sha==m.get('input',m.get('source'));q=[I.score((d/(w+'.out')).read_bytes())for w in ('dominator','dominated')];assert q==[m['dominator'],m['dominated']]and q[1]['valid']
  if d.name=='outside-menu-fee':assert not q[0]['valid']
  if d.name=='outside-menu-value':assert q[0]['valid'] and q[1]['score']>q[0]['score']
  if d.name=='residue-reuse':assert all(v>I.B or u<=I.B for v,u,count in m['allGeometricPairCosts'])and any(u>v and v<=I.B for v,u,c in m['allGeometricPairCosts'])
  n+=1
for p in (E/'reuse/witness').glob('*/manifest.json'):
 d=p.parent;m=json.loads(p.read_text());I=Case(d/'case.in.gz');assert I.sha==m['input'];v=[I.score((d/(w+'.out')).read_bytes())for w in ('unpruned','finite-stale','any-opposite','fee-lattice','finite-fresh')];assert all(q['valid']for q in v)and v[0]['score']>v[1]['score']and all(abs(v[0]['score']-q['score'])<1e-8 for q in v[2:]);n+=1
print('all physical witnesses verified:',n)
for p in (E/'fleet/witness').glob('*/manifest.json'):
 d=p.parent;m=json.loads(p.read_text());I=Case(d/'case.in.gz');assert I.sha==m['input'];k=m['k'];P=(d/'root.out').read_bytes().split()
 import bisect
 def dis(a,b):
  rank={q:i for i,q in enumerate(a)};t=[]
  for x in b:
   q=rank[x];j=bisect.bisect_left(t,q)
   if j==len(t):t.append(q)
   else:t[j]=q
  return len(b)-len(t)
 for i,f in enumerate(('double','triple')):
  w=(d/(f+'.out')).read_bytes();j=I.score(w);assert j['valid'];a=m['results'][i];assert H(w)==a['sha']and abs(a['sc']-j['score'])<1e-8 and [dis(P[:k],w.split()[:k]),dis(P[k:],w.split()[k:])]==a['minMoved']
 assert max(m['results'][1]['minMoved'])==3;n+=1
print('verified through three-migrant extensions',n)
for p in (E/'portcaller/witness').glob('*/manifest.json'):
 d=p.parent;m=json.loads(p.read_text());I=Case(d/'case.in.gz');assert I.sha==m['input'];k=m['k'];base=(d/'root.out').read_bytes().split()
 for i,f in enumerate(('paid-migrants','admit-endpoint')):
  w=(d/(f+'.out')).read_bytes();z=I.score(w);assert z['valid']and set(w.split()[:k])==set(base[:k])and abs(z['score']-m['results'][i]['sc'])<1e-8 and H(w)==m['results'][i]['sha']
 assert m['results'][1]['sc']>m['results'][0]['sc'] and m['results'][1]['newEnds']>0;n+=1
print('total checked including new endpoint witnesses:',n)
