// A graph-only sequencer. The exact earliest tight Hall prefix determines
// which ready jobs can be emitted, including the next position after a choice.
#pragma once
#include "CalendarGeometry.hpp"
#include <cmath>
namespace cutprice {
struct CalendarOpts{
 double fee=1.5,look=.66,eta=.015;int first=0,commit=2;
 uint64_t seed=0;std::function<bool()>stop;std::span<const CalendarGeometry::Bound>fix;
};
struct CalendarWork{L nodes=0,pairs=0,hardFee=0;int at=0,peak=0,limited=0,locks=0;L floor=0,paid=0;bool expired=false,budget=false;};
class HallSchedule{
 public:
 using Bound=CalendarGeometry::Bound;
 const CalendarGeometry&g;const Graph&d;int n;
 std::vector<int>pre;
 explicit HallSchedule(const CalendarGeometry&c):g(c),d(c.d),n(d.n),pre(n+1){for(int x=1;x<=n;x++)for(int y:g.next[x])++pre[y];}
 struct Dates{std::vector<int>l,h;bool ok=true;};
 Dates dates(std::span<const Bound>fix)const{
  Dates a{g.e,g.f,true};
  for(auto q:fix){
   if(q.x<1||q.x>n||q.lo<0||q.hi>=n||q.lo>q.hi){a.ok=false;return a;}
   const auto*u=&g.dist[q.x*(n+1)],*v=&g.to[q.x*(n+1)];
   for(int x=1;x<=n;x++){
    if(u[x]>=0)a.l[x]=std::max(a.l[x],q.lo+u[x]);if(v[x]>=0)a.h[x]=std::min(a.h[x],q.hi-v[x]);
    if(a.l[x]>a.h[x])a.ok=false;
   }
  }
  return a;
 }
 struct Prefix{int current=0,tight=0,after0=0,after1=0;};
 static Prefix prefix(const std::vector<int>&sl,int t){
  int n=sl.size();Prefix r{t,n,n,n};
  for(int h=t;h<n;h++){
   if(sl[h]<0)throw std::logic_error("query on invalid prefix geometry");
   if(!sl[h]){r.tight=std::min(r.tight,h);if(h>t)r.after0=std::min(r.after0,h);}
   if(sl[h]==1&&h>t)r.after1=std::min(r.after1,h);
  }
  return r;
 }
 static int following(const Prefix&p,int due){return std::min(p.after0,p.after1<due?p.after1:INT_MAX);}
 struct Price{
  L C0=0;std::vector<L>loss,debt;
  Price(const CalendarGeometry&g,const Dates&a):C0(g.d.C0),loss((g.n+1)*(g.n+1)),debt(g.n+1){
   const auto&d=g.d;int n=g.n;
   for(int x=1;x<=n;x++)for(int y=x+1;y<=n;y++){
    L u=L(d.O[x])*d.P[y],v=L(d.O[y])*d.P[x],m=std::min(u,v);
    if(a.h[x]<a.l[y]||g.dist[x*(n+1)+y]>=0)m=u;
    else if(a.h[y]<a.l[x]||g.dist[y*(n+1)+x]>=0)m=v;
    C0+=m;loss[x*(n+1)+y]=u-m;loss[y*(n+1)+x]=v-m;debt[x]+=u-m;debt[y]+=v-m;
   }
  }
 };
 std::optional<Candidate> construct(const CalendarOpts&o,CalendarWork&log)const{
  auto stop=[&](){return o.stop&&o.stop();};if(stop()){log.expired=true;return {};}
  if(!g.contains(o.fix))return {};
  Dates a=dates(o.fix);if(!a.ok)throw std::logic_error("proved calendar with incompatible dates");
  const int D=n+1;Price tax(g,a);log.floor=tax.C0;
  if(tax.C0>d.B){log.budget=true;return {};}
  std::vector<int>sl(n),left=pre;std::vector<unsigned char>used(n+1);std::vector<int>word;word.reserve(n);
  for(int x=1;x<=n;x++)++sl[a.h[x]];
  for(int h=0,acc=0;h<n;h++){acc+=sl[h];sl[h]=h+1-acc;}
  int tail=0;double scale=std::max<L>(1,d.Q+L(n-1)*74000),fee=o.fee/d.B;
  auto w=[&](int x,int y){return double(d.s(x,y))/scale-2.e-6*d.r(x,y);};
  auto noise=[&](int x,int t){
   if(!o.seed)return 0.;uint64_t z=o.seed^(uint64_t(x)*17260447151215557ULL)^(uint64_t(t)*76866016698637757ULL);
   z^=z>>28;z*=967914680820361ULL;z^=z>>21;return (double(uint32_t(z>>32))/4294967296.-.5)*o.eta/n;};
  auto put=[&](int x){
   int t=word.size();auto p=prefix(sl,t);
   if(used[x]||left[x]||a.l[x]>t||a.h[x]>p.tight||tax.debt[x]<0||log.paid+tax.debt[x]+tax.C0>d.B)
    throw std::logic_error("admissible tape move lost its exact certificate");
   log.paid+=tax.debt[x];word.push_back(x);used[x]=1;tail=x;
   for(int i=t;i<a.h[x];i++)--sl[i];for(int v:g.next[x])--left[v];
   for(int y=1;y<=n;y++)if(!used[y])tax.debt[y]-=tax.loss[y*D+x];
  };
  while(int(word.size())<n){
   if(stop()){log.expired=true;return {};}
   int t=word.size();log.at=t;auto p=prefix(sl,t);
   std::vector<std::pair<double,int>>first;first.reserve(n);
   std::array<std::vector<int>,2>second;int lastTier[2]{p.after0,std::min(p.after0,p.after1)};
   for(int x=1;x<=n;x++)if(!used[x]){
    if(left[x]==0&&a.l[x]<=t&&a.h[x]<=p.tight){
     ++log.nodes;L charge=tax.debt[x];if(charge<0)throw std::logic_error("negative feasible incremental rank fee");
     if(tax.C0+log.paid+charge>d.B){++log.hardFee;continue;}
     double v=w(tail,x)-fee*charge+noise(x,t);
     if(a.h[x]==t)++log.limited;
     first.push_back({v,x});
    }
    if(o.look>0&&t+1<n&&left[x]==0&&a.l[x]<=t+1)for(int q=0;q<2;q++)if(a.h[x]<=lastTier[q])second[q].push_back(x);
   }
   log.peak=std::max(log.peak,int(first.size()));
   if(first.empty()){log.budget=true;return {};}
   if(o.first>0&&int(first.size())>o.first){
    std::partial_sort(first.begin(),first.begin()+o.first,first.end(),std::greater<>());first.resize(o.first);
   }
   double hi=-1.e200;int x0=-1,y0=-1;
   for(auto [z,x]:first){
    int follow=following(p,a.h[x]),cat=follow==lastTier[0]?0:1,j0=-1;double s0=-1.e200;
    if(o.look>0&&t+1<n){
     auto pair=[&](int y){
      if(y==x||used[y])return;
      ++log.pairs;
      L dy=tax.debt[y]-tax.loss[y*D+x];
      if(dy<0)throw std::logic_error("negative pair fee in live Hall cone");
      if(tax.C0+log.paid+tax.debt[x]+dy>d.B){++log.hardFee;return;}
      double w0=w(x,y)-fee*dy+noise(y,t+1);
      if(w0>s0){s0=w0;j0=y;}
     };
     for(int y:second[cat])pair(y);
     for(int y:g.next[x])if(left[y]==1&&!used[y]&&a.l[y]<=t+1&&a.h[y]<=follow)pair(y);
     if(j0<0)continue;
    }
    z+=o.look*(j0>=0?s0:0.);if(z>hi){hi=z;x0=x;y0=j0;}
   }
   if(x0<0){log.budget=true;return {};}
   put(x0);if(o.commit>=2&&y0>=0)put(y0);
  }
  auto e=assess(d,word);if(!e.valid||e.C!=tax.C0+log.paid)throw std::logic_error("constructed Hall route failed full original scorer");
  for(auto q:o.fix){int pos=std::find(word.begin(),word.end(),q.x)-word.begin();if(pos<q.lo||pos>q.hi)throw std::logic_error("uncommitted hard calendar witness");}
  log.at=n;return Candidate{word,e};
 }
};
} //namespace cutprice
