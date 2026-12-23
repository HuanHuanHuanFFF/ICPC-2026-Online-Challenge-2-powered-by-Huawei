// CF2291A -- conflict-indexed capacitated stable routing, independently implemented.
// Task IDs 1..n, slots and band inclusive 0..n-1; edge Q/S/R in integer thousandths.
// Object copies modest data but borrows Graph and Root for their complete lifetime.
// Score() is the public untransformed single-instance score; approximate search
// ranks cannot be used for hard pruning. No network, no global RNG/clock.
#pragma once
#include <algorithm>
#include <array>
#include <bitset>
#include <cmath>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>
namespace cutprice {
using L=std::int64_t;
constexpr int K=3, N=512;
struct RNG{uint64_t s; explicit RNG(uint64_t v):s(v){}uint64_t operator()(){auto z=(s+=0x9e3779b97f4a7c15ull);z=(z^(z>>30))*0xbf58476d1ce4e5b9ull;z=(z^(z>>27))*0x94d049bb133111ebull;return z^(z>>31);}int index(int n){return int((*this)()%unsigned(std::max(1,n)));}};
struct Graph{
 int n=0;L B=1,C0=0,Q=0;std::vector<int>O,P,lo,hi,S,R;std::vector<std::pair<int,int>>arcs;
 explicit Graph(int n_=0):n(n_),O(n+1),P(n+1),lo(n+1),hi(n+1,n-1),S((n+1)*(n+1)),R((n+1)*(n+1)){}
 int s(int x,int y)const{return S[x*(n+1)+y];} int r(int x,int y)const{return R[x*(n+1)+y];}
};
struct Eval{L C=0,G=0,R=0;int badw=0,bade=0;bool valid=false;double score=0;};
inline double score(const Graph&d,L C,L G,L R){
 const L denom=d.Q+100000LL*(d.n-1);return 100.*(denom?double(G)/double(denom):1.)*std::exp(-double(C)/d.B-2.e-6*double(R));
}
inline Eval assess(const Graph&d,const std::vector<int>&p){
 Eval e;e.C=d.C0;e.G=d.Q;std::vector<int> ix(d.n+1,-1);if(int(p.size())!=d.n)return e;L o=0;int last=0;
 for(int i=0;i<d.n;i++){int x=p[i];if(x<1||x>d.n||ix[x]!=-1)return e;ix[x]=i;e.badw+=i<d.lo[x]||i>d.hi[x];e.C+=o*d.P[x];o+=d.O[x];e.G+=d.s(last,x);e.R+=d.r(last,x);last=x;}
 for(auto [x,y]:d.arcs)e.bade+=ix[x]>=ix[y];e.valid=!e.badw&&!e.bade&&e.C<=d.B;
 if(e.valid)e.score=score(d,e.C,e.G,e.R);return e;
}
struct Gate{int slot=0;std::vector<int>w;};
struct Options{int width=20,pad=6,maxBand=144;bool hardHall=true;int routingPolicy=1; // 1 adds a mild projected-window ranking penalty
 int keep=1; bool debug=false;
};
struct Stats{L calls=0,rejectBand=0,rejectGate=0,rejectArc=0,rejectDomain=0,rejectHall=0,rejectEmpty=0,nodes=0,terminals=0,over=0,feasible=0,improving=0,emitted=0;};
struct Candidate{std::vector<int>p;Eval e;}; using Emit=std::function<void(const Candidate&)>;
struct RouteResult{bool ok=false;Candidate best;int band=0;};
class Router{
 public:
 const Graph &d;const std::vector<int>&p;int n;std::vector<int> ix;Eval base;
 std::vector<std::bitset<N>> pred,anc,des;std::vector<std::vector<int>>prev,next;Stats stat;
 Router(const Graph &g,const std::vector<int>&root):d(g),p(root),n(g.n),ix(n+1,-1),pred(n+1),anc(n+1),des(n+1),prev(n+1),next(n+1){
  if(n<=0||n>500)throw std::invalid_argument("n outside licensed problem");
  base=assess(d,p);if(!base.valid)throw std::invalid_argument("router requires a complete legal root");
  for(int j=0;j<n;j++)ix[p[j]]=j;
  for(auto [x,y]:d.arcs){pred[y].set(x);prev[y].push_back(x);next[x].push_back(y);}
  for(int x:p)for(int y:prev[x]){anc[x]|=anc[y];anc[x].set(y);}
  for(int i=n-1;i>=0;i--){int x=p[i];for(int y:next[x]){des[x]|=des[y];des[x].set(y);}}
 }
 double w(int x,int y)const{return double(d.s(x,y))/std::max<L>(base.G,1)-2.e-6*d.r(x,y);}
 bool possibleEdge(int x,int y)const{
  return x!=y&&!anc[x].test(y)&&(!anc[y].test(x)||(des[x]&anc[y]).none());
 }
 std::pair<int,int> slotBounds(int x,int y)const{
  int a=std::max(d.lo[x],d.lo[y]-1),b=std::min(d.hi[x],d.hi[y]-1);
  if(!possibleEdge(x,y))return {1,0};
  auto bef=(anc[x]|anc[y]),aft=(des[x]|des[y]);bef.reset(x);bef.reset(y);aft.reset(x);aft.reset(y);
  a=std::max<int>(a,bef.count());b=std::min<int>(b,n-2-int(aft.count()));return {a,b};
 }
 struct State{std::array<std::bitset<N>,K> bins;std::array<int,K>used{},tail{};std::array<L,K>o{},pay{};L dc=0,gs=0,rs=0;double rank=0;int diverg=0;};
 using DepthTrace=std::function<void(int,bool,const std::vector<State>&)>;DepthTrace trace; // NULL in every blind/production run; read-only before and after width truncation.
 RouteResult route(std::vector<Gate> gates,const Options&cfg,const Emit& emit={}){
  RouteResult out;++stat.calls;const int k=int(gates.size()),bN=k+1;if(k<=0||bN>K){++stat.rejectGate;return out;}
  std::sort(gates.begin(),gates.end(),[](const Gate&a,const Gate&b){return a.slot<b.slot;});
  std::vector<int> ag(n+1,-1),apos(n+1,-1);int lo=n,hi=-1,end=0;
  for(int a=0;a<k;a++){
   auto&t=gates[a];int h=t.w.size();
   if(h==0||t.slot<end||t.slot<0||t.slot+h>n){++stat.rejectGate;return out;}end=t.slot+h;
   lo=std::min(lo,t.slot);hi=std::max(hi,end-1);
   for(int j=0;j<h;j++){int x=t.w[j];if(x<1||x>n||ag[x]!=-1||t.slot+j<d.lo[x]||t.slot+j>d.hi[x]){++stat.rejectGate;return out;}
    ag[x]=a;apos[x]=t.slot+j;lo=std::min(lo,ix[x]);hi=std::max(hi,ix[x]);}
  }
  lo=std::max(0,lo-cfg.pad);hi=std::min(n-1,hi+cfg.pad);out.band=hi-lo+1;
  if(hi-lo+1>cfg.maxBand){++stat.rejectBand;return out;}
  for(auto [x,y]:d.arcs)if(ag[x]>=0&&ag[y]>=0&&apos[x]>=apos[y]){++stat.rejectArc;return out;}
  // Including paths through tasks outside or free tasks is important for two gates.
  for(auto &b:gates)for(int x:b.w)for(auto &c:gates)for(int y:c.w)if(anc[y].test(x)&&apos[x]>=apos[y]){++stat.rejectArc;return out;}
  std::array<int,K> st{},cap{},Ltail{},Rhead{};
  for(int b=0;b<bN;b++){st[b]=b?gates[b-1].slot+gates[b-1].w.size():lo;cap[b]=(b==k?hi+1:gates[b].slot)-st[b];
   Ltail[b]=b?gates[b-1].w.back():(lo?p[lo-1]:0);Rhead[b]=b==k?(hi+1<n?p[hi+1]:0):gates[b].w.front();}
  std::vector<int> freev;for(int j=lo;j<=hi;j++)if(ag[p[j]]<0)freev.push_back(p[j]);int f=freev.size();if((cfg.width<=0&&f>10)||cfg.width>768)throw std::invalid_argument("exhaustive requires <=10 free tasks; beam width <=768");
  int full=(1<<bN)-1;std::vector<int>dom(f,0);std::vector<std::array<L,K>>gateDelta(f);std::array<L,K>zeroLL{};
  L dca=0,outerG=base.G,outerR=base.R;
  for(int j=lo;j<=std::min(n-1,hi+1);j++){int x=j?p[j-1]:0,y=p[j];outerG-=d.s(x,y);outerR-=d.r(x,y);}
  std::vector<int> aw;for(auto &v:gates){for(int j=0;j<int(v.w.size());j++){int x=v.w[j];if(j){outerG+=d.s(v.w[j-1],x);outerR+=d.r(v.w[j-1],x);}aw.push_back(x);}}
  for(int i=0;i<int(aw.size());i++)for(int j=i+1;j<int(aw.size());j++){int x=aw[i],y=aw[j];if(ix[x]>ix[y])dca+=L(d.O[x])*d.P[y]-L(d.O[y])*d.P[x];}
  for(int i=0;i<f;i++){int x=freev[i];int lb=0,ub=k;
   for(int a:aw){if(anc[x].test(a))lb=std::max(lb,ag[a]+1);if(anc[a].test(x))ub=std::min(ub,ag[a]);}
   for(int b=0;b<bN;b++){bool ok=(b>=lb&&b<=ub&&cap[b]>0&&st[b]<=d.hi[x]&&d.lo[x]<=st[b]+cap[b]-1);if(ok)dom[i]|=1<<b;
    L z=0;for(int a:aw){L xa=L(d.O[x])*d.P[a],ax=L(d.O[a])*d.P[x];bool old=ix[x]<ix[a],now=b<=ag[a];if(old!=now)z+=now?xa-ax:ax-xa;}gateDelta[i][b]=z;}
   if(!dom[i]){++stat.rejectDomain;return out;}
  }
  // Hall subset capacities are exact for relaxed bins, only necessary for actual routing.
  std::vector<std::array<int,1<<K>> hall(f+1);for(int i=f-1;i>=0;i--){hall[i]=hall[i+1];for(int m=1;m<full;m++)hall[i][m]+=(dom[i]&m)==dom[i];}
  auto hallok=[&](int i,const std::array<int,K>&used){for(int m=1;m<full;m++){int rem=0;for(int b=0;b<bN;b++)if(m>>b&1)rem+=cap[b]-used[b];if(hall[i][m]>rem)return false;}return true;};
  if(cfg.hardHall&&!hallok(0,{})){++stat.rejectHall;return out;}
  std::vector<L> po(f+1),pp(f+1),ps(f+1),pr(f+1);std::vector<std::array<L,K>>gg(f+1);
  for(int i=0;i<f;i++){int x=freev[i];po[i+1]=po[i]+d.O[x];pp[i+1]=pp[i]+d.P[x];ps[i+1]=ps[i]+(i?d.s(freev[i-1],x):0);pr[i+1]=pr[i]+(i?d.r(freev[i-1],x):0);
   for(int b=0;b<bN;b++)gg[i+1][b]=gg[i][b]+gateDelta[i][b];}
  // Exact extension price under a frozen, possibly infeasible canonical completion.
  // O(k^2) per beam node; no unproved bound is used to eliminate a node.
  auto project=[&](const State&z,int i,int&clash,L&C,L&G,L&R){
   L dc=z.dc;G=outerG+z.gs;R=outerR+z.rs;int h=i;clash=0;
   for(int b=0;b<bN;b++){
    int len=cap[b]-z.used[b],a=h,t=h+=len,tail=z.tail[b];
    if(len){
     dc+=gg[t][b]-gg[a][b];L so=po[t]-po[a],sp=pp[t]-pp[a];
     for(int j=b+1;j<bN;j++)dc+=so*z.pay[j]-sp*z.o[j];
     G+=d.s(tail,freev[a])+ps[t]-ps[a+1]+d.s(freev[t-1],Rhead[b]);R+=d.r(tail,freev[a])+pr[t]-pr[a+1]+d.r(freev[t-1],Rhead[b]);
     // Cheap ranking hint only (not a count of all violations).
     if(cfg.routingPolicy){int x=freev[a],y=freev[t-1],at=st[b]+z.used[b],to=st[b]+cap[b]-1;clash+=!(dom[a]>>b&1)||d.lo[x]>at||d.hi[x]<at;clash+=!(dom[t-1]>>b&1)||d.lo[y]>to||d.hi[y]<to;}
    }else{G+=d.s(tail,Rhead[b]);R+=d.r(tail,Rhead[b]);}
   }
   C=base.C+dc;};
  auto rank=[&](State&z,int i){L c,g,r;int bad;project(z,i,bad,c,g,r);z.rank=double(g)/std::max<L>(1,base.G)-double(c)/d.B-2.e-6*r;
   z.rank-=2.*std::max(0.,double(c-d.B)/d.B)+0.10*bad/std::max(1,n);};
  std::vector<State>q(1),t;q[0].dc=dca;for(int b=0;b<bN;b++)q[0].tail[b]=Ltail[b];int peak=1;
  for(int i=0;i<f;i++){
   t.clear();t.reserve(q.size()*bN);int x=freev[i];
   for(auto &z:q)for(int b=0;b<bN;b++)if(dom[i]>>b&1){
    int at=st[b]+z.used[b];if(z.used[b]==cap[b]||at<d.lo[x]||at>d.hi[x])continue;bool dag=true;
    for(int j=b+1;j<bN;j++)if((z.bins[j]&pred[x]).any()){dag=false;break;}if(!dag)continue;
    std::array<int,K>u=z.used;++u[b];if(cfg.hardHall&&!hallok(i+1,u))continue;
    State v=z;v.used=u;L delta=gateDelta[i][b];for(int j=b+1;j<bN;j++)delta+=L(d.O[x])*z.pay[j]-L(d.P[x])*z.o[j];
    v.dc+=delta;v.gs+=d.s(z.tail[b],x);v.rs+=d.r(z.tail[b],x);v.tail[b]=x;v.pay[b]+=d.P[x];v.o[b]+=d.O[x];v.bins[b].set(x);
    rank(v,i+1);t.push_back(v);++stat.nodes;}
   if(t.empty()){++stat.rejectEmpty;return out;}
   peak=std::max(peak,(int)t.size());if(trace)trace(i+1,false,t);
   if(cfg.width>0&&(int)t.size()>cfg.width){auto cmp=[](const State&a,const State&b){return a.rank>b.rank;};std::nth_element(t.begin(),t.begin()+cfg.width,t.end(),cmp);t.resize(cfg.width);}
   if(trace)trace(i+1,true,t);q.swap(t);
  }
  std::vector<std::pair<double,int>> finals;
  for(int i=0;i<int(q.size());i++){auto&z=q[i];L c,g,r;int bad;project(z,f,bad,c,g,r);++stat.terminals;
   if(c>d.B){++stat.over;continue;}++stat.feasible;
   double sc=score(d,c,g,r);stat.improving+=sc>base.score+1.e-11;
   finals.emplace_back(sc,i);
  }
  std::sort(finals.begin(),finals.end(),[](const auto&a,const auto&b){if(a.first!=b.first)return a.first>b.first;return a.second<b.second;});
  int nr=int(finals.size());if(cfg.keep>=0)nr=std::min(nr,std::max(cfg.keep,1));
  for(int h=0;h<nr;h++){auto[idxscore,ind]=finals[h];auto &z=q[ind];std::vector<int>v;v.reserve(n);
   v.insert(v.end(),p.begin(),p.begin()+lo);for(int b=0;b<bN;b++){for(int x:freev)if(z.bins[b][x])v.push_back(x);if(b<k)v.insert(v.end(),gates[b].w.begin(),gates[b].w.end());}v.insert(v.end(),p.begin()+hi+1,p.end());
   Eval e=assess(d,v);L c,g,r;int bad;project(z,f,bad,c,g,r);if(!e.valid||e.C!=c||e.G!=g||e.R!=r)throw std::logic_error("router witness arithmetic disagreement");
   Candidate cand{std::move(v),e};if(h==0){out.ok=true;out.best=cand;}if(emit){emit(cand);++stat.emitted;}
  }
  return out;
 }
};
} // namespace cutprice
