// Exact task/slot support for the interval matching of already closed
// windows (no additional DAG propagation from the tested singleton).
#pragma once
#include "CalendarGeometry.hpp"
namespace cutprice {
class HallTightMask{
 public:
 int n,N0;bool possible=true;
 std::vector<int>left,right,lo,hi,prefix;
 explicit HallTightMask(const std::vector<int>&l,const std::vector<int>&r):n(int(l.size())-1),N0(n+1),
  left(n,0),right(n,n-1),lo(l),hi(r),prefix(N0*N0){
  if(n<1||n>=N||int(r.size())!=n+1)throw std::invalid_argument("bad saturated interval dimensions");
  auto at=[&](int i,int j)->int&{return prefix[i*N0+j];};
  for(int x=1;x<=n;x++){
   if(l[x]<0||l[x]>r[x]||r[x]>=n){possible=false;return;}
   ++at(l[x]+1,r[x]+1);
  }
  for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)at(i,j)+=at(i-1,j)+at(i,j-1)-at(i-1,j-1);
  std::vector<int>tail(n,-1),head(n,n);
  for(int a=0;a<n;a++)for(int b=a;b<n;b++){
   int d=at(n,b+1)-at(a,b+1);
   if(d>b-a+1){possible=false;return;}
   if(d==b-a+1){tail[a]=std::max(tail[a],b);head[b]=std::min(head[b],a);}
  }
  for(int a=0;a<n;a++)for(int t=a;t<=tail[a];t++)left[t]=std::max(left[t],a);
  for(int b=0;b<n;b++)for(int t=head[b];t<=b;t++)right[t]=std::min(right[t],b);
 }
 int slack(int a,int b)const{
  if(a<0||b>=n||a>b)throw std::invalid_argument("bad Hall slack interval");
  return b-a+1-prefix[n*N0+b+1]+prefix[a*N0+b+1];
 }
 std::bitset<N> mask(int x)const{
  std::bitset<N>r;
  if(x<1||x>n)throw std::invalid_argument("bad requested task support");
  if(!possible)return r;
  for(int t=lo[x];t<=hi[x];t++)if(lo[x]>=left[t]&&hi[x]<=right[t])r.set(t);
  return r;
 }
};
} // namespace cutprice
