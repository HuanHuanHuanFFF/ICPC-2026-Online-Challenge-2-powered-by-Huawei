#!/usr/bin/env python3
"""Reconstruct the n=500, 31-mover contact witness from the pre-reset recipe, not any official input.
Outputs original raw input + two word SHA comparisons and a direct finite exact-DAG/window enumeration.
Works with Python 3.8+; no system dependencies or network; all constructed quantities integral until score."""
import argparse, gzip, hashlib, json, math
from collections import Counter
from pathlib import Path
W=Path(__file__).resolve().parent
N=500
OLD_INPUT='f4dc28008f990e5a88855b813d9fffce14d36f0526479a9b4b832f6fc060a66f'
OLD_WORDS=['573fee6651403153f427e6bba99257d2765f95ec483a29b508768c484247be82','d4d05751c99cb69404407710588e4ac346724c6e74e9f453f9ad7e9e241ad3d9']
def sha(b):return hashlib.sha256(b).hexdigest()
def cycle(dirs):
 x=217;sites=[]
 for d in dirs:sites.append(x);x+=d
 assert x==sites[0] and len(sites)==len(set(sites))
 word=list(range(N))
 for i,j in zip(sites,sites[1:]+sites[:1]):word[j]=i
 return word,sites
def raword(x):return (' '.join(str(i+1) for i in x)+'\n').encode()
def adj(w):return set(zip(w,w[1:]))
def isolated(w):
 c=Counter()
 for i,j in enumerate(w):
  if i==j:continue
  if i:c[i-1,j]+=1;c[i-1,i]-=1
  if i+1<N:c[j,i+1]+=1;c[i,i+1]-=1
 return c
def assert_feasible(w,windows):
 assert sorted(w)==list(range(N))
 for t,i in enumerate(w):assert windows[i][0]<=t<=windows[i][1] and t-i in (0,15,-16)
def enumerate_dated(windows):
 allowed=[{d for d in (i,i+15,i-16) if 0<=d<N and lo<=d<=hi}for i,(lo,hi) in enumerate(windows)]
 fixed={i:next(iter(d)) for i,d in enumerate(allowed) if len(d)==1}
 jobs={i:d-set(fixed.values()) for i,d in enumerate(allowed) if i not in fixed}
 words=[]
 def visit(opts,placed):
  if not opts:
   dst={**fixed,**placed};w=tuple(sorted(dst,key=dst.get));assert_feasible(w,windows);words.append(w);return
  j=min(opts,key=lambda z:len(opts[z]))
  for d in opts[j]:
   visit({k:c-{d} for k,c in opts.items() if k!=j},{**placed,j:d})
 visit(jobs,{})
 return sorted(words)
def check(save):
 n=N;root=list(range(n));directions=[15,15,-16,-16]*7+[15,-16,15];A,sites=cycle(directions)
 d2=directions[:];d2[1:3]=d2[1:3][::-1];B,_=cycle(d2)
 ea,eb,old=adj(A),adj(B),adj(root);ua=isolated(A);ub=isolated(B);S={}
 for e in set(ua)|set(ub)|ea|eb|old:S[e]=50 if e in old else 100 if e in ea else 0 if e in eb else 100*int(ub[e]>ua[e])
 windows=[(min(i,A.index(i),B.index(i)),max(i,A.index(i),B.index(i))) for i in range(n)]
 raw=(str(n)+' 100 1000000000000\n'+('10 1 1 1\n'*n)+''.join(' '.join(str(S.get((i,j),0))for j in range(n))+'\n'for i in range(n))+(' '.join(['0.000']*n)+'\n')*n+'0\n'+''.join(str(lo+1)+' '+str(hi+1)+'\n'for lo,hi in windows)).encode()
 dig=[sha(raword(z))for z in(A,B)]
 for w in (root,A,B):assert_feasible(w,windows)
 words=enumerate_dated(windows);assert set(words)==set(map(tuple,(root,A,B)))
 C=sum(100+i+1 for i in range(n));budget=10**12;assert C==175250<=budget
 def metric(w):
  h=10*n+sum(S.get((i,j),0)for i,j in zip(w,w[1:]));z=100*h/(10*n+100*(n-1))*math.exp(-C/budget);return h*1000,z
 h0,p0=metric(root);h1,p1=metric(A);h2,p2=metric(B)
 def single(c):return sum(s*S.get(e,0)for e,s in c.items())
 uaH,ubH=single(ua),single(ub);assert h1>h2>h0 and uaH<ubH
 assert dig==OLD_WORDS and (h1,h2)==(32150000,31800000) and abs(p1-58.561009773612014)<1e-11
 # An original receipt, not a fingerprint of the compressed container; assert this raw last for diagnosis.
 out=dict(input_raw_sha=sha(raw),expected_old_raw=OLD_INPUT,input_raw_identical=sha(raw)==OLD_INPUT,word_sha=dig,word_sha_identical=True,n=n,dags=0,fixed_displacement_chart=[-16,0,15],directly_enumerated_valid_complete_words_in_chart=len(words),distinct_moved=len(sites),moved_span=max(sites)-min(sites)+1,adjacent_shared_bonds=sum((i+1 in sites)for i in sites),C=C,B=budget,R=0,H_milli=[h0,h1,h2],Score=[p0,p1,p2],actual_scores_gain=[p1-p0,p2-p0],independent_unary_rewards_delta_units=[uaH,ubH],recompute_scope='Constructed witness only; no timed benchmark; contact-aware gain is native score relative to its planted reference.')
 if save:
  (W/'native-contact-31.in.gz').write_bytes(gzip.compress(raw,mtime=0))
  for tag,w in [('winner',A),('decoy',B)]:(W/('native-contact-31.'+tag+'.word')).write_bytes(raword(w))
  (W/'native-contact-recovery.json').write_text(json.dumps(out,indent=2)+'\n')
 return out
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--save',action='store_true');o=check(p.parse_args().save);print(json.dumps(o,indent=2))
