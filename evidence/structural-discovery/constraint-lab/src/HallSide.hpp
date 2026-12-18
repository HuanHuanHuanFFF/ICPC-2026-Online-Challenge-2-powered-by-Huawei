#pragma once
#include "CutPrice.hpp"
#include <bit>
#include <queue>
namespace cutprice {
struct SideCert{
 enum Kind:int{none=0,locked=1,date=2,global_hall=3,side_edge=4,side_date=5,side_hall=6,capacity=7};
 Kind kind=none;int a=-1,b=-1,bin=-1,h=0;std::vector<int>jobs;
};
struct GateCalendar{
 const Graph&d;const Router&r;int n;
 std::vector<int> slot,at,u,lo,hi,parentLow,parentHi,frank;
 std::vector<std::vector<int>> pred,succ;
 SideCert gate;
 GateCalendar(const Graph&g,const Router&rt,const std::vector<Gate>&pin):d(g),r(rt),n(g.n),slot(n,-1),at(n+1,-1),lo(n+1,-1),hi(n+1,-1),parentLow(n+1,-1),parentHi(n+1,-1),frank(n+1,-1),pred(n+1),succ(n+1){
  for(const Gate&gg:pin){
   if(gg.slot<0||gg.slot+int(gg.w.size())>n||gg.w.empty()){gate.kind=SideCert::locked;return;}
   for(int j=0;j<int(gg.w.size());j++){int x=gg.w[j],t=gg.slot+j;
    if(x<1||x>n||at[x]>=0||slot[t]>=0||t<d.lo[x]||t>d.hi[x]){gate.kind=SideCert::locked;gate.jobs={x};return;}
    at[x]=t;slot[t]=x;}
  }
  std::vector<int>f;for(int t=0;t<n;t++)if(slot[t]<0)f.push_back(t);
  std::vector<int>locked;for(int x:r.p)if(at[x]>=0)locked.push_back(x);else u.push_back(x);
  for(int x:locked)for(int y:locked)if(r.anc[y][x]&&at[x]>=at[y]){gate.kind=SideCert::locked;gate.jobs={x,y};return;}
  for(int i=0;i<int(u.size());i++){
   int x=u[i],a=d.lo[x],b=d.hi[x];frank[x]=i;
   for(int y:locked){if(r.anc[x][y])a=std::max(a,at[y]+1);if(r.anc[y][x])b=std::min(b,at[y]-1);}
   lo[x]=std::lower_bound(f.begin(),f.end(),a)-f.begin();hi[x]=int(std::upper_bound(f.begin(),f.end(),b)-f.begin())-1;
  }
  for(auto [x,y]:d.arcs)if(at[x]<0&&at[y]<0){pred[y].push_back(x);succ[x].push_back(y);}
  for(int i:u)for(int j:succ[i])if(lo[j]<lo[i]+1){lo[j]=lo[i]+1;parentLow[j]=i;}
  for(auto i=u.rbegin();i!=u.rend();++i)for(int j:succ[*i])if(hi[*i]>hi[j]-1){hi[*i]=hi[j]-1;parentHi[*i]=j;}
  for(int x:u)if(lo[x]>hi[x]){gate.kind=SideCert::date;gate.jobs={x};return;}
  auto cmp=[&](int a,int b){return std::tie(hi[a],frank[a])>std::tie(hi[b],frank[b]);};
  std::priority_queue<int,std::vector<int>,decltype(cmp)> pq(cmp);std::vector<std::vector<int>>arrive(u.size());
  for(int x:u)arrive[lo[x]].push_back(x);
  for(int t=0;t<int(u.size());t++){
   for(int x:arrive[t])pq.push(x);
   if(pq.empty()||hi[pq.top()]<t){gate.kind=SideCert::global_hall;
    std::vector<int>count(u.size());int best=int(u.size())+1;
    for(int l=0;l<int(u.size());l++){std::fill(count.begin(),count.end(),0);for(int x:u)if(lo[x]>=l)++count[hi[x]];
     int c=0;for(int h=l;h<int(u.size());h++){c+=count[h];if(c>h-l+1&&h-l+1<best){best=h-l+1;gate.a=l;gate.b=h;}}}
    if(gate.a<0)throw std::logic_error("unsound global Hall attempt");
    gate.h=gate.b-gate.a+1;for(int x:u)if(lo[x]>=gate.a&&hi[x]<=gate.b)gate.jobs.push_back(x);return;}
   pq.pop();
  }
 }
 // Check exact windows+DAG feasibility for this complete fixed prefix/bin membership.
 // boundaries are compressed slot lower/exclusive upper, starting 0 ending u.size().
 SideCert membership(const std::vector<int>&b,const std::vector<int>&f)const{
  if(gate.kind!=SideCert::none)return gate;
  const int k=int(f.size())-1;
  if(int(b.size())<=n||k<1||f[0]!=0||f.back()!=int(u.size())||!std::is_sorted(f.begin(),f.end()))throw std::invalid_argument("bad side roles");
  std::vector<std::vector<int>> v(k);SideCert ret;
  for(int x:u){if(b[x]<0||b[x]>=k)throw std::invalid_argument("unplaced side task");v[b[x]].push_back(x);}
  for(int j=0;j<k;j++)if(v[j].size()>size_t(f[j+1]-f[j])){
    ret.kind=SideCert::capacity;ret.bin=j;ret.jobs=v[j];ret.h=f[j+1]-f[j];return ret;}
  for(int x:u)for(int y:succ[x])if(b[x]>b[y]){ret.kind=SideCert::side_edge;ret.jobs={x,y};return ret;}
  for(int j=0;j<k;j++){
   int a=f[j],z=f[j+1],sz=z-a;if(!sz)continue;std::vector<int> histL(sz),histR(sz);
   for(int x:v[j]){
    if(lo[x]>=z||hi[x]<a){ret.kind=SideCert::side_date;ret.bin=j;ret.jobs={x};return ret;}
    ++histL[std::max(0,lo[x]-a)];++histR[std::min(hi[x],z-1)-a];}
   for(int i=0,ct=0;i<sz;i++){
    ct+=histR[i];if(ct>i+1){ret.kind=SideCert::side_hall;ret.a=a;ret.b=a+i;ret.h=i+1;ret.bin=j;
     for(int x:v[j])if(hi[x]<=a+i)ret.jobs.push_back(x);return ret;}}
   for(int i=sz-1,ct=0;i>=0;i--){
    ct+=histL[i];if(ct>sz-i){ret.kind=SideCert::side_hall;ret.a=a+i;ret.b=z-1;ret.h=sz-i;ret.bin=j;
     for(int x:v[j])if(lo[x]>=a+i)ret.jobs.push_back(x);return ret;}}
  }
  return ret;
 }
 // Deadline-guarded weighted EDF, global or fixed bins. Feasibility independent
 // of key as long as the membership and locked windows used above are immutable.
 std::vector<int> decode(const std::vector<int>&b={},const std::vector<int>&f={},const std::function<double(int,int,int)>&value={},const std::function<void(int,int)>&emit={})const{
  const int m=u.size();const bool fixed=!f.empty();
  if(gate.kind!=SideCert::none|| (fixed&&membership(b,f).kind!=SideCert::none))return {};
  std::vector<int>l=lo,h=hi,open(n+1),count(m),state(n+1);
  for(int x:u){open[x]=pred[x].size();if(fixed){l[x]=std::max(l[x],f[b[x]]);h[x]=std::min(h[x],f[b[x]+1]-1);}++count[h[x]];}
  std::vector<int>out;out.reserve(n);int t=0;
  for(int i=0;i<n;i++){
   if(slot[i]>=0){out.push_back(slot[i]);if(emit)emit(slot[i],i);continue;}
   int sum=0,j=t;for(;j<m;j++){sum+=count[j];if(sum>=j-t+1)break;}
   if(j>=m||sum!=j-t+1)throw std::logic_error("bad EDF guard");
   int x0=0;double best=-1.e100;
   for(int x:u)if(!open[x]&&!state[x]&&l[x]<=t&&h[x]<=j){
    if(h[x]<t)throw std::logic_error("guard let deadline expire");
    double w=value?value(x,i,out.empty()?0:out.back()):0.;
    if(!x0||w>best){best=w;x0=x;}}
   if(!x0)throw std::logic_error("no schedulable job with valid interval matching");
   out.push_back(x0);if(emit)emit(x0,i);state[x0]=1;--count[h[x0]];for(int y:succ[x0])--open[y];++t;
  }
  auto s=assess(d,out);if(s.badw||s.bade)throw std::logic_error("calendar decoder missed window/DAG");return out;
 }
};
} //namespace cutprice
