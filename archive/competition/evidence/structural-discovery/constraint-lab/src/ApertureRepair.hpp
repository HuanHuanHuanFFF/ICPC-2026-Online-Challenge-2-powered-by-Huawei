// A hard fee failure in a finite guide-room portfolio can recruit
// a signed donor across one of its actual fixed prefix boundaries.
// Build the minimal enlarged physical room from ORIGINAL tasks,
// then add one fee donor plus the old purchased relative motion.
#pragma once
#include "GuideAperture.hpp"
#include "MultiGuideCalendar.hpp"
namespace cutprice {
class ApertureRepair{
 public:
 const Graph&d;int n;
 explicit ApertureRepair(const Graph&D):d(D),n(D.n){}
 struct Options{
  int mode=0,tries=12,outside=34,keep=2,room=45;
  bool feeTier=false;double limit=0.;
  std::function<double()>now;
  std::function<bool()>stop;
 };
 struct Result{
  bool seen=false,expired=false,direct=false;int tried=0,born=0,core=0,postRooms=0,mergedCuts=0,loanSpan=0,localNovel=0;
  L cap=0,deficit=0;
  Candidate best;std::vector<Candidate>seeds;
  std::vector<std::vector<int>>guides;
 };
 Result run(const std::vector<int>&p,const std::vector<std::vector<int>>&past,const Options&o)const{
  if(o.mode<0||o.mode>2||o.tries<1||o.outside<2||o.outside>58||o.keep<1||o.keep>4||o.room<2)
   throw std::invalid_argument("bad aperture conflict extension");
  auto P=assess(d,p);if(!P.valid)throw std::invalid_argument("aperture repair needs earlier legal anchor");
  Result R;R.best={p,P};R.cap=o.feeTier?P.C:d.B;
  auto stop=[&](){if(o.stop&&o.stop()){R.expired=true;return true;}return false;};
  auto time=[&](){return o.now?o.now():0.;};
  auto until=[&](double f){return time()+std::max(.003,f*(o.limit-time()));};
  GuideAperture X(d);GuideAperture::Options q;q.feeCap=R.cap;q.rooms=o.room;
  double pre=until(.41),pLocal=until(.28);q.stop=[&](){return stop()||(o.now&&time()>=pre);};
  q.localStop=[&](){return o.now&&time()>=pLocal;};
  auto a=X.run(p,past,q);
  auto keep=[&](const auto&g){
   if(!g.seen)return;
   for(auto&v:g.seeds){R.seeds.push_back(v);if(!R.seen||v.e.score>R.best.e.score){R.seen=true;R.best=v;}}
  };
  keep(a);R.deficit=a.deficit;
  if(!R.deficit||a.failed.empty()||stop())return R;
  int L=a.failedL,H=a.failedR;std::vector<int>rank(n+1),at(n+1);
  for(int i=0;i<n;i++)rank[p[i]]=i,at[a.failed[i]]=i;
  int guardX=0,guardY=0;cutprice::L gain=std::numeric_limits<cutprice::L>::min()/4;
  for(int i=L;i<H;i++)for(int j=i+1;j<H;j++){
   int x=p[i],y=p[j];if(at[x]<at[y])continue;
   cutprice::L c=cutprice::L(d.O[y])*d.P[x]-cutprice::L(d.O[x])*d.P[y];
   if(c>gain){gain=c;guardX=y;guardY=x;}
  }
  if(!guardX)return R;
  if(past.size()>16)return R;
  std::vector<std::bitset<N>>inv(n+1),stock(n+1);
  for(int i=1;i<n;i++)stock[p[i-1]].set(p[i]);
  std::vector<std::vector<int>>ranks;
  for(auto&w:past){
   std::bitset<N>s;std::vector<int>z(n+1);
   for(int i=0;i<n;i++){int x=w[i];z[x]=i;inv[x]|=s;s.set(x);}
   for(int i=1;i<n;i++)stock[w[i-1]].set(w[i]);
   ranks.push_back(std::move(z));
  }
  unsigned all=(1u<<ranks.size())-1;
  auto cut=GuideAperture::cuts(p,ranks);
  struct Donor{int u=0,v=0,l=0,r=0;cutprice::L fee=0;double key=0.;};
  std::vector<Donor>menu;
  for(int i=std::max(0,L-o.outside);i<std::min(n,H+o.outside);i++){
   if(stop())return R;
   for(int j=i+1;j<std::min(n,H+o.outside);j++){
    if((i>=L&&i<H)==(j>=L&&j<H))continue;
    int l=std::min(i,L),r=std::max(j+1,H);if(r-l>o.outside)continue;
    int x=p[i],y=p[j];cutprice::L c=cutprice::L(d.O[y])*d.P[x]-cutprice::L(d.O[x])*d.P[y];
    if(o.mode!=1&&(c>=0||inv[x][y]))continue;
    if(o.mode==1&&c<0&&!inv[x][y])continue;
    double value=std::log1p(std::abs(double(c)))-.095*(r-l)+.4*(cut[i>=L?H:L]==all);
    menu.push_back({y,x,l,r,-c,value});
   }
  }
  std::sort(menu.begin(),menu.end(),[](auto a,auto b){
   if(a.key!=b.key)return a.key>b.key;
   return std::tie(a.u,a.v,a.l,a.r)<std::tie(b.u,b.v,b.l,b.r);
  });
  std::set<std::vector<int>>known{p};for(auto&x:past)known.insert(x);
  std::bitset<N>merged;
  double stage=until(.35);
  for(auto z:menu){
   if(stop()||R.tried>=o.tries||R.born>=o.keep||(o.now&&time()>=stage))break;
   ++R.tried;int n0=z.r-z.l;Graph d0(n0);d0.B=d.B;
   for(int i=1;i<=n0;i++){
    int x=p[z.l+i-1];d0.O[i]=d.O[x];d0.P[i]=d.P[x];
    d0.lo[i]=std::max(0,d.lo[x]-z.l);d0.hi[i]=std::min(n0-1,d.hi[x]-z.l);
   }
   for(auto[x,y]:d.arcs)if(rank[x]>=z.l&&rank[x]<z.r&&rank[y]>=z.l&&rank[y]<z.r)
    d0.arcs.emplace_back(rank[x]-z.l+1,rank[y]-z.l+1);
   CalendarGeometry F(d0);MultiGuideCalendar G(F);
   auto label=[&](int x){return rank[x]-z.l+1;};
   std::array<std::pair<int,int>,2>wants{{{label(guardX),label(guardY)},{label(z.u),label(z.v)}}};
   std::vector<int>hint;for(int j=z.l;j<z.r;j++)hint.push_back(label(a.failed[j]));
   auto t=G.run(wants,hint);if(t.code){
    if(t.core&&!((t.core>>1)&1))throw std::logic_error("retaining already feasible raw purchase caused false core");
    R.core+=bool(t.core);continue;
   }
   auto q=p;for(int j=0;j<n0;j++)q[z.l+j]=p[z.l+t.p[j]-1];
   auto e=assess(d,q);if(e.badw||e.bade)throw std::logic_error("donor aperture did not preserve actual outside geometry");
   if(!known.insert(q).second)continue;
   bool novel=false;for(int i=1;i<n;i++)novel|=!stock[q[i-1]][q[i]];
   if(o.mode!=2&&e.valid&&e.C<=R.cap&&novel){
    R.seeds.push_back({q,e});R.direct=true;
    if(!R.seen||e.score>R.best.e.score){R.seen=true;R.best={q,e};}
   }
   R.guides.push_back(std::move(q));++R.born;R.loanSpan=std::max(R.loanSpan,n0);
   auto qr=ranks;
   std::vector<int>w(n+1);for(int i=0;i<n;i++)w[R.guides.back()[i]]=i;
   qr.push_back(std::move(w));
   auto c=GuideAperture::cuts(p,qr);
   for(int t=1;t<n;t++)if(cut[t]==all&&c[t]!=(all*2+1))merged.set(t);
  }
  R.mergedCuts=merged.count();
  if(!R.born||stop())return R;
  std::vector<std::vector<int>>next;
  if(o.mode!=2)next=R.guides;next.insert(next.end(),past.begin(),past.end());
  GuideAperture::Options s;s.rooms=o.room;s.feeCap=R.cap;s.stop=stop;
  double t=until(.66);s.localStop=[&](){return o.now&&time()>=t;};
  auto b=X.run(p,next,s);R.postRooms=b.rooms;R.localNovel=b.newLocal;keep(b);
  return R;
 }
};
} // namespace cutprice
