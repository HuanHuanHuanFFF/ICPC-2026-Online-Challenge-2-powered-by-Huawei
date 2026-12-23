from itertools import pairwise
def splitcodes(old,dst,edges,mode='median'):
 n=len(dst);A={x:i for i,x in enumerate(old)};D={x:i for i,x in enumerate(dst)};src=[[]for _ in dst]
 for x,y in edges:src[D[y]].append(D[x])
 debt=[j for j in range(n-1)if A[dst[j]]>A[dst[j+1]]];cut=set();bits=[];trace=[]
 while any(j not in cut for j in debt):
  dr=[j for j in debt if j not in cut];p=[0]*n;grp=-1;ranges=[];classes=[]
  for j,x in enumerate(dst):
   if j==0 or j-1 in cut:grp+=1;ranges.append([])
   classes.append(grp);p[j]=1<<j
   for i in src[j]:p[j]|=p[i]
   if j and j-1 not in cut:p[j]|=p[j-1]
  for j in dr:ranges[classes[j]].append(j)
  # One candidate per group, then choose a maximal compatible set while favouring balanced open debt.
  pool=[]
  for rs in ranges:
   if not rs:continue
   cand=rs[(len(rs)-1)//2]if mode!='low'else rs[len(rs)//3];pool.append((cand,len(rs)))
  if mode=='sparse':
   conflicts={q:sum(bool(p[max(q,x)]>>(min(q,x)+1)&1)for x,_ in pool if x!=q)for q,_ in pool};pool.sort(key=lambda v:(conflicts[v[0]],-v[1],v[0]))
  else:pool.sort(key=lambda v:(-v[1],v[0]))
  ch=[]
  for j,size in pool:
   if not any((p[max(j,k)]>>(min(j,k)+1))&1 for k in ch):ch.append(j)
  assert ch;events=sum(1<<(j+1)for j in ch);new=[int(bool(v&events))for v in p];assert all(not(new[j]and not new[j+1])for j in range(n-1)if j not in cut)
  assert all(new[D[x]]<=new[D[y]]for x,y in edges);before=len(dr);cut.update(j for j in range(n-1)if not new[j]and new[j+1]);bits.append(new);trace.append([len(pool),len(ch),before,len(cut)])
 cur=list(old);states=[]
 for b in bits[::-1]:cur=[x for x in cur if not b[D[x]]]+[x for x in cur if b[D[x]]];states.append(cur)
 assert cur==dst;return states,trace
