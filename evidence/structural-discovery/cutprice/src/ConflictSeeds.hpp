#pragma once
#include "CutPrice.hpp"
#include <set>
#include <string>
namespace cutprice {
enum class Debt:int{clean=0,window=1,dag=2,budget=3,seam=4};
struct Hit{Debt kind=Debt::clean;int x=0,t=0,orient=0,other=0,mag=0;};
struct Seed{Gate g;double priority=0;Debt kind=Debt::clean;int dist=0;};
struct Proposal{std::vector<Gate>gg;int witness=0,source=0;Debt kind=Debt::clean;};
class Planner{
 public:
 Router&rt; const Graph &d;const std::vector<int>&p;int n;
 std::vector<L>po,pp,pc,ps,pr;std::vector<int> freq;std::vector<unsigned char> recent;
 explicit Planner(Router&r):rt(r),d(r.d),p(r.p),n(r.n),po(n+1),pp(n+1),pc(n+1),ps(n+1),pr(n+1){
  for(int i=0;i<n;i++){int x=p[i];po[i+1]=po[i]+d.O[x];pp[i+1]=pp[i]+d.P[x];pc[i+1]=pc[i]+po[i]*d.P[x];ps[i+1]=ps[i]+d.s(i?p[i-1]:0,x);pr[i+1]=pr[i]+d.r(i?p[i-1]:0,x);}
 }
 // Canonical (all unassigned use root order) not an optimum and often violates constraints.
 bool canonical(std::vector<Gate> gs,std::vector<int>&v)const{
  std::sort(gs.begin(),gs.end(),[](auto&a,auto&b){return a.slot<b.slot;});int end=0;std::bitset<N>mask;
  for(const auto&g:gs){if(g.w.empty()||g.slot<end||g.slot+int(g.w.size())>n)return false;end=g.slot+g.w.size();for(int x:g.w){if(x<1||x>n||mask[x])return false;mask.set(x);}}
  v.clear();v.reserve(n);int j=0,h=0;for(int i=0;i<n;){if(h<int(gs.size())&&i==gs[h].slot){v.insert(v.end(),gs[h].w.begin(),gs[h].w.end());i+=gs[h++].w.size();}else{while(j<n&&mask[p[j]])j++;if(j==n)return false;v.push_back(p[j++]);i++;}}
  return int(v.size())==n;
 }
 L shiftCost(int x,int target)const{
  int old=rt.ix[x];if(old==target)return 0;int l=std::min(old,target),r=std::max(old,target)+1;
  L O=po[r]-po[l]-d.O[x],P=pp[r]-pp[l]-d.P[x];L z=L(d.O[x])*P-L(d.P[x])*O;return old>target?z:-z;
 }
 struct Quick{L c=0,g=0,r=0;int badw=0,bade=0;double rank=0;};
 // A single gate can be canonically scored from at most seven old contiguous pieces.
 Quick quick(int x,int y,int t)const{
  int i=rt.ix[x],j=rt.ix[y],u=std::min(i,j),v=std::max(i,j),f=0,q=0;
  std::array<std::pair<int,int>,7>a;auto push=[&](int l,int r){if(l<r)a[f++]={l,r};};
  int cut=t;cut+=u<cut;cut+=v<cut;
  for(auto [l,r]:{std::pair{0,u},std::pair{u+1,v},std::pair{v+1,n}})push(l,std::min(r,cut));
  push(i,i+1);push(j,j+1);for(auto [l,r]:{std::pair{0,u},std::pair{u+1,v},std::pair{v+1,n}})push(std::max(l,cut),r);
  Quick h;h.c=d.C0;h.g=d.Q;L so=0;int tail=0;
  for(int k=0;k<f;k++){auto[l,r]=a[k];L pay=pp[r]-pp[l];h.c+=pc[r]-pc[l]-po[l]*pay+so*pay;so+=po[r]-po[l];
   h.g+=d.s(tail,p[l])+ps[r]-ps[l+1];h.r+=d.r(tail,p[l])+pr[r]-pr[l+1];q+=r-l;tail=p[r-1];}
  auto pos=[&](int z){if(z==x)return t;if(z==y)return t+1;int i0=rt.ix[z],g0=i0-(i<i0)-(j<i0);return g0+2*(g0>=t);};
  // Only moved anchors may reverse DAG arcs. Window violations of background are
  // counted in diagnose(), not here, to avoid O(n) per raw slot. Endpoints must fit.
  for(int z:{x,y}){for(int u0:rt.prev[z])h.bade+=pos(u0)>=pos(z);for(int u0:rt.next[z])if(u0!=x&&u0!=y)h.bade+=pos(z)>=pos(u0);}
  h.badw=!(d.lo[x]<=t&&t<=d.hi[x])+!(d.lo[y]<=t+1&&t+1<=d.hi[y]);
  h.rank=double(h.g-rt.base.G)/std::max<L>(1,rt.base.G)-2.e-6*double(h.r-rt.base.R)-double(h.c-rt.base.C)/d.B;
  return h;
 }
 std::vector<Hit> diagnose(const Gate&g,std::vector<int>&canon)const{
  std::vector<Hit>h;if(!canonical({g},canon))return h;std::vector<int> ix(n+1);std::bitset<N>locked;for(int x:g.w)locked.set(x);
  for(int i=0;i<n;i++)ix[canon[i]]=i;
  for(int i=0;i<n;i++){int x=canon[i];if(locked[x])continue;if(i<d.lo[x]||i>d.hi[x]){int t=std::clamp(i,d.lo[x],d.hi[x]);h.push_back({Debt::window,x,t,0,0,(t>i?t-i:i-t)+(d.lo[x]==d.hi[x]?4:0)});}}
  for(auto [x,y]:d.arcs)if(ix[x]>=ix[y]){if(!locked[x])h.push_back({Debt::dag,x,std::clamp(std::min(rt.ix[x],ix[y]-1),d.lo[x],d.hi[x]),1,y,ix[x]-ix[y]+1});
   if(!locked[y])h.push_back({Debt::dag,y,std::clamp(std::max(rt.ix[y],ix[x]+1),d.lo[y],d.hi[y]),-1,x,ix[x]-ix[y]+1});}
  auto e=assess(d,canon);
  if(e.C>d.B&&h.empty()){
   std::vector<L>a(n+1);for(int x:g.w)for(int z:p)if(!locked[z]&&(ix[x]<ix[z])!=(rt.ix[x]<rt.ix[z])){
    L d0=ix[x]<ix[z]?L(d.O[x])*d.P[z]-L(d.O[z])*d.P[x]:L(d.O[z])*d.P[x]-L(d.O[x])*d.P[z];
    if(d0>0)a[z]+=d0;}
   for(int x:p)if(a[x])h.push_back({Debt::budget,x,rt.ix[x],0,0,int(std::min<L>(a[x],2000000000LL))});
  }
  if(h.empty())for(int i=0;i+1<n;i++){int x=canon[i],y=canon[i+1],ox=rt.ix[x]+1,oy=rt.ix[y]-1;
   if((locked[x]&&locked[y])||(ox<n&&p[ox]==y))continue;
   double leak=(rt.w(x,ox<n?p[ox]:0)+rt.w(oy>=0?p[oy]:0,y))*.5-rt.w(x,y);
   int mag=int(std::round(leak*1.e8));if(!locked[x])h.push_back({Debt::seam,x,i,1,y,mag});if(!locked[y])h.push_back({Debt::seam,y,i+1,-1,x,mag});}
  std::stable_sort(h.begin(),h.end(),[](auto&a,auto&b){if(a.kind!=b.kind)return int(a.kind)<int(b.kind);if(a.mag!=b.mag)return a.mag>b.mag;return std::tie(a.x,a.t,a.orient)<std::tie(b.x,b.t,b.orient);});
  return h;
 }
 // mode 0 raw edge price, 1 edge + incumbent slot travel, 2 edge + canonical hard/fee signals.
 std::vector<Seed> seeds(int want,int mode,int maxband,RNG&rng){
  std::vector<Seed> all;std::vector<int> order=p;for(int i=n-1;i;i--)std::swap(order[i],order[rng.index(i+1)]);
  if(mode>=3&&(freq.size()!=d.S.size()||recent.size()!=d.S.size()))throw std::invalid_argument("history prior requires explicit frozen, prior-only inventory");
  for(int x:order){int u=rt.ix[x],sx=u+1<n?p[u+1]:0;
   std::array<std::vector<std::pair<double,int>>,3> top;
   for(int y:p){int v=rt.ix[y],dd=std::abs(v-1-u);if(x==y||sx==y||dd+2>maxband||!rt.possibleEdge(x,y))continue;
    int l=std::max(d.lo[x],d.lo[y]-1),r=std::min(d.hi[x],d.hi[y]-1);if(l>r)continue;
    int py=v?p[v-1]:0,b=dd<=9?0:dd<=33?1:2;double q=rt.w(x,y)-.5*(rt.w(x,sx)+rt.w(py,y));
    if(mode==1)q-=.20*dd/(n*double(n));if(mode>=3){int h=x*(n+1)+y;
     if(mode==3&&!recent[h])continue;if(mode==4){if(!freq[h])continue;q+=double(freq[h]);}
     if(mode==5)q+=.14*std::log1p(double(freq[h]))/std::max(1,n);}
    auto &row=top[b];row.push_back({q,y});}
   for(auto &row:top){int len=std::min<int>(2,row.size());std::partial_sort(row.begin(),row.begin()+len,row.end(),std::greater<>());for(int j=0;j<len;j++){
    auto[raw,y]=row[j];auto [l,r]=rt.slotBounds(x,y);if(l>r)continue;int v=rt.ix[y];Seed best;best.priority=-1e100;
    std::array<int,5> ts{u,v-1,(u+v-1)/2,(3*u+v-1)/4,(u+3*v-3)/4};
    for(int t:ts){t=std::clamp(t,l,r);int len2=std::max({u,v,t+1})-std::min({u,v,t})+1;if(len2>maxband)continue;
     auto q=quick(x,y,t);double z=raw;if(mode==2||mode==5){z+=.48*q.rank-.09*q.bade/std::max(1,n);z-=.2*std::max(0.,double(q.c-d.B)/d.B);}
     else if(mode==1)z-=.08*(std::abs(u-t)+std::abs(v-t-1))/(n*double(n));
     if(z>best.priority){best.g={t,{x,y}};best.kind=q.bade?Debt::dag:q.c>d.B?Debt::budget:Debt::seam;best.priority=z;best.dist=len2;}}
    if(!best.g.w.empty())all.push_back(best);}}
  }
  std::stable_sort(all.begin(),all.end(),[](auto&a,auto&b){return a.priority>b.priority;});
  // Deterministic once RNG fixed. Stratify distance and avoid letting one tail dominate.
  std::vector<Seed>res;std::set<std::pair<int,int>>used;std::vector<int>tail(n+1);
  for(int tier=0;tier<4&&(int)res.size()<want;tier++)for(int step=0;step<want&&(int)res.size()<want;step++)for(int b=0;b<3&&(int)res.size()<want;b++){
   for(auto&s:all){int u=s.g.w[0],v=s.g.w[1],j=s.dist<=12?0:s.dist<=40?1:2;if(j!=b||tail[u]>=1+tier||used.count({u,v}))continue;
    used.insert({u,v});++tail[u];res.push_back(s);break;}}
  return res;
 }
 // mode 0: one gate only; 1: random witness task & partner; 2: actual conflict + raw partner;
 // 3: actual conflict + original-graph local companion price / transport; 4: actual witness singleton.
 Proposal companion(const Seed &seed,int mode,RNG&rng,int maxBand,int alt=0)const{
  Proposal out{{seed.g},0,0,Debt::clean};if(mode==0)return out;std::vector<int> v;auto hits=diagnose(seed.g,v);if(v.empty())return out;
  int g0=seed.g.slot,g1=g0+seed.g.w.size()-1;std::bitset<N> lock;for(int x:seed.g.w)lock.set(x);
  if(mode==1){std::vector<int>possible;for(int i=0;i<n;i++)if(!lock[p[i]]&&std::min(std::abs(i-g0),std::abs(i-g1))<maxBand)possible.push_back(p[i]);
   if(possible.empty())return out;int xx=possible[rng.index(possible.size())];hits={Hit{Debt::clean,xx,rt.ix[xx],0,0,0}};}
  for(int hh=0;hh<std::min<int>(5,hits.size());hh++){
   const auto &h=hits[(hh+std::min<int>(alt,int(hits.size())-1))%hits.size()];int x=h.x,t=h.t;
   if(t>=g0&&t<=g1)continue;
   if(mode==4){int mn=std::min({rt.ix[seed.g.w[0]],rt.ix[seed.g.w[1]],rt.ix[x],t,g0}),mx=std::max({rt.ix[seed.g.w[0]],rt.ix[seed.g.w[1]],rt.ix[x],t,g1});
    if(mx-mn+1<=maxBand){out.gg.push_back({t,{x}});out.witness=x;out.kind=h.kind;return out;}continue;}
   double best=-1e100;Gate gg;int src=0;
   for(int sign:{1,-1}){if(h.orient&&h.orient!=sign&&hh==0&&h.kind==Debt::seam)continue;
    const int st=sign>0?t:t-1,en=st+1;if(st<0||en>=n||!(en<g0||g1<st))continue;
    for(int z:p){if(z==x||lock[z])continue;int u=sign>0?x:z,y=sign>0?z:x,at=sign>0?en:st;
     if(rt.ix[u]+1==rt.ix[y]||d.lo[z]>at||d.hi[z]<at||!rt.possibleEdge(u,y))continue;
     int mn=std::min({st,g0,rt.ix[seed.g.w[0]],rt.ix[seed.g.w[1]],rt.ix[x],rt.ix[z]});
     int mx=std::max({en,g1,rt.ix[seed.g.w[0]],rt.ix[seed.g.w[1]],rt.ix[x],rt.ix[z]});if(mx-mn+1>maxBand)continue;
     bool preced=true;for(int i=0;i<int(seed.g.w.size());i++){int a=seed.g.w[i],ia=g0+i;for(auto [k,ik]:{std::pair{u,st},std::pair{y,en}})if((rt.anc[k][a]&&ia>=ik)||(rt.anc[a][k]&&ik>=ia))preced=false;}
     if(!preced)continue;double val=rt.w(u,y);
     if(mode==1)val=double(rng()>>11)*(1./9007199254740992.);
     if(mode==3){int sl=st?v[st-1]:0,sr=en+1<n?v[en+1]:0;double side=sign>0?rt.w(y,sr):rt.w(sl,u);
      int iz=rt.ix[z],zprev=iz?p[iz-1]:0,znext=iz+1<n?p[iz+1]:0;double breakz=rt.w(zprev,z)+rt.w(z,znext)-rt.w(zprev,znext);
      val+=.48*side-.5*breakz-.45*double(shiftCost(z,at))/d.B;}
     if(val>best){best=val;gg={st,{u,y}};src=z;}
    }
   }
   if(!gg.w.empty()){out.gg.push_back(gg);out.witness=x;out.source=src;out.kind=h.kind;return out;}
  }
  return out;
 }
};
} //namespace cutprice
