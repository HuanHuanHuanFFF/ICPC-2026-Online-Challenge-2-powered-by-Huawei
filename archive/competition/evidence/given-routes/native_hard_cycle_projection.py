"""Exact projections of two fixed feasible sets, certified by old legal words, not synthetic recombinations.
For native hard arcs a_i->b_i define bit i as pos[b_i] < pos[a_(i+1)] cyclically. The bits compare *eight distinct named tasks* in the four-bit cases. Zero need not mean the two blocks swap: they can overlap. All-ones is impossible, since it closes a directed cycle. Every other bit signature is proved by one pre-existing real word whose legality and score threshold are independently recomputed. Thus every individual, pair AND triple of four comparison bits allows all its assignments, but the four together do not: no conjunction of conditions on at most three of these visible bits alone spells this projection. Auxiliary variables/full DAG are not ruled out. The single correct four-bit linear condition is just the sum <=3. The phenomenon is specifically witnessed on the genuine native inputs even when the stated native-score lower bounds are imposed; it is not a new general hardness claim or a contest solver.
For four bits, the four actual witnesses missing exactly one bit, equiprobably, give each bit marginal 3/4 and yet joint success zero. This is the maximum possible minimum marginal for this fixed projection (sum of marginals <=3). The three-bit strongly scoring example similarly attains 2/3. The measures above select already existing witnesses solely to illustrate marginals; there are no submission or score-gain claims. The displayed threshold is a source-native one-graph floor, not CF total. Each seven/fifteen witnesses genuinely predates this certificate; the archived IDs are given in increasing binary mask order. Illustrative existence and score floors, not the largest interaction arity, best edges, treatment effects, or distribution in unseen inputs.

USAGE: python native_hard_cycle_projection.py fixed-native-replay.tar.gz known-risk-words.json.gz
"""
from pathlib import Path
from fractions import Fraction as F
from decimal import Decimal as D,getcontext
from itertools import pairwise
import json,tarfile,hashlib,gzip,sys
getcontext().prec=65
ARCH='8ae96b7721b9ef9f7440e26a61382fb8d9cda6f6d95fc552c35f1597d3877ede';MENU='07fb95ab6322d7c74622fa58f7f21bc3d49b7d86530e1a0c3dc3b2fcb07f51cf'
SPECS=[
 ('dev-chain-braid-02','a2b92303383a235cef7cce95604d066ccd979aeb174c2e2db6202aed9f846f78','27.318',
 [(22,78),(307,231),(367,283),(14,173)],'repeat/702 repeat/898 first/978 first/935 repeat/861 repeat/935 first/949 first/910 repeat/570 repeat/911 repeat/1001 repeat/996 first/995 repeat/933 first/992'),
 ('dev-risk-coupled-02','a451be1bd88021e5de584df94c1cd06a0e36d597dae64805d3094a1882d4200d','19.435',
 [(147,432),(336,239),(242,401),(419,348)],'menu/71 first/565 menu/55 repeat/693 menu/23 menu/79 menu/42 repeat/567 menu/74 menu/124 menu/4 menu/162 menu/18 menu/46 menu/106'),
 ('dev-risk-coupled-02','a451be1bd88021e5de584df94c1cd06a0e36d597dae64805d3094a1882d4200d','20.237',
 [(290,282),(214,89),(38,46)],'menu/74 menu/125 menu/119 menu/31 menu/18 menu/63 menu/4')]
def sh(x):return hashlib.sha256(x).hexdigest()
def milli(z):
 a,_,b=z.partition(b'.');assert len(b)<=3;return int(a)*1000+int(b.ljust(3,b'0'))
def certify(archive,menu):
 assert sh(Path(archive).read_bytes())==ARCH;mr=Path(menu).read_bytes();assert sh(mr)==MENU;stored=json.loads(gzip.decompress(mr));res=[]
 with tarfile.open(archive)as f:
  for name,sha,cut,hard,which in SPECS:
   raw=f.extractfile('inputs/'+name+'.in').read();assert sh(raw)==sha
   v=raw.splitlines();n,L0,B=map(int,v[0].split());jobs=[s.split()for s in v[1:n+1]];Q=sum(milli(a[0])for a in jobs);Z=Q+100000*(n-1)
   S=[list(map(milli,s.split()))for s in v[n+1:2*n+1]];R=[list(map(milli,s.split()))for s in v[2*n+1:3*n+1]]
   m=int(v[3*n+1]);DAG=[tuple(map(int,z.split()))for z in v[3*n+2:3*n+2+m]];win=[tuple(map(int,z.split()))for z in v[3*n+2+m:]]
   K=len(hard);assert len(set(a for edge in hard for a in edge))==2*K and all(edge in DAG for edge in hard)
   labels=which.split();assert len(labels)==2**K-1 and len(set(labels))==len(labels);Words={}
   for r in ('first','repeat'):
    chk=json.load(f.extractfile(r+'/'+name+'-checked-events.json'))
    for line in f.extractfile(r+'/'+name+'.stderr'):
     if not line.startswith(b'P_INC '):continue
     u=line.split();j=int(u[1]);tag=r+'/'+str(j)
     if tag in labels:assert sh(b' '.join(u[9:])+b'\n')==chk[j]['order_sha256'];Words[tag]=list(map(int,u[9:]))
   for tag in labels:
    if tag.startswith('menu/'):Words[tag]=stored[name][int(tag.split('/')[1])]
   read=[]
   for pat,lab in enumerate(labels):
    w=Words[lab];assert len(w)==n and set(w)==set(range(1,n+1));pos={a:i for i,a in enumerate(w,1)}
    assert all(pos[a]<pos[b]for a,b in DAG) and all(l<=pos[a]<=h for a,(l,h)in enumerate(win,1));C=0;L=L0
    for a in w:
     O,p,q=map(int,jobs[a-1][1:]);C+=L*p+q*O;L+=O
    assert C<=B
    H=Q+sum(S[a-1][b-1]for a,b in pairwise(w));r=sum(R[a-1][b-1]for a,b in pairwise(w));u=F(C,B)+F(r,500000);assert 0<=u<=2
    x=part=F(1)
    for j in range(1,20):x*=-u/j;part+=x
    assert F(100*H,Z)*part>F(cut) # strictly certified exp(-u) lower bound
    mask=sum((pos[b]<pos[hard[(i+1)%K][0]])<<i for i,(a,b)in enumerate(hard));assert mask==pat
    score=D(100)*H/Z*(-(D(C)/B+D(r)/500000)).exp()
    read.append([pat,lab,sh((' '.join(map(str,w))+'\n').encode()),C,H,r,str(score)])
   assert len(set(x[2] for x in read))==len(read)
   res.append({'input':sha,'graph':name,'native_min':cut,'original_hard_arcs':hard,'absent':2**K-1,'attaining':read,'sharp_maximum_min_marginal':str(F(K-1,K))})
 return res
if __name__=='__main__':print(json.dumps(certify(*sys.argv[1:]),indent=2))
