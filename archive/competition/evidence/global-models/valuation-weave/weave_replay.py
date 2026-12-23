from itertools import combinations
from fractions import Fraction as Q
from pathlib import Path
import json,gzip,hashlib
from math import sqrt
def build():
 n=500;h=125;Z=json.loads(Path('weave-audit.json').read_text())['native500'];V=Z['native_vector_types'];rows=[f"{n} 1 {Z['original_B_max_over_all_untyped']}"]+[f'1 {o} {p} 1'for o,p in V for _ in range(h)];rows+=[' '.join(['0']*n)]*(2*n)
 rows+=['496']+[f'{s*h+i+1} {s*h+i+2}'for s in range(4)for i in range(h-1)]+['1 500']*n;src=('\n'.join(rows)+'\n').encode();p=Path('four-native-chains.in.gz');p.write_bytes(gzip.compress(src,mtime=0));return hashlib.sha256(src).hexdigest()
def raw():
 it=iter(gzip.decompress(Path('four-native-chains.in.gz').read_bytes()).splitlines());n,L0,B=map(int,next(it).split());T=[list(map(int,next(it).split()))for i in range(n)];assert n==500 and all(tr[0]==tr[3]==1 for tr in T)
 for _ in range(2*n):assert set(next(it).split())=={b'0'}
 E=[tuple(int(s)-1 for s in next(it).split())for _ in range(int(next(it)))];w=[tuple(int(s)-1 for s in next(it).split())for i in range(n)];assert next(it,None)is None
 def fee(pi):
  p={v:j for j,v in enumerate(pi)};assert len(pi)==n and len(p)==n and all(w[u][0]<=j<=w[u][1]for u,j in p.items())and all(p[u]<p[v]for u,v in E);L=L0;c=0
  for v in pi:_,o,b,q=T[v];c+=L*b+o*q;L+=o
  return c
 dd=sorted(range(n),key=lambda u:Q(T[u][1],T[u][2]),reverse=True);assert fee(dd)==B
 raw=json.loads(Path('weave-audit.json').read_text())['native500'];h=125
 def signs(sel):return [1 if j in sel else -1 for j in range(2*h)]
 xs=list(range(h));ys=xs;ans=[]
 for tag in ('nested','four alternating runs','strictly interlaced'):
  if tag=='nested':p=[0]*h+[1]*(2*h)+[0]*h;xa=ya=signs(xs)
  elif tag=='four alternating runs':p=([0]*h+[1]*h)*2;xa=ya=signs(xs)
  else:
   p=[0,1]*(2*h);t=(h+1)//2;ya=signs(range(h))
   # +,+; −,+; −,−; +,− has A plus in initial t and final h−t.
   xa=signs(set(range(t))|set(range(h+t,2*h)))
  cs=[]
  for j,k in((1,1),(-1,-1),(-1,1),(1,-1)):
   iy=[iter(xa),iter(ya)];ct=[0]*4;word=[]
   for col in p:
    group=2*col+(next(iy[col])*(k if col else j)<0);word.append(group*h+ct[group]);ct[group]+=1
   cs.append(fee(word))
  assert cs==next(r['four_true_invoices']for r in raw['three_prescribed_type_words']if r['colorword']==tag);ans.append(cs)
 return dict(labelled_transcripts_repriced=12,genuine_arrows=len(E),native_header_B=B,matrix_validation='two zero 500x500 native G/R matrices, all rows checked')
def independent_small():
 ret=[]
 for h in range(1,5):
  m=2*h;ne=0;choices=[tuple(1 if j in T else -1 for j in range(m))for T in combinations(range(m),h)]
  for tag,w,target in [('nested',[0]*h+[1]*m+[0]*h,0),('four',([0]*h+[1]*h)*2,h*h),('interlace',[0,1]*m,(h*h+1)//2)]:
   vals=[]
   for A in choices:
    for B in choices:
     # Literal path at each individual unit step, direct shoelace (independent of diagonal bundle argument).
     U=[iter(A),iter(B)];x=y=area=0
     for t in w:
      v=next(U[t]);dx,dy=(v,0)if t==0 else(0,v);area+=x*dy-y*dx;x+=dx;y+=dy
     assert x==y==0 and area%2==0;vals.append(area//2)
   assert max(vals)==-min(vals)==target;ret.append(dict(h=h,word=tag,native_sign_pairs=len(vals),area_max=target,second_moment=[Q(sum(z*z for z in vals),len(vals)).numerator,Q(sum(z*z for z in vals),len(vals)).denominator]))
 return ret
if __name__=='__main__':
 H=build();z=dict(raw_SHA256=H,raw_replay=raw(),independent_small_balanced_sign_bridges=independent_small());Path('weave-independent.json').write_text(json.dumps(z,indent=1)+'\n');print(z['raw_replay'],H,sum(r['native_sign_pairs']for r in z['independent_small_balanced_sign_bridges']))
