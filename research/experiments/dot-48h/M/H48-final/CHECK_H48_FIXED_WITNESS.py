"""Standalone audit of ONE named M/H48 fixed example. No solver, no NumPy, no network, no output files.
Usage: python3 -B CHECK_H48_FIXED_WITNESS.py dev3-cluster470.in t59-proof.jsonl t61-out.csv
Requires the original private user-owned R fixture and the two unchanged R source blobs. The program fails on another graph or another archive.
"""
from pathlib import Path
from fractions import Fraction as F
from decimal import Decimal as D, localcontext
import hashlib,csv,io,json,sys
CASE='dev3-cluster470'
G_SHA='2c2b80cd1d4e89159b979748d17d9a4215e2dee4edf0a67f1e77323b4b010a93'
Q_SHA='c91b6a65147308c5b84764e4c790e7c2b088639994681e46e2e92b01df4faf88'
P_SHA='06c844b27f9de8859ca8e1b36475820c45abe89972bd2a7548bd1186416fb9c3'
H_SHA='1186837ccf70a35575fbbc69ae83d82fb2bf8e14f1a2016d6d8c146446e7e5d8'
sha=lambda b:hashlib.sha256(b).hexdigest()
wordsha=lambda z:sha((' '.join(map(str,z))+'\n').encode())
def readres(filename,oid):
 b=Path(filename).read_bytes()
 assert hashlib.sha1(('blob %d\0'%len(b)).encode()+b).hexdigest()==oid
 return b.decode('utf-8-sig')
def getfixed(raw59,raw61):
 t=[d for d in (json.loads(x)for x in raw59.splitlines()if x.strip())if d['case']==CASE]
 assert t and all(d['input']==G_SHA for d in t);roots={tuple(d['root']) for d in t};assert len(roots)==1;P=roots.pop()
 rows=[r for r in csv.DictReader(io.StringIO(raw61))if r['case']==CASE and r['source']=='T43_8' and r['mode']=='9' and r['seed']=='76319577803'and r['seconds']=='2.0']
 assert len(rows)==1 and rows[0]['input_sha']==G_SHA;Q=tuple(map(int,rows[0]['order'].split()));assert wordsha(Q)==Q_SHA and wordsha(P)==P_SHA
 H=P[:41]+Q[41:];assert wordsha(H)==H_SHA
 return P,Q,(Q,Q[:24]+H[24:33]+Q[33:],Q[:33]+H[33:41]+Q[41:],H)
def mi(tok):
 a,_,b=tok.partition(b'.');assert len(b)<=3;return int(a)*1000+int((b+b'000')[:3])
def load(f):
 raw=Path(f).read_bytes();assert sha(raw)==G_SHA;it=iter(raw.splitlines());n,L,B=map(int,next(it).split());assert n==470
 J=[]
 for i in range(n):
  a,o,p,q=next(it).split();J.append((mi(a),int(o),int(p),int(q)))
 A=[[mi(x)for x in next(it).split()]for _ in range(n)];R=[[mi(x)for x in next(it).split()]for _ in range(n)]
 assert all(len(row)==n for row in A+R)
 G=[tuple(map(int,next(it).split()))for _ in range(int(next(it)))];W=[tuple(map(int,next(it).split()))for _ in range(n)];assert list(it)==[]
 return n,L,B,J,A,R,G,W
def account(g,z):
 n,L,B,J,A,R,G,W=g;assert sorted(z)==list(range(1,n+1));pos={u:i+1 for i,u in enumerate(z)};assert all(pos[a]<pos[b]for a,b in G) and all(l<=pos[a]<=r for a,(l,r)in enumerate(W,1))
 # Deliberately use independent all ordered pairs, not the incumbent's cumulative evaluator (n=470 fixed).
 C=L*sum(p for _,o,p,q in J)+sum(o*q for _,o,p,q in J)+sum(J[a-1][1]*J[b-1][2] for i,a in enumerate(z)for b in z[i+1:])
 T=sum(j[0]for j in J)+sum(A[a-1][b-1]for a,b in zip(z,z[1:]));E=sum(R[a-1][b-1]for a,b in zip(z,z[1:]));assert C<=B
 with localcontext()as ctx:
  ctx.prec=50
  score=D(100*T)/D(sum(j[0]for j in J)+100000*(n-1))*(-D(C)/D(B)-D(E)/D(500000)).exp()
 return C,T,E,score
def interval(k,j,B):
 c,t,e=k[:3];u,v,s=j[:3];x=F(t-v,t+v);a=2*(x+x**3/3+x**5/5)-F(c-u,B)-F(e-s,500000);d=2*abs(x)**7/(7*(1-x*x));return (a,a+d)if x>=0 else(a-d,a)
def run(f,f59,f61):
 g=load(f);P,Q,z=getfixed(readres(f59,'256c71a4aeb6fab19d44b5dcfa8a3ddf781166f6'),readres(f61,'70d9215ee95fa0180f7882c0c8e6e0cec17d8d92'))
 v=[account(g,w)for w in z];ex=[(12454873046127,60912934,79639),(12455505765929,60898583,79975),(12453893743179,60913075,79729),(12454526462981,60911037,79632)];assert[vv[:3] for vv in v]==ex
 print('Q/left/right/joint SHA256; C, T-milli, R-milli; raw score; difference from Q')
 for w,vv in zip(z,v):print(wordsha(w),*vv[:3],format(vv[3],'.15f'),format(vv[3]-v[0][3],'.15f'))
 for i,sgn in ((1,-1),(2,-1),(3,1)):
  a,b=interval(v[i],v[0],g[2]);assert(a>0 if sgn==1 else b<0)
 arcs=lambda w:set(zip((0,*w),(*w,0)));new=arcs(z[3])-arcs(Q);assert len(new)==6 and new<=arcs(P)
 widths=[k for k in range(1,len(Q))if P[:k]+Q[k:]==z[3]];assert widths==list(range(41,85))
 print('Exact strict-,strict-,strict+ verified; all six new recipient arcs belong to P; 44 literal cuts k=41..84 reproduce the same H. No contest score or inferred hidden data.')
if __name__=='__main__':run(*sys.argv[1:4])
