#pragma once
#include "MeetJoin.hpp"
namespace rectanglecover{
using meetjoin::Root;
using meetjoin::vector;
using Bits=std::bitset<tb::MAXN>;
struct Answer{
 // Number of rectangles -1 means measurably outside the consensus ideal.
 int number=-1,witnessInside=0,witnessOutside=0,maximal=0;
 vector<std::pair<int,int>>corners;
};
struct Chart{
 const int n;
 const vector<int>A,B;
 vector<int>a,b;
 Chart(vector<int>p,vector<int>q):n(int(p.size())-1),A(std::move(p)),B(std::move(q)),a(n+1),b(n+1){
  if(n<1||n>500||B.size()!=A.size()||A[0]||B[0])throw std::invalid_argument("two real charts with sentinel");
  for(int i=1;i<=n;i++){
   int x=A[i],y=B[i];
   if(x<1||x>n||y<1||y>n||a[x]||b[y])throw std::invalid_argument("invalid two parents");
   a[x]=b[y]=i;
  }
 }
 Answer count(const Bits&S,bool materialize=false)const{
  Answer Z;
  std::array<int,501>M{},minA{};
  int w=0,latest=0;
  for(int i=n;i>0;i--){
   int x=A[i];
   if(S[x]){
    if(b[x]>latest)M[w++]=x,latest=b[x];
   }else if(b[x]<=latest){
    Z.witnessInside=M[w-1];Z.witnessOutside=x;return Z;
   }
  }
  Z.number=0;Z.maximal=w;
  if(!w)return Z;
  int t=n+1;minA[0]=t;
  for(int i=1;i<=n;i++){
   int x=B[i];if(!S[x])t=std::min(t,a[x]);
   minA[i]=t;
  }
  for(int first=w-1;first>=0;){
   int y=M[first],lim=minA[b[y]],j=first;
   if(a[y]>=lim)throw std::logic_error("positive maximal outside its own ideal");
   while(j>0&&a[M[j-1]]<lim)--j;
   if(materialize)Z.corners.emplace_back(a[M[j]],b[y]);
   ++Z.number;first=j-1;
  }
  return Z;
 }
 struct Route{
  int best=-1,actualCut=-1,meetOnlyMiss=0,unionOnlyMiss=0,nonIdealCuts=0;
  vector<int>meet,rev,upper;
 };
 Route whole(const vector<int>&z)const{
  Route Q;if(z.size()!=A.size()||z[0])throw std::invalid_argument("calendar word IDs");
  Chart R(meetjoin::reverse(A),meetjoin::reverse(B));Bits M,X;
  Q.meet.resize(n+1);Q.rev.resize(n+1);Q.upper.resize(n+1);
  int rho=0,nu=0;
  for(int i=1;i<=n;i++){
   int x=z[i],y=z[n+1-i];
   if(x<1||x>n||y<1||y>n||M[x])throw std::invalid_argument("all task IDs exactly once");
   M[x]=X[y]=true;
   int p=count(M).number,q=R.count(X).number;
   Q.meet[i]=p;Q.rev[i]=q;
   if(p!=1)++Q.meetOnlyMiss;
   if(q!=1)++Q.unionOnlyMiss;
  }
  vector<int>late(n+2);
  for(int i=n;i>=0;i--){
   int q=Q.rev[n-i];if(q<0)nu=n+1;else nu=std::max(nu,q);
   late[i]=nu;
  }
  for(int i=0;i<=n;i++){
   int p=Q.meet[i];if(p<0)rho=n+1;else rho=std::max(rho,p);
   int q=std::max(rho,late[i]);Q.upper[i]=q;
   if(q>n){Q.upper[i]=-1;++Q.nonIdealCuts;continue;}
   if(Q.best<0||q<Q.best)Q.best=q,Q.actualCut=i;
  }
  return Q;
 }
 // All necessary and sufficient exterior names to lift from the raw
 // consensus relation to make W structurally consecutive. Original
 // DAG/calendar/fee may still make the request physically impossible.
 vector<int> interposed(const vector<int>&W,bool&reversed)const{
  reversed=false;std::array<int,501>which{};
  for(size_t i=0;i<W.size();i++){
   int x=W[i];if(x<1||x>n||which[x])throw std::invalid_argument("invalid named word");
   which[x]=i+1;
  }
  for(int x:W)for(int y:W)if(which[x]>which[y]&&a[x]<a[y]&&b[x]<b[y])reversed=true;
  vector<int>V;
  for(int z=1;z<=n;z++)if(!which[z]){
   bool up=false,down=false;
   for(int x:W){
    up|=a[z]<a[x]&&b[z]<b[x];
    down|=a[x]<a[z]&&b[x]<b[z];
   }
   if(up&&down)V.push_back(z);
  }
  return V;
 }
 // A proof-producing synthesizer using only an explicit requested original
 // word and these two previous physical parents. No original windows or
 // hard B are assumed here; the caller must check them on the returned draft.
 vector<int> schedule(const vector<int>&W,bool other=false)const{
  if(W.empty()||W.size()>size_t(n))return {};
  std::array<int,501>which{};Bits left;
  for(size_t i=0;i<W.size();i++){
   int x=W[i];if(x<1||x>n||which[x])return {};
   which[x]=i+1;
  }
  for(int y:W)for(int x:W)if(which[x]>which[y]&&a[x]<a[y]&&b[x]<b[y])return {};
  for(int z=1;z<=n;z++)if(!which[z]){
   bool upstream=false,downstream=false;
   for(int x:W){
    upstream|=a[z]<a[x]&&b[z]<b[x];
    downstream|=a[x]<a[z]&&b[x]<b[z];
   }
   if(upstream&&downstream)return {};
   left[z]=upstream;
  }
  auto&K=other?B:A;vector<int>w;w.reserve(n+1);w.push_back(0);
  for(int i=1;i<=n;i++)if(left[K[i]])w.push_back(K[i]);
  w.insert(w.end(),W.begin(),W.end());
  for(int i=1;i<=n;i++)if(!left[K[i]]&&!which[K[i]])w.push_back(K[i]);
  return w;
 }
};
}
