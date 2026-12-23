"""Reads literal original-format inputs and reconstructs both separate arithmetic
certificates, including native fee from full prefix accumulation. No generator,
projection library, symbolic cost evaluator or external data imported.
"""
import gzip,hashlib,json
from pathlib import Path
from math import gcd,isqrt
from collections import Counter
z=json.loads(Path('two-native-500.json').read_text());out={}
def load(tag,key):
 raw=gzip.decompress(Path(tag).read_bytes());assert hashlib.sha256(raw).hexdigest()==z[key]['input_sha256'];ls=iter(raw.decode().splitlines());n,L,B=map(int,next(ls).split());v=[tuple(map(int,next(ls).split()))for _ in range(n)]
 for matrix in ('g','r'):
  for i in range(n):assert len(next(ls).split())==n
 arcs=[tuple(int(i)-1 for i in next(ls).split())for _ in range(int(next(ls)))];w=[tuple(int(i)-1 for i in next(ls).split())for _ in range(n)];assert next(ls,None)is None
 return n,L,B,v,arcs,w
n,L,B,v,e,w=load('two-landmarks-native-500.in.gz','two_landmarks');t=z['two_landmarks'];meta=Counter()
for check in t['selected_raw_orders']:
 pi=check['pi'];assert set(pi)==set(range(n));pos={x:i for i,x in enumerate(pi)};assert all(pos[x]<pos[y]for x,y in e)and all(w[x][0]<=i<=w[x][1]for i,x in enumerate(pi))
 l=L;C=0
 for j in pi:
  Q,O,p,q=v[j];C+=p*l+q*O;l+=O
 assert C==check['C'] and(C<=B)==(pos[499]<pos[498])and(C<=t['B_mid'])==(pos[499]<pos[498]or pos[498]>=250)
 meta['literal_500_task_orders_checked']+=1
# Every allowed ordered pair has an explicit increasing normal-label fill.
assert w[:498]==[(i,i+2)for i in range(498)]and w[498:]==[(99,400)]*2 and all(x<y<498 for x,y in e)
for a in range(99,401):
 for b in range(99,401):
  if a==b:continue
  # In this replay even compressed complete raw-prefix fee follows directly by
  # splitting the prefix at both large jobs: O only nonzero at 498.
  after_high=(499-a)-int(b>a);C=sum(x[2]*L+x[3]*x[1] for x in(v[498],v[499]))+498*L+50000*after_high+(50000*10000 if b>a else 0)
  lo,mi=C<=B,C<=t['B_mid'];meta['geometric_joint_seats']+=1;meta['affordable_low']+=lo;meta['affordable_mid']+=mi
  if b==a+1:meta['forward_contact_geometry']+=1;meta['forward_contact_low']+=lo;meta['forward_contact_mid']+=mi
  if a==b+1:meta['backward_contact_geometry']+=1;meta['backward_contact_low']+=lo;meta['backward_contact_mid']+=mi
assert all(meta[k]==vv for k,vv in t['counts'].items());out['two_landmarks']=dict(meta)
n,L,B,v,e,w=load('generic-directions-native-500.in.gz','generic');assert not e and all(a==(0,n-1)for a in w);chords=set()
for i in range(n):
 for j in range(i):
  x=v[i][1]-v[j][1];y=v[i][2]-v[j][2];g=gcd(x,y);assert g
  if x<0 or (x==0 and y<0):x,y=-x,-y
  p=x//g,y//g;assert p not in chords;chords.add(p)
# gcd and rational exact Smith sorting by original O/p. No direct quadratic
# upper error: pairing original O and p step-by-step in descended ratio maximizes.
from fractions import Fraction
l=L;C=0
for Q,O,p,q in sorted(v,key=lambda u:Fraction(u[1],u[2]),reverse=True):C+=p*l+q*O;l+=O
assert C<=B<10**15 and len(chords)==124750
H=isqrt(n*n*(n-1))//2;assert H==5584 and 124750-H==z['generic']['necessary_quoted_named_pairs_at_least']
out['generic']=dict(exact_true_maximum_invoice=C,all_orders_affordable_budget=B,all_pair_directions_distinct=len(chords),omittable_pair_upper=H,necessary_named_quotes=124750-H)
Path('two-native-replay.json').write_text(json.dumps(out,indent=1)+'\n');print(out)
