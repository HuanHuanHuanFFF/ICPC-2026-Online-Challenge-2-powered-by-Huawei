#pragma once
#include "MeetJoin.hpp"
namespace rectanglebirth {
using meetjoin::Root;
using meetjoin::vector;
using Bits=std::bitset<tb::MAXN>;
struct Result{vector<int>names;int cut=-1,trials=0,maxBlocked=0;bool found=false,complete=true;};
// Only concerns projected member sets. Draft need not satisfy original dates,
// precedence, or C. Keeping these preconditions separate is intentional.
struct Check{
 const Root&A,&B;
 const vector<int>&D;
 const int n;
 int visits=0,checks=0;
 Check(const Root&a,const Root&b,const vector<int>&d):A(a),B(b),D(d),n(d.size()-1){
  if(n<1||A.w.size()!=D.size()||B.w.size()!=D.size()||D[0])throw std::invalid_argument("three named task orders");
  Bits p;
  for(int i=1;i<=n;i++){
   if(D[i]<1||D[i]>n||p[D[i]])throw std::invalid_argument("draft IDs");
   p[D[i]]=true;
  }
 }
 std::array<int,3> bad(const Bits&H,int c,bool reverse)const{
  // Immediately before inspecting z, kept inspected identities from
  // the active half are exactly those eligible as x/y witnesses.
  int a=0,b=0,x=0,y=0;
  for(int j=1;j<=n;j++){
   int i=reverse?n+1-j:j,z=D[i];
   if(H[z])continue;
   int az=reverse?n+1-A.pos[z]:A.pos[z],bz=reverse?n+1-B.pos[z]:B.pos[z];
   if(a>=az&&b>=bz)return {x,y,z};
   if(reverse?i>c:i<=c){
    if(az>a)a=az,x=z;
    if(bz>b)b=bz,y=z;
   }
  }
  return {0,0,0};
 }
 std::array<int,3> obstruction(const Bits&H,int c)const{
  auto b=bad(H,c,false);return b[0]?b:bad(H,c,true);
 }
 bool rec(int b,int c,Bits&H,const Bits&never,vector<int>&ids,Result&Z,double until){
  if(!(++visits&255)&&double(std::clock())/CLOCKS_PER_SEC>=until){Z.complete=false;return false;}
  auto w=obstruction(H,c);
  if(!w[0])return true;
  ++Z.trials;
  std::sort(w.begin(),w.end());int branches=0,prev=0;
  for(int x:w)if(x!=prev){prev=x;branches+=!never[x];}
  Z.maxBlocked=std::max(Z.maxBlocked,3-branches);
  if(!b||!branches)return false;
  prev=0;
  for(int x:w)if(x!=prev){
   prev=x;if(never[x])continue;
   ids.push_back(x);H[x]=true;
   if(rec(b-1,c,H,never,ids,Z,until))return true;
   ids.pop_back();H[x]=false;
   if(!Z.complete)return false;
  }
  return false;
 }
 Result minimum(int cap,const Bits&never={},double until=1e90,std::span<const int>cuts={}){
  if(cap<0||cap>3)throw std::invalid_argument("bounded physical donor obstruction order");
  Result Z;visits=0;
  for(int b=0;b<=cap;b++)for(int c=0;c<(cuts.empty()?n+1:int(cuts.size()));c++){
   if(double(std::clock())/CLOCKS_PER_SEC>=until){Z.complete=false;return Z;}
   int t=cuts.empty()?c:cuts[c];if(t<0||t>n)throw std::invalid_argument("invalid real draft cut");
   Bits H;vector<int>I;
   if(rec(b,t,H,never,I,Z,until)){
    Z.found=true;Z.names=std::move(I);Z.cut=t;return Z;
   }
   if(!Z.complete)return Z;
  }
  return Z;
 }
};
}
