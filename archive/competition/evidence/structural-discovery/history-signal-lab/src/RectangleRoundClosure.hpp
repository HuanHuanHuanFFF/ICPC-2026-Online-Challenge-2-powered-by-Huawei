#pragma once
#include "RectangleCover.hpp"
namespace roundrect{
using meetjoin::Root;
using meetjoin::vector;
using Bits=std::bitset<tb::MAXN>;
struct Scope{
 bool represented=false,wasIdeal=true;
 int first=-1,last=-1;
};
inline Scope scan(const Root&P,const Root&Q,const vector<int>&w,std::span<const int>H={}){
 const int n=P.w.size()-1;
 if(n<1||Q.w.size()!=P.w.size()||w.size()!=P.w.size()||w[0])throw std::invalid_argument("real structural comparison among full original orders");
 Bits cut,exists;
 for(int x:H){if(x<1||x>n||cut[x])throw std::invalid_argument("deleted true name");cut[x]=true;}
 vector<int>ix(n+1),p{0},q{0},z{0};
 for(int x=1;x<=n;x++)if(!cut[x])ix[x]=z.size(),z.push_back(x);
 z.resize(1);const int N=n-H.size();
 if(!N)return {true,true,0,0};
 for(int i=1;i<=n;i++){
  if(ix[P.w[i]])p.push_back(ix[P.w[i]]);
  if(ix[Q.w[i]])q.push_back(ix[Q.w[i]]);
  int x=w[i];if(x<1||x>n||exists[x])throw std::invalid_argument("one actual complete task order");
  exists[x]=true;
  if(ix[x])z.push_back(ix[x]);
 }
 rectanglecover::Chart C(p,q),R(meetjoin::reverse(p),meetjoin::reverse(q));
 Bits left,right;int a=0,b=N;bool good=true;
 for(int i=1;i<=N;i++){
  left[z[i]]=true;auto p=C.count(left);
  if(p.number<0)good=false;
  if(p.number==1&&a==i-1)a=i;
  right[z[N+1-i]]=true;auto q=R.count(right);
  if(q.number<0)good=false;
  if(q.number==1&&b==N+1-i)b=N-i;
 }
 return {a>=b,good,b,a};
}
}
