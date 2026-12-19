"""Restricted support certificate for specified inherited or new adjacency demands on one CF scheduling spine."""
from collections import defaultdict
from itertools import pairwise
def words(root,req):
 nxt={};pre={}
 for l,r in req:
  if l==r or(l in nxt and nxt[l]!=r)or(r in pre and pre[r]!=l):return
  nxt[l]=r;pre[r]=l
 allw=[];seen=set()
 for x in root:
  if x not in pre:
   w=[]
   while x not in seen:
    w.append(x);seen.add(x)
    if x not in nxt:break
    x=nxt[x]
   allw.append(w)
 if len(seen)==len(root):return allw
def arrange(root,W,prefer_rail=False):
 n=len(root);I={x:i for i,x in enumerate(root)};fromto=[(I[w[0]],I[w[-1]])for w in W];d0=sum(I[x]>I[y]for w in W for x,y in pairwise(w));bal=[0]*n
 for s,e in fromto:bal[s]+=1;bal[e]-=1
 c=0;pref=[]
 for v in bal:c+=v;pref.append(c)
 z=max(pref,default=0);times=[z-s for s in pref];a=list(range(n))
 def rootof(x):
  while a[x]!=x:a[x]=a[a[x]];x=a[x]
  return x
 def unite(x,y):a[rootof(x)]=rootof(y)
 for s,e in fromto:unite(s,e)
 for i,v in enumerate(times):
  if v:unite(i,(i+1)%n)
 need=int(len({rootof(s)for s,e in fromto})>1)
 if need:z+=1;times=[b+1 for b in times]
 # Compact integer Hierholzer: directed ring arc multiplicities may reach n.
 arc=defaultdict(list)
 for k,(s,e)in enumerate(fromto):arc[s].append((e,k))
 st=[(fromto[0][0],-1)] if fromto else [];out=[]
 while st:
  s=st[-1][0]
  if arc[s] and (not prefer_rail or not times[s]):st.append(arc[s].pop());continue
  if times[s]:times[s]-=1;st.append(((s+1)%n,-1));continue
  v,k=st.pop()
  if k>=0:out.append(k)
 ks=out[::-1];assert sorted(ks)==list(range(len(W)))
 if ks:
  cuts=[j for j,w in enumerate(ks)if fromto[ks[j-1]][1]>fromto[w][0]];assert len(cuts)==z or(len(ks)==1 and fromto[ks[0]][0]==fromto[ks[0]][1]and z==0)
  if cuts:j=cuts[0];ks=ks[j:]+ks[:j]
 seq=[x for k in ks for x in W[k]];d=d0+max(0,z-1);assert sum(I[x]>I[y]for x,y in pairwise(seq))==d
 return dict(desc=d,passes=d.bit_length(),internal=d0,wraps=z,disconnected=int(need),order=seq,word_order=ks)
def apply_passes(root,dest):
 ix={x:i for i,x in enumerate(root)};area={};k=0
 for j,x in enumerate(dest):
  if j and ix[dest[j-1]]>ix[x]:k+=1
  area[x]=k
 cur=list(root)
 for b in range(k.bit_length()):cur=[x for x in cur if not(area[x]>>b&1)]+[x for x in cur if area[x]>>b&1]
 assert cur==dest
 return k.bit_length()
