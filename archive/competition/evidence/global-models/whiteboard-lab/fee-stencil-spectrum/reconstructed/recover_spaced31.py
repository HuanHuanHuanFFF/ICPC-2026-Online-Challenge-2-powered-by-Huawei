#!/usr/bin/env python3
"""Rebuilt from old planted 31-ring recipe; unlike contact31 no prior raw-input hash was preserved."""
from pathlib import Path
import math,gzip,hashlib,json,argparse
W=Path(__file__).resolve().parent
def run(save=False):
 n=500;root=list(range(n));k=0;sites=[]
 for d in [15]*16+[-16]*15:sites.append(9+2*k);k+=d
 assert k==0 and len(set(sites))==31 and max(sites)-min(sites)+1==481
 word=root[:];dst=root[:]
 for i,j in zip(sites,sites[1:]+sites[:1]):word[j]=i;dst[i]=j
 U=[(39*i+73)%199 for i in range(n)];base=20000;budget=10**15
 edge={e:99 for e in zip(root,root[1:])};edge.update({e:100 for e in zip(word,word[1:])})
 win=[(min(i,dst[i]),max(i,dst[i]))for i in range(n)]
 # Every active job admits two options for this +30,-32 chart (one identity, one cycle successor).
 for i in range(n):
  a={s for s in (i,i+30,i-32)if win[i][0]<=s<=win[i][1] and 0<=s<n}
  assert a=={i,dst[i]}
 def metrics(w):
  l=base;c=0
  for t,i in enumerate(w):
   assert win[i][0]<=t<=win[i][1];c+=l+U[i];l+=U[i]
  h=n*10+sum(edge.get(e,0)for e in zip(w,w[1:]));return c,h,100*h/(n*10+100*(n-1))*math.exp(-c/budget)
 m0,m1=metrics(root),metrics(word);assert m1[0]<=budget and abs(m1[2]-m0[2]-0.11293260196178778)<1e-11
 raw=(str(n)+' '+str(base)+' '+str(budget)+'\n'+''.join('10 '+str(o)+' 1 1\n'for o in U)+''.join(' '.join(str(edge.get((i,j),0))for j in range(n))+'\n'for i in range(n))+(' '.join(['0.000']*n)+'\n')*n+'0\n'+''.join(str(a+1)+' '+str(b+1)+'\n'for a,b in win)).encode()
 raww=(' '.join(str(i+1)for i in word)+'\n').encode()
 o={'n':n,'sources':len(sites),'physical_span':max(sites)-min(sites)+1,'two_options_exact':[0,30,-32],'date_feasible_complete_in_target_chart':2,'native_root':m0,'native_target':m1,'native_score_gain':m1[2]-m0[2],'published_old_gain':0.11293260196178778,'input_uncompressed_sha_now':hashlib.sha256(raw).hexdigest(),'target_word_sha_now':hashlib.sha256(raww).hexdigest(),'old_raw_sha_known':False,'scope':'Rebuilt witness. Only identity and one 31-cycle survive dates for this chart (every option lies on that unique cycle). Not a rerun of old four-ratio-panel counts.'}
 if save:
  (W/'native-spaced-31.rebuilt.in.gz').write_bytes(gzip.compress(raw,mtime=0));(W/'native-spaced-31.rebuilt.word').write_bytes(raww);(W/'native-spaced-recovery.json').write_text(json.dumps(o,indent=2)+'\n')
 return o
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--save',action='store_true');a=p.parse_args();print(json.dumps(run(a.save),indent=2))
