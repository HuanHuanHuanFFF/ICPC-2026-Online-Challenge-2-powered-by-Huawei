from pathlib import Path
import gzip,hashlib,itertools,json,math,random,subprocess as sp,sys,tempfile
from audit import bill,score,tiny,write
def patch(p,op):
 a,b,c,w,side=op;q=p[:]
 for i,j in zip([a,b,c],([c,a,b] if side else [b,c,a])):q[i:i+w]=p[j:j+w]
 return q
def planted(n,seed):
 r=random.Random(seed);p=list(range(n));r.shuffle(p);a,b,c=n//8,n//2,7*n//8;J=[(20000,0,1,1)]*n;S=[[0]*n for _ in p];R=[[0]*n for _ in p];W=[None]*n
 for i,u in enumerate(p):W[u]=(i,i)
 for i in (a,b,c):W[p[i]]=(a,c)
 for i in range(n-1):
  if i not in (a,b,c) and i+1 not in (a,b,c):S[p[i]][p[i+1]]=90000
 for i,k in zip((a,b,c),(b,c,a)):S[p[i-1]][p[i]]=50000;S[p[i-1]][p[k]]=60000
 return (p,J,1,n,S,R,[],W),(a,b,c)
def run(ex,N):
 ret={'cases':0,'enumerated':0,'geometry':0,'paid':0,'positive':0,'profitable_mixed_boundary':0};special=[]
 with tempfile.TemporaryDirectory(prefix='cf-cycle-tiny-')as dd:
  d=Path(dd)
  def invoke(data,m):
   p,J,L,B,S,R,E,W=data;src=d/'x.in';w=d/'x.out';write(src,J,L,B,S,R,E,W);w.write_text(' '.join(str(x+1)for x in p)+'\n');return json.loads(sp.check_output([ex,src,w,str(m)]))
  for s in range(N):
   n=4+s%13;mm=1+s%4;p,J,L,B,S,R,E,W=data=tiny(n,31560100+s);sol=invoke(data,mm);q=sum(j[0]for j in J);root=bill(p,J,L,S,R,E,W);X=q+root[2];routesc=score(root,q,n,B);ret['cases']+=1
   for w in range(1,mm+1):
    for side in (0,1):
     cmp=sol['by_width_orientation'][2*(w-1)+side];stats={k:0 for k in ['geometry','paid','geometry_positive_tangent','paid_positive_tangent','positive']};best=0
     for a,b,c in itertools.combinations(range(n-w+1),3):
      if a+w>b or b+w>c:continue
      ret['enumerated']+=1;z=bill(patch(p,(a,b,c,w,side)),J,L,S,R,E,W)
      if not z[0]:continue
      stats['geometry']+=1;ret['geometry']+=1;t=B*500000*(z[2]-root[2])-X*(500000*(z[1]-root[1])+B*(z[3]-root[3]))
      stats['geometry_positive_tangent']+=X>0 and t>0
      if z[1]>B:continue
      stats['paid']+=1;ret['paid']+=1;stats['paid_positive_tangent']+=(not X or t>0);dg=score(z,q,n,B)-routesc
      if dg>1e-11:stats['positive']+=1;ret['positive']+=1;best=max(best,dg);ret['profitable_mixed_boundary']+=(a+w==b or b+w==c)and w>1
     assert all(cmp[k]==v for k,v in stats.items()) and abs(cmp['gain']-best)<1e-10,(s,w,side,cmp,stats,best)
  for n in (16,48,500):
   (p,J,L,B,S,R,E,W),ids=planted(n,184601+n);r=invoke((p,J,L,B,S,R,E,W),4);q=sum(j[0]for j in J);base=bill(p,J,L,S,R,E,W);ss=score(base,q,n,B);truth={}
   for v in itertools.permutations(ids):
    z=p[:]
    for i,j in zip(ids,v):z[i]=p[j]
    m=bill(z,J,L,S,R,E,W);assert m[0] and m[1]<=B;truth[str(v)]=score(m,q,n,B)-ss
   assert max(truth.values())>0 and sum(x>1e-11 for x in truth.values())==1 and abs(max(truth.values())-r['all']['gain'])<1e-10
   special.append(dict(n=n,graph_sha256=hashlib.sha256((d/'x.in').read_bytes()).hexdigest(),truth=truth,stats=r['all']))
 return {'random':ret,'constructed':special}
if __name__=='__main__':
 r=run(sys.argv[1],int(sys.argv[3])if len(sys.argv)>3 else 210);Path(sys.argv[2]).write_text(json.dumps(r,sort_keys=True,indent=2)+'\n');print(r['random'],[(x['n'],x['stats']['gain'])for x in r['constructed']])
