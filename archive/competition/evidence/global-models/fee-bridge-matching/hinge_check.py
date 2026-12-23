from pathlib import Path
import functools,gzip,hashlib,itertools,json,math,random,subprocess as sp,sys,tempfile
from audit import tiny,bill,score,write,apply,rawcost
sha=lambda b:hashlib.sha256(b).hexdigest()
def pressure(n,seed,variant=0):
 r=random.Random(seed);pi=list(range(n));r.shuffle(pi);a=2;c=3;d=n//3;b=2*n//3;e=b+1;f=n-3;assert c+1<d and d+1<b and e+1<f
 if variant%2: # mirror sidecar contacts (position order reversal), same complete native fixture property.
  a,c,d,b,e,f=(n-1-q for q in (a,c,d,b,e,f))
 moves=[tuple(sorted(q)) for q in [(a,b),(c,d),(e,f)]]
 # For mirror, always use adjacent arc's actual direction and endpoint cost gates on isolated fixed neighbors.
 W=[(0,0)]*n
 for i,p in enumerate(pi):W[p]=(i,i)
 for u,v in moves:W[pi[u]]=W[pi[v]]=(u,v)
 J=[(10000,0,1,1) for k in pi];S=[[0]*n for _ in pi];R=[[0]*n for _ in pi]
 # Constant baseline on never-changing arcs, holds native root in a nonzero reported-score regime.
 active={a,b,c,d,e,f}
 for x in range(n-1):
  if x not in active and x+1 not in active:S[pi[x]][pi[x+1]]=90000
 sign=1 if a<c else -1
 costx=75000;costy=40000;costz=40000;bonus=100000
 # Root-only native contact at three independent original fixed-neighbor seams.
 def link(i,j,val):
  x,y=(i,j) if i<j else (j,i);S[pi[x]][pi[y]]=val
 link(a-sign,a,costx);link(d-sign,d,costy);link(f-sign,f,costz)
 if sign==1:S[pi[b]][pi[d]]=bonus;S[pi[a]][pi[f]]=bonus
 else:S[pi[d]][pi[b]]=bonus;S[pi[f]][pi[a]]=bonus
 return (pi,J,1,rawcost(J,1,pi),S,R,[],W),moves
def call(ex,d,data):
 pi,J,L,B,S,R,E,W=data;f=d/'i.in';o=d/'x.out';write(f,J,L,B,S,R,E,W);o.write_text(' '.join(str(x+1) for x in pi)+'\n');out=json.loads(sp.check_output([ex,f,o]))
 return out,sha(f.read_bytes()),sha(o.read_bytes())
def brute(data):
 pi,J,L,B,S,R,E,W=data;n=len(pi);base=bill(pi,J,L,S,R,E,W);X=sum(z[0] for z in J)+base[2];Q=sum(z[0]for z in J)
 sc=score(base,Q,n,B)
 @functools.lru_cache(None)
 def state(m):
  z=bill(apply(pi,m),J,L,S,R,E,W);t=B*500000*(z[2]-base[2])-X*(500000*(z[1]-base[1])+B*(z[3]-base[3]))
  return z[0],t,z[1]<=B,score(z,Q,n,B)-sc
 ps=list(itertools.combinations(range(n),2));single=lambda x:state((x,));pair=lambda x,y:state(tuple(sorted((x,y))))
 ret={'geometric_positive_tangent':0,'affordable_positive_tangent':0,'positive':0,'best':0,'pivots_double':0,'structural_triples':0}
 for x in ps:
  left,right=[],[];a,b=x;wx=single(x)
  if not wx[0] or wx[1]>0:continue
  for y in ps:
   if set(x)&set(y):continue
   contacts=[t for t in x for u in y if abs(t-u)==1]
   if len(contacts)!=1:continue
   wy=single(y);rr=pair(x,y)
   if wy[0] and rr[0] and wy[1]<=0 and wx[1]<rr[1]<=0:(left if contacts[0]==a else right).append(y)
  found=False
  for y,z in itertools.product(left,right):
   if set(y)&set(z) or any(abs(u-v)==1 for u in y for v in z):continue
   c,d=y;e,f=z
   if c<e<d<f or e<c<f<d:continue
   yz=pair(y,z);assert yz[1]==single(y)[1]+single(z)[1]
   if not yz[0]:continue
   g=state(tuple(sorted((x,y,z))));assert g[0]
   assert g[1]==pair(x,y)[1]+pair(x,z)[1]-wx[1];found=True;ret['structural_triples']+=1
   if g[1]>0:ret['geometric_positive_tangent']+=1
   if g[1]>0 and g[2]:ret['affordable_positive_tangent']+=1
   if g[1]>0 and g[2] and g[3]>1e-11:ret['positive']+=1;ret['best']=max(ret['best'],g[3])
  ret['pivots_double']+=found
 return ret
def main():
 ex=sys.argv[1];N=int(sys.argv[3])if len(sys.argv)>3 else 175;res={'random':{},'pressure':[]}
 with tempfile.TemporaryDirectory(prefix='cf-h3-audit-') as td:
  d=Path(td)
  for s in range(N):
   n=6+s%7;dat=tiny(n,45823000+s);pi,J,L,B,S,R,E,W=dat
   if not(sum(j[0]for j in J)+sum(S[x][y]for x,y in zip(pi,pi[1:]))):J[0]=(15000,*J[0][1:])
   got,_,_=call(ex,d,dat);bb=brute(dat);assert not got['truncated'] and ('true_positive'in got) and got['true_positive']==bb['positive'] and got['affordable_positive_tangent']==bb['affordable_positive_tangent'] and got['geometry_valid_ternary_positive_tangent']==bb['geometric_positive_tangent'] and abs(got['gain']-bb['best'])<1e-10,(s,got,bb)
   if got['32x32_no_witness_but_tail_unchecked']==0:assert got['pivots_with_compatible_double_rebate']==bb['pivots_double']
   for k,v in bb.items():
    if k!='best':res['random'][k]=res['random'].get(k,0)+v
  res['random']['cases']=N
  for n in (18,40,150,500):
   for variant in (0,1):
    dat,moves=pressure(n,221015+n*3+variant,variant);got,ih,oh=call(ex,d,dat)
    pi,J,L,B,S,R,E,W=dat;free=sorted({x for h in moves for x in h});base=bill(pi,J,L,S,R,E,W);Q=sum(j[0] for j in J);best=0;legal=0
    # Exactly six free labels: full domain exhaustive via date check then material cost.
    for perm in itertools.permutations(free):
     if any(not(W[pi[x]][0]<=y<=W[pi[x]][1])for x,y in zip(perm,free)):continue
     route=pi[:]
     for x,y in zip(perm,free):route[y]=pi[x]
     o=bill(route,J,L,S,R,E,W)
     if o[0] and o[1]<=B:legal+=1;best=max(best,score(o,Q,n,B)-score(base,Q,n,B))
    assert got['true_positive']==1 and abs(got['gain']-best)<1e-10 and legal==8,(n,variant,got,best,legal)
    res['pressure'].append(dict(n=n,mirror=variant,full_native_domain_size=legal,input_sha256=ih,root_sha256=oh,results=got))
 Path(sys.argv[2]).write_text(json.dumps(res,sort_keys=True,indent=2)+'\n');print(res['random'],[(a['n'],a['results']['gain'])for a in res['pressure']])
if __name__=='__main__':main()
