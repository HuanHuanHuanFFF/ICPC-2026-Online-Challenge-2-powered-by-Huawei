# Posterior-only representation; not used by predictor or candidate generator. Reads ordered record pairs.
import csv,bisect
from pathlib import Path
D=Path(__file__).resolve().parents[1];A=D.parent/'artifact'
def lis(a):
 tmp=[];fr=[-1]*len(a);where=[]
 for k,x in enumerate(a):
  j=bisect.bisect_left(tmp,x)
  if j==len(tmp):tmp.append(x);where.append(k)
  else:tmp[j]=x;where[j]=k
  if j:fr[k]=where[j-1]
 out=[];i=where[-1] if where else -1
 while i>=0:out.append(i);i=fr[i]
 return list(reversed(out))
def obs(p,q):
 pos={x:i for i,x in enumerate(p)};r=[pos[x] for x in q]
 l=lis(r);chunks=[];ids=[];bid={};j=0
 while j<len(q):
  k=j
  while k+1<len(q) and r[k+1]==r[k]+1:k+=1
  for h in range(j,k+1):bid[q[h]]=len(chunks)
  ids.append(r[j]);chunks.append(q[j:k+1]);j=k+1
 fix=lis(ids);fs=set(fix);fx={x for j in fs for x in chunks[j]};back=[x for x in p if x in fx]
 mobile=[chunks[j]for j in range(len(chunks))if j not in fs];assert [x for x in q if x in fx]==back
 # Actual decode from ordered mutable-token/fixed stream along oracle path.
 seq=[];f=0;chosen={}
 for j,c in enumerate(chunks):
  if j in fs:seq.extend(back[f:f+len(c)]);f+=len(c)
  else:assert j not in chosen;chosen[j]=True;seq+=c
 assert seq==q
 return [len(q)-len(l),len(chunks)-len(fix),len(chunks),len(fx),max(map(len,mobile),default=0)]
if __name__=='__main__':
 o=[]
 for g in range(10):
  words=[list(map(int,z.split()[2:]))for z in (A/f'recdata/{g}.log').read_text().splitlines()if z.startswith('REC ')]
  end=list(map(int,(A/f'recdata/{g}.out').read_bytes().split()))
  if words[-1]!=end:words.append(end)
  for k,(p,q)in enumerate(zip(words,words[1:]),1):o.append([g,k,len(p),*obs(p,q)])
 with (D/'raw/oracle.csv').open('w')as f:w=csv.writer(f);w.writerow('id k n min_free_jobs min_free_common_runs num_runs fixed_jobs longest_movable'.split());w.writerows(o)
 for i in (3,4):print(i,[(k,sum(z[i]<=k for z in o))for k in [1,2,3,4,6,8,12,20]],'of',len(o))
