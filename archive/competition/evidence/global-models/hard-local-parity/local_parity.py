from itertools import permutations
from collections import Counter
from pathlib import Path
import gzip,json,hashlib
def model(h=27,r=32,pad=1):
 n=9*h+8*r+pad;V=[(0,1),(50000,1),(0,10000)];jobs=[V[s]for k in range(3)for s in range(3)for j in range(h)]+[(0,1)]*(8*r+pad)
 E=[((3*k+s)*h+j,(3*k+s)*h+j+1)for k in range(3)for s in range(3)for j in range(h-1)];w=[None]*n
 for k in range(3):
  start=3*k*(h+r);end=start+3*h+2*r-1
  for s in range(3):
   for j in range(h):w[(3*k+s)*h+j]=(start,end)
 for g in range(8):
  start=(g+1)*h+g*r
  for j in range(r):w[9*h+g*r+j]=(start+j,start+j)
 for j in range(pad):w[9*h+8*r+j]=(9*h+8*r+j,9*h+8*r+j)
 def make(pi):
  z=[]
  for k in range(3):
   for s in range(3):
    ty=pi[(s+k)%3];z+=range((3*k+ty)*h,(3*k+ty+1)*h)
    g=3*k+s
    if g<8:z+=range(9*h+g*r,9*h+(g+1)*r)
  z+=range(9*h+8*r,n);return tuple(z)
 return n,jobs,E,w,make
def bill(z,jobs):
 l=1;c=0
 for u in z:o,p=jobs[u];c+=l*p+o;l+=o
 return c
def legal(z,E,w):
 t={u:j for j,u in enumerate(z)};return len(z)==len(t)==len(w)and all(l<=t[u]<=r for u,(l,r)in enumerate(w))and all(t[u]<t[v]for u,v in E)
def pack(n,jobs,E,w,B):
 lines=[f'{n} 1 {B}']+[f'1 {o} {p} 1'for o,p in jobs]+[' '.join(['0']*n)]*n+[' '.join(['0.000']*n)]*n+[str(len(E))]+[f'{u+1} {v+1}'for u,v in E]+[f'{l+1} {r+1}'for l,r in w];return ('\n'.join(lines)+'\n').encode()
def main():
 h,r,pad=27,32,1;n,V,E,w,words=model(h,r,pad);rows={};cc={}
 for p in permutations(range(3)):
  key=''.join(map(str,p));z=words(p);assert legal(z,E,w);cc[key]=bill(z,V);rows[key]=z
 vals=sorted(set(cc.values()));assert len(vals)==2;lo,hi=vals;L=[z for k,z in rows.items()if cc[k]==lo];H=[z for k,z in rows.items()if cc[k]==hi];assert len(L)==len(H)==3 and hi-lo==h*h*50000*9999
 # Every local observation as a literal labeled tuple. Keep one SHA for each diameter.
 by=[]
 for length in range(1,r+2):
  dd=hashlib.sha256()
  for t in range(n-length+1):
   X=sorted(z[t:t+length]for z in L);Y=sorted(z[t:t+length]for z in H);assert X==Y
   dd.update(repr(X).encode()+b'\n')
  by.append(dict(length=length,all_intervals=n-length+1,physical_multisets_sha256=dd.hexdigest()))
 # A single interval just larger than the guarantee suffices on the six witnesses:
 # its two endpoint labels identify the two different macro types, hence the order.
 left=h-1;right=h+r;mp={str((z[left],z[right])):cc[k] for k,z in rows.items()};assert right-left==r+1 and len(mp)==6
 rawH={}
 for key,B in [('exact-low',lo),('all-six',hi)]:
  src=pack(n,V,E,w,B);Path(f'local-parity-{key}.in.gz').write_bytes(gzip.compress(src,mtime=0));rawH[key]=hashlib.sha256(src).hexdigest()
 ret=dict(h=h,r=r,n=n,raw_arrows=len(E),pinned_position_jobs=8*r+pad,raw_sha256=rawH,true_Cmin_among_six=lo,true_Cmax_among_six=hi,above_low_B_by_ratio=hi/lo-1,two_ensemble_mean_difference=hi-lo,uniform_local_approximation_error_all_six=[hi-lo,2],sharp_uniform_error_div_all_six_B=(hi-lo)/(2*hi),source_full_orders=rows,source_invoices=cc,all_window_receipts=by,all_local_intervals_checked=sum(z['all_intervals']for z in by),earliest_adjacent_macro_endpoints=[left,right],six_different_next_diameter_lookups=mp,otherwise_constant_original_Q_G_R='Q_i=1,G=R=0, q_i=L0=1; both budgets sources contain every literal native field',scope='DAG plus windows support all six. At lower B the cheap three alone among these are legal. At higher B all six are affordable; there may be extra native words.')
 Path('local-parity-500.json').write_text(json.dumps(ret,indent=1)+'\n');print({k:v for k,v in ret.items()if k not in ('source_full_orders','all_window_receipts')})
if __name__=='__main__':main()
