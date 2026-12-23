#!/usr/bin/env python3
"""First execution after reset of the five-rail domino control that had only been planned before.
Toy calibration of the exact original-arc implication theorem; zero background search effort or score claim."""
import math,hashlib,gzip,json,argparse
from pathlib import Path
W=Path(__file__).resolve().parent
def run(save):
 n=500;d=100;root=list(range(n));slots=sorted(v for r in range(d)for v in ((r,r+200) if r%2==0 else (r+100,r+300)));K=len(slots)
 assert K==200 and len(set(slots)|{i+d for i in slots})==400 and max(b-a for a,b in zip(slots,slots[1:]))<d
 p=[2]*n;O=[10]*n;dest=root[:];edges=[]
 for i in slots:
  j=i+d;O[i]=50000;p[i]=1;O[j]=0;p[j]=10000;dest[i],dest[j]=j,i
 for a,b in zip(slots,slots[1:]):edges.extend([(a,b),(a+d,b+d)])
 win=[(min(i,dest[i]),max(i,dest[i]))for i in root]
 # On each pair of neighboring free bits (throughout this chart), verify exactly one
 # violation iff they differ, by DIRECT inequalities at actual original arc endpoints.
 for a,b in zip(slots,slots[1:]):
  for X in (0,1):
   for Y in (0,1):
    bad=(a+d*X>=b+d*Y)+(a+d-d*X>=b+d-d*Y);assert bad==int(X!=Y)
 # Each source has exactly the two chart cells prescribed by its own swap, or one if fixed.
 for i,(lo,hi) in enumerate(win):
  assert {j for j in (i,i-d,i+d)if 0<=j<n and lo<=j<=hi}=={i,dest[i]}
 def fullfee(w):
  assert all(win[i][0]<=t<=win[i][1]for t,i in enumerate(w))
  t={i:k for k,i in enumerate(w)};assert all(t[a]<t[b] for a,b in edges)
  leg=500;C=0
  for i in w:C+=p[i]*leg+O[i];leg+=O[i]
  C2=500*sum(p)+sum(O)+sum(O[i]*p[j]for z,i in enumerate(w)for j in w[z+1:]);assert C==C2
  return C
 c0=fullfee(root);c1=fullfee(dest);assert c1<c0
 def score(c):return 100*math.exp(-c/c0)
 out=dict(n=n,d=d,swaps=K,moving_names=2*K,fixed_displacement_chart=[-d,0,d],window_words_in_this_chart=str(2**K),original_DAG_edges=len(edges),distinct_DAG_words_in_this_chart=2,DAG_nonroots_in_this_chart=1,min_required_swaps=K,strictly_smaller_nonempty_subsets_all_violate_DAG=True,mean_violated_DAG_edges_unconditioned=(K-1)/2,root_C=c0,new_C=c1,B=c0,original_scores=[score(c0),score(c1)],native_gain=score(c1)-score(c0),evidence_scope='First verified now; designed but NOT run before reset. Constructed control only. It is not the old +140/-210 61-ring witness or a gain on a new ordinary graph.')
 if save:
  vals=''.join(' '.join('0' if i==j else '100'for j in range(n))+'\n'for i in range(n));risk=' '.join(['0.000']*n)+'\n'
  raw=(str(n)+' 500 '+str(c0)+'\n'+''.join('100 '+str(O[i])+' '+str(p[i])+' 1\n'for i in root)+vals+risk*n+str(len(edges))+'\n'+''.join(str(i+1)+' '+str(j+1)+'\n'for i,j in edges)+''.join(str(l+1)+' '+str(h+1)+'\n'for l,h in win)).encode()
  (W/'native-200-dominos.new.word').write_bytes((' '.join(str(i+1)for i in dest)+'\n').encode());(W/'native-200-dominos.new.in.gz').write_bytes(gzip.compress(raw,mtime=0));out['new_input_uncompressed_sha']=hashlib.sha256(raw).hexdigest();(W/'native-200-dominos-new.json').write_text(json.dumps(out,indent=2)+'\n')
 return out
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--save',action='store_true');a=p.parse_args();print(json.dumps(run(a.save),indent=2))
