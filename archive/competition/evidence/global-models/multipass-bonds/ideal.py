from itertools import pairwise
def codecert(old,dst,arrows):
 n=len(old);ix={x:i for i,x in enumerate(old)};parent={x:[]for x in old};pos={x:i for i,x in enumerate(dst)};runs={};r=0
 for j,x in enumerate(dst):
  if j and ix[dst[j-1]]>ix[x]:r+=1
  runs[x]=r
 for x,y in arrows:assert ix[x]<ix[y]and pos[x]<pos[y];parent[y].append(x)
 c={};dp={};back={};prev=0
 for j,x in enumerate(dst):
  M=0;best=0;b=None
  for y in parent[x]:
   M|=c[y];v=dp[y]+(runs[x]!=runs[y])
   if v>best:best=v;b=y
  dp[x]=best;back[x]=b;q=prev+int(j>0 and runs[x]!=runs[dst[j-1]])
  k=(M&~q).bit_length();z=q if k==0 else((q>>k)<<k)|(M&((1<<k)-1));assert z>=q and z&M==M;c[x]=z;prev=z
 end=max(dst,key=dp.get);chain=[];h=dp[end]
 while end is not None:chain.append(end);end=back[end]
 unary={x:(1<<runs[x])-1 for x in old}
 k=c[dst[-1]].bit_length()
 if k>r:c=unary;k=r
 low=max(h,r.bit_length());assert low<=k<=r
 replays=[]
 for lab in (c,unary):
  path=[];cur=list(old)
  for b in range(max(lab.values()).bit_length()):
   cur=[x for x in cur if not(lab[x]>>b&1)]+[x for x in cur if lab[x]>>b&1]
   p={x:i for i,x in enumerate(cur)};assert all(p[x]<p[y]for x,y in arrows)
   path.append(cur)
  assert cur==list(dst);replays.append(path)
 return dict(desc=r,uncon=r.bit_length(),depth_h=h,chain=chain[::-1],lower=low,actual=k,codes=c,paths=replays)
