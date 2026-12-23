// CF2291A -- conflict-indexed capacitated stable routing, independently implemented.
// Task IDs 1..n, slots and band inclusive 0..n-1; edge Q/S/R in integer thousandths.
// Object copies modest data but borrows Graph and Root for their complete lifetime.
// Score() is the public untransformed single-instance score; approximate search
// ranks cannot be used for hard pruning. No network, no global RNG/clock.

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

#include <functional>
#pragma GCC optimize("O3,unroll-loops")
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cstdint>
#include <cmath>
#include <algorithm>
#include <vector>
#include <array>
#include <bitset>
#include <numeric>
#include <cassert>
#include <memory>
using namespace std;using ll=long long;constexpr int N=508;double LIMIT=4.52;
inline double cpu(){return clock()*(1./CLOCKS_PER_SEC);}namespace Input {char buf[1<<16];int x=0,y=0;
inline int next(){if(x>=y){x=0;y=(int)fread(buf,1,sizeof buf,stdin);if(!y)return 0;}return buf[x++];}
ll read(bool f=false){int c=next();while(c<=32&&c)c=next();ll a=0;while(c>='0'&&c<='9'){a=a*10+c-'0'; c=next();}
if(f){int k=1000;a*=k;if(c=='.'){c=next();while(c>='0'&&c<='9'){k/=10;a+=k*(c-'0');c=next();}}}return a;}}
uint64_t seed=14536031621304249141ULL;inline uint32_t rng(){seed^=seed<<7;seed^=seed>>9;return (uint32_t)seed;}
inline int pick(int n){return int((uint64_t(rng())*n)>>32);}inline double uni(){return (rng()+.5)*0x1p-32;}
struct Edge{int g,e;};inline Edge operator+(Edge a, Edge b){return {a.g+b.g,a.e+b.e};}
inline Edge operator-(Edge a, Edge b){return {a.g-b.g,a.e-b.e};}struct Node{int l,r,o,p;vector<int> pre,suc;};
int n,m;ll B,Cbase;double invB;Node V[N];int Q; Edge E[N][N];int top[N],nt;bitset<N> anc[N],desc[N];int dl[N];
struct Plan {int a[N]={};ll c=0; int g=0,e=0;void assess(){c=Cbase;g=Q;e=0;ll o=0;for(int i=1;i<=n;++i){
int x=a[i];c+=o*V[x].p;o+=V[x].o;Edge s=E[a[i-1]][x];g+=s.g;e+=s.e;}}
double value()const{return (g==0&&n>1?-60.:log((double)max(g,1)))-c*invB-.000002*e;}} cur,best,cheap;
double bestVal=-1e60;bool feasible=false;void read(){using Input::read;n=read();ll L=read(); B=read();invB=1./B;
for(int i=1;i<=n;++i){Q+=read(1);Node& h=V[i];h.o=read();h.p=read(); Cbase+=L*h.p+read()*h.o;}
for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)E[i][j].g=read(1);
for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)E[i][j].e=read(1);m=read();
for(int i=1;i<=m;++i){int u=read(),v=read();V[u].suc.push_back(v);V[v].pre.push_back(u);}int cnt[N];
for(int i=1;i<=n;++i){V[i].l=read();V[i].r=read();if(!(cnt[i]=(int)V[i].pre.size()))top[nt++]=i;}for(int i=0;i<n;++i){
int x=top[i];V[x].l=max(V[x].l,1+(int)anc[x].count());
for(int y:V[x].suc){V[y].l=max(V[y].l,V[x].l+1);anc[y]|=anc[x];anc[y][x]=true;if(!--cnt[y])top[nt++]=y;}}
for(int i=n-1;i>=0;--i){int x=top[i];V[x].r=min(V[x].r,n-(int)desc[x].count());
for(int y:V[x].pre){V[y].r=min(V[y].r,V[x].r-1);desc[y]|=desc[x];desc[y][x]=true;}++dl[V[x].r];}}void retain(){
if(cur.c<cheap.c) cheap=cur;if(cur.c<=B){double v=cur.value();if(v>bestVal){feasible=true;best=cur;bestVal=v;}}}
namespace Density {struct Arc{int u,rev;ll flow;};struct Cut{vector<Arc> adj[N+2];int lev[N+2],pos[N+2],q[N+2];
static constexpr int S=0,T=N;void add(int x,int y,ll cap){
adj[x].push_back({y,int(adj[y].size()),cap});adj[y].push_back({x,int(adj[x].size())-1,0});}bool bfs(){
memset(lev,0,sizeof lev);lev[0]=1;q[0]=0;int h=0,t=1;while(h<t){int x=q[h++];
for(auto &a:adj[x])if(a.flow>0&&!lev[a.u])lev[a.u]=lev[x]+1,q[t++]=a.u;}return lev[T];}ll push(int x,ll cap){
if(x==T)return cap;for(int& k=pos[x];k<(int)adj[x].size();++k){Arc& a=adj[x][k];if(a.flow>0&&lev[a.u]==lev[x]+1){
ll z=push(a.u,min(cap,a.flow));if(z>0){a.flow-=z;adj[a.u][a.rev].flow+=z;return z;}}}lev[x]=0;return 0;}void run(){
while(bfs()){memset(pos,0,sizeof pos);while(push(S,1LL<<60)>0){}}}};Cut net;int mark[N],version;double pr[N];
void split(const vector<int>& s){ll O=0,P=0;++version;
for(int x:s)O+=V[x].o,P+=V[x].p,mark[x]=version,net.adj[x].clear();if(s.size()>1){
net.adj[0].clear();net.adj[N].clear();for(int x:s){ll z=V[x].p*O-V[x].o*P;
if(z>0)net.add(0,x,z);else if(z<0)net.add(x,N,-z);for(int y:V[x].pre)if(mark[y]==version)net.add(x,y,1LL<<58);}
net.run();vector<int> a,b;for(int x:s)(net.lev[x]?a:b).push_back(x);
if(!a.empty()&&!b.empty()){split(a);split(b);return;}}double f=5.*P/(O+5.*P);for(int x:s)pr[x]=f;}
void compute(){vector<int> all(n);iota(all.begin(),all.end(),1);split(all);}}bool tile(int l,int r,double end){
int k=r-l+1;if(k<2||k>20)return false;int id[N]={},pr[21]={},ok[21]={};int a[21];
for(int i=0;i<k;++i){int x=cur.a[l+i];a[i]=x;id[x]=1<<i;}for(int i=0;i<k;++i){
int x=a[i];for(int y:V[x].pre)pr[i]|=id[y];for(int j=0;j<k;++j)if(l+j>=V[x].l&&l+j<=V[x].r)ok[j]|=1<<i;}
const int L=1<<k;constexpr ll inf=1LL<<61;static ll f[1<<20];static int poff[1<<20];static unsigned char from[1<<20];
fill(f+1,f+L,inf);f[0]=0;poff[0]=0;for(int s=0;s<L-1;++s)if(f[s]!=inf){if((s&8191)==0&&cpu()>end)return false;
int v=ok[__builtin_popcount(s)]&~s;while(v){int j=__builtin_ctz(v);v&=v-1;if(pr[j]&~s)continue;
int t=s|(1<<j);Node& h=V[a[j]];ll g=f[s]+ll(poff[s])*h.p;if(g<f[t]){f[t]=g;poff[t]=poff[s]+h.o;from[t]=j;}}}
if(f[L-1]==inf)return false;int z=L-1;for(int i=r;i>=l;--i){int j=from[z];z^=1<<j;cur.a[i]=a[j];}return true;}
void tiled(double end){int rmax=0,l=1;for(int i=1;i<=n&&cpu()<end;++i){rmax=max(rmax,V[cur.a[i]].r);
if(rmax==i){tile(l,i,end);l=i+1;}}cur.assess();retain();}namespace Block {using Bits=bitset<N>;using U=uint64_t;
struct Lot{U free[8]{},live=0;int next[N],prev[N],high=0,cursor=0,rank=0;void open(){next[0]=1;for(int t=1;t<=n;++t){
next[t]=t+1;prev[t]=t-1;int q=t>>6;free[q]|=U(1)<<(t&63);live|=U(1)<<q;}prev[n+1]=n;}void put(int x){
int q=x>>6;U bits=free[q]&(~U(0)<<(x&63));if(!bits){U mask=live&(~U(0)<<(q+1));if(!mask){high=n+1;return;}
q=__builtin_ctzll(mask);bits=free[q];}int j=q*64+__builtin_ctzll(bits);free[q]^=bits&-bits;if(!free[q])live^=U(1)<<q;
high=max(high,j);if(j<=cursor){--rank;if(j==cursor)cursor=prev[j];}next[prev[j]]=next[j];prev[next[j]]=prev[j];}
int start(int d){if(d<=0)return 1;while(rank<d)++rank,cursor=next[cursor];while(rank>d)--rank,cursor=prev[cursor];
return cursor+1;}};Bits support(const int* jobs,int k){if(k<1||k>n)return {};int l=1,r=n+1-k;Bits pin,pre,post;
for(int i=0;i<k;++i){int x=jobs[i];if(pin[x]||pre[x])return {};l=max(l,V[x].l-i);r=min(r,V[x].r-i);if(l>r)return {};
pin.set(x);pre|=anc[x];post|=desc[x];}pre&=~pin;post&=~pin;if((pre&post).any())return {};int head[N]{},link[N]{};
for(int i=1;i<=n;++i)if(!pin[i]){if(pre[i])l=max(l,V[i].l+1);if(post[i])r=min(r,V[i].r-k);int d=pre[i]?1:V[i].r;
link[i]=head[d];head[d]=i;}if(l>r)return {};Lot p;p.open();int m=0,delta[N]{};for(int b=1;b<=n;++b){
for(int j=head[b];j;j=link[j]){p.put(post[j]?n+1:V[j].l);++m;}int h=b-k+1;if(!m||p.high<h)continue;
int lo=p.start(h-m),hi=min(b+1,p.high);assert(lo>=1&&lo<=hi);++delta[lo];--delta[hi+1];}Bits ans;
for(int t=1,v=0;t<=r;++t){v+=delta[t];if(!v&&t>=l)ans.set(t);}return ans;}}namespace Frame {constexpr int K=20;
using U=unsigned;int left[N],right[N],regret[N][N],order[N][K],pred[N][K],slot[N],drop[N];
ll states,arcs,cuts;int width;bool tighten(double end){for(int i=1;i<=n;++i){if(!(i&31)&&cpu()>end)return false;
auto support=Block::support(&i,1);if(support.none())return false;int a=1,b=n;while(!support[a])++a;
while(!support[b])--b;left[i]=a;right[i]=b;}fill(dl,dl+n+1,0);for(int i=1;i<=n;++i){
V[i].l=left[i];V[i].r=right[i];++dl[right[i]];}return true;}ll tab[K][2][1024];
inline ll at(int s,int c,int j){return regret[order[s][c]][order[s][j]];}bool solve(double end){width=0;
int id[N]={},base[N]={},used=0;fill(slot,slot+n+1,0);fill(drop,drop+n+1,0);for(int t=1;t<=n;++t){
for(int x=1;x<=n;++x)if(V[x].l==t){int h=__builtin_ctz(~U(used));if(h==K){width=K+1;return false;}
width=max(width,h+1);id[x]=h;used|=1<<h;for(int j=t;j<=V[x].r;++j)order[j][h]=x;drop[V[x].r]|=1<<h;}
slot[t]=used;used^=drop[t];}if(cpu()>end||!width)return false;ll lower=Cbase;for(int i=1;i<=n;++i)for(int j=1;j<i;++j){
int u=V[i].o*V[j].p,v=V[j].o*V[i].p;int best=(desc[i][j]||V[i].r<=V[j].l)?u:(desc[j][i]||V[j].r<=V[i].l)?v:min(u,v);
lower+=best;regret[i][j]=max(0,u-best);regret[j][i]=max(0,v-best);}if(lower>B)return false;
const int size=1<<width,bits=width/2,lo=1<<bits,hi=size>>bits;int frequency[K+1]={},total=0,done=0;
vector<int> key(size);for(int j=0;j<size;++j)key[j]=frequency[__builtin_popcount(j)]++;for(int t=1;t<=n;++t){
done+=__builtin_popcount(drop[t]);base[t]=total;total+=frequency[t-done];}if(cpu()>end)return false;
constexpr ll inf=1LL<<61;vector<unsigned char> history(total);
vector<ll> cost[]={vector<ll>(size,inf),vector<ll>(size,inf)};vector<int> live[2];
cost[0][0]=lower;live[0].push_back(0);for(int t=1;t<=n;++t){if(cpu()>end)return false;
int a=(t-1)&1,b=1-a;live[b].clear();ll constant[K];for(int h=0;h<width;++h)if(slot[t]>>h&1){int x=order[t][h],q=0;
for(int y:V[x].pre)if(V[y].r>=t)q|=1<<id[y];pred[t][h]=q;ll z=0;for(int j=1;j<=n;++j)if(V[j].r>=t)z+=regret[x][j];
constant[h]=z;for(int j=1;j<lo;++j)tab[h][0][j]=tab[h][0][j&(j-1)]+at(t,h,__builtin_ctz(j));
for(int j=1;j<hi;++j)tab[h][1][j]=tab[h][1][j&(j-1)]+at(t,h,bits+__builtin_ctz(j));}for(int s:live[a]){
if(!(++states&8191)&&cpu()>end)return false;ll value=cost[a][s];cost[a][s]=inf;
int choices=slot[t]&~s,must=choices&drop[t];if(must){if(must&(must-1))continue;choices=must;}while(choices){
int h=__builtin_ctz(choices);choices&=choices-1;if(pred[t][h]&~s)continue;int next=(s|(1<<h))&~drop[t];++arcs;
ll v=value+constant[h]-tab[h][0][s&(lo-1)]-tab[h][1][s>>bits];if(v>B){++cuts;continue;}if(v>=cost[b][next])continue;
if(cost[b][next]==inf)live[b].push_back(next);cost[b][next]=v;history[base[t]+key[next]]=h;}}
if(live[b].empty())return false;}Plan q=cur;int s=0;for(int i=n;i;--i){int h=history[base[i]+key[s]];
q.a[i]=order[i][h];s=(s|drop[i])^(1<<h);}q.assess();if(s||q.c!=cost[n&1][0]||q.c>B)return false;int rank[N]={};
for(int i=1;i<=n;++i){int x=q.a[i];if(!x||x>n||rank[x]||V[x].l>i||V[x].r<i)return false;
for(int y:V[x].pre)if(!rank[y])return false;rank[x]=i;}cur=q;retain();return true;}void rescue(double end){
if(!tighten(end))return;cur=cheap;tiled(end);if(!feasible)solve(end);}}double priority[N];
void construct(double noise,bool iso=false){int cnt[N],rem[N]={};double pri[N];ll O[N],P[N];for(int i=n-1;i>=0;--i){
int x=top[i];O[x]=V[x].o;P[x]=V[x].p;cnt[x]=V[x].pre.size();auto& s=V[x].suc;
if(s.size()>1)sort(s.begin(),s.end(),[&](int i,int j){return O[i]*P[j]<O[j]*P[i];});
for(int y:s)if(V[y].pre.size()==1&&O[x]*P[y]>O[y]*P[x]){O[x]+=O[y];P[x]+=P[y];}
priority[x]=pri[x]=5.*P[x]/(O[x]+5.*P[x])+noise*(uni()-.5);if(iso)pri[x]=Density::pr[x]+noise*(uni()-.5);rem[x]=dl[x];}
for(int t=1;t<=n;++t){int limit=t,q=0;while(limit<n&&(q+=rem[limit])<limit-t+1)++limit;double key=-1.e80;int x=0;
for(int j=1;j<=n;++j)if(!cnt[j]&&V[j].l<=t&&V[j].r<=limit&&pri[j]>key){x=j;key=pri[j];}
assert(x);cur.a[t]=x;cnt[x]=-1;--rem[V[x].r];for(int y:V[x].suc)--cnt[y];}cur.assess(); retain();}
int ix[N],po[N],pp[N],leftEnd[N],rightEnd[N];int sl[N],sr[N];Edge lost[N];int tmp[N];inline int le(int x){
int v=leftEnd[x];if(v)return v;v=V[x].l;for(int y:V[x].pre)v=max(v,ix[y]+1);return leftEnd[x]=v;}inline int ri(int x){
int v=rightEnd[x];if(v)return v;v=V[x].r;for(int y:V[x].suc)v=min(v,ix[y]-1);return rightEnd[x]=v;}
inline void rebuild(int l,int r,bool reset=false){int* a=cur.a;for(int i=l;i<=r;++i){
int x=a[i];Node& h=V[x];ix[x]=i;po[i]=po[i-1]+h.o;pp[i]=pp[i-1]+h.p;sl[i]=i-h.l;sr[i]=h.r-i;lost[i-1]=E[a[i-1]][x];
if(!reset){for(int u:h.pre)rightEnd[u]=0;for(int u:h.suc)leftEnd[u]=0;}}lost[r]=E[a[r]][a[r+1]];}void reset(){
memset(leftEnd,0,sizeof leftEnd);memset(rightEnd,0,sizeof rightEnd);rebuild(1,n,true);}
inline bool shift(int b,int c,int d){if(!d)return true;int* z=d>0?sr:sl;int h=abs(d);
for(int j=b+1;j<=c;++j)if(z[j]<h)return false;return true;}inline bool fwd(int a,int b,int d){
if(b==a+1)return ri(cur.a[b])>=d;for(int i=b;i>a;--i){if(sr[i]<d-b)return false;
for(int j:V[cur.a[i]].suc)if(ix[j]>b&&ix[j]<=d)return false;}return true;}inline bool rev(int a,int c,int d){
if(c+1==d)return le(cur.a[d])<=a+1;for(int i=c+1;i<=d;++i){if(sl[i]<c-a)return false;
for(int j:V[cur.a[i]].pre)if(ix[j]>a&&ix[j]<=c)return false;}return true;}struct Move {int a,b,c,d;ll dc;Edge dx;
inline bool ok() const {if(b==c){if(b-a<=d-c)return fwd(a,b,d)&&shift(c,d,a-b);return rev(a,c,d)&&shift(a,b,d-c);}
return fwd(a,b,d)&&rev(a,c,d)&&shift(b,c,d-c-(b-a));}inline void eval(){int* p=cur.a;if(b==c){
dx=E[p[a]][p[b+1]]+E[p[b]][p[d+1]]+E[p[d]][p[a+1]]-lost[a]-lost[b]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);}else{
dx=E[p[a]][p[c+1]]+E[p[d]][p[b+1]]+E[p[c]][p[a+1]]+E[p[b]][p[d+1]]-lost[a]-lost[b]-lost[c]-lost[d];
dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b])
+ll(po[d]-po[c])*(pp[c]-pp[b])-ll(po[c]-po[b])*(pp[d]-pp[c]);}}inline void apply(){int* p=cur.a;int x=b-a,y=c-b,z=d-c;
if(!y){if(x<=z){memcpy(tmp,p+a+1,x*4);memmove(p+a+1,p+b+1,z*4);memcpy(p+a+z+1,tmp,x*4);}
else{memcpy(tmp,p+b+1,z*4);memmove(p+a+z+1,p+a+1,x*4);memcpy(p+a+1,tmp,z*4);}}else if(x==z){
for(int i=1;i<=x;++i)swap(p[a+i],p[c+i]);}else{
memcpy(tmp,p+a+1,x*4);memcpy(tmp+x,p+c+1,z*4);memmove(p+a+z+1,p+b+1,y*4);
memcpy(p+a+1,tmp+x,z*4);memcpy(p+c+z-x+1,tmp,x*4);}cur.g+=dx.g;cur.e+=dx.e;cur.c+=dc;if(y&&x==z){
int u=po[b],v=pp[b];rebuild(a+1,b);u=po[b]-u;v=pp[b]-v;for(int k=b+1;k<=c;++k){po[k]+=u;pp[k]+=v;}rebuild(c+1,d);
}else rebuild(a+1,d);}};double edgeScale=1;int topK[N],nbr[N][N];void lists(double price){double s=0,s2=0;int count=0;
for(int i=1;i<=n;++i){auto h=[&](int j){return E[i][j].g-price*.000002*E[i][j].e;};int t=0;
for(int j=1;j<=n;++j)if(i!=j&&!anc[i][j]&&V[i].l+1<=V[j].r&&V[j].l<=V[i].r+1){
if(desc[i][j]&&(desc[i]&anc[j]).any()) continue;nbr[i][t++]=j; s+=h(j); s2+=h(j)*h(j);++count;}
sort(nbr[i],nbr[i]+t,[&](int x,int y){return h(x)>h(y);});topK[i]=t;}
if(count)edgeScale=max(50.,sqrt(max(0.,s2/count-(s/count)*(s/count))));}inline int drawSpan(int h){int t=rng()&7;
if(t<2)return h;if(t<5)return min(h,12);if(t==5)return min(h,4);return 1+pick(h);}
inline int length(){return 1+__builtin_ctz((rng()&0x3fff)|0x4000);}inline bool suggest(Move& u,int kind){
int i=1+pick(n),x=cur.a[i];if(kind<4){bool dir=rng()&1;int h=dir?ri(x)-i:i-le(x);if(h<1)return false;
int j=1+pick(drawSpan(h));if(dir){u.a=i-1;u.b=u.c=i;u.d=i+j;}else{u.a=i-j-1;u.b=u.c=i-1;u.d=i;}if(kind>=2&&j>1){
if(dir)u.c=u.d-1;else u.b=u.a+1;}}else if(kind<8){if(i==n)return false;int j=i+1+pick(drawSpan(n-i));u.a=i-1;u.d=j;
if(kind<6){if(rng()&1)u.c=u.b=min(i+length()-1,j-1);else u.b=u.c=max(i,j-length());}else{
int l=length(),r=(rng()&1)?l:length();if(l+r>j-i+1)return false;u.b=u.a+l;u.c=u.d-r;}}else{
int k=topK[x];if(!k)return false;int v=nbr[x][pick(min(k,8+pick(48)))];int j=ix[v];if(i+1==j)return false;
int t=length();if(i+1<j){if(rng()&1){u.a=i;u.b=u.c=j-1;u.d=min(n,j+t-1);}else{u.a=max(0,i-t);u.b=u.c=i;u.d=j-1;}}else{
u.a=j-1;u.d=i;u.b=u.c=(rng()&1)?min(i-1,j+t-1):max(j,i-t);}}return true;}ll tries=0,legal=0,applied=0;
double logt[65536];void anneal(double start,double stop,bool cost){if(!(stop>start))return;
double initial=cost?2.5e8:edgeScale*.65;double terminal=cost?4e4:edgeScale*.038;for(int batch=0;;++batch){
double f=(cpu()-start)/(stop-start);if(!(f<1.))break;double T=initial*pow(terminal/initial,f);for(int k=0;k<4096;++k){
Move v;++tries;if(!suggest(v,pick(cost?8:12))||!v.ok())continue;++legal;v.eval();if(!cost&&cur.c+v.dc>B)continue;
double diff=cost?-double(v.dc):v.dx.g-max(cur.g,1000)*(.000002*v.dx.e+v.dc*invB);
if(diff<0&&diff<T*logt[rng()&65535])continue;v.apply();++applied;retain();if(cost&&feasible)return;}}}
alignas(64) int W[N][N],oldW[N];double price;namespace Mast {int lo[N],hi[N],k0[N],delta[N][N];ll y0[N][N];void load(){
for(int x=1;x<=n;x++){int a=0,b=0;ll z=0;for(int i=1;i<=n;i++)if(i!=x){int c=V[i].o*V[x].p,d=V[x].o*V[i].p;
if(anc[x][i]||V[i].r<=V[x].l){++a;}else if(!desc[x][i]&&V[x].r>V[i].l){delta[x][b++]=c-d;z+=max(0,d-c);}}
k0[x]=a;lo[x]=max(a,V[x].l-1);hi[x]=min(a+b,V[x].r-1);sort(delta[x],delta[x]+b);y0[x][a]=z;
for(int t=0;t<b;t++)y0[x][a+t+1]=y0[x][a+t]+delta[x][t];}}ll cone(int x,int y){
int a=max(lo[x],lo[y]-1),b=min(hi[x],hi[y]-1);if(a>b)return 1LL<<55;while(a<b){int t=(a+b)/2;
if(delta[x][t-k0[x]]+delta[y][t+1-k0[y]]<0)a=t+1;else b=t;}
int d=desc[x][y]||V[x].r<=V[y].l?0:max(0,V[x].o*V[y].p-V[y].o*V[x].p);return max<ll>(d,y0[x][a]+y0[y][a+1]-d);}}
int wk[N][N];void initW(){price=max(cur.g,1);int u[N]={},v[N]={};static bool good[N][N];
for(int x=1;x<=n;++x)for(int t=0;t<topK[x];++t)good[x][nbr[x][t]]=true;
for(int x=0;x<=n;++x)for(int y=0;y<=n;++y)W[x][y]=E[x][y].g-lround(.000002*price*E[x][y].e);Mast::load();
for(int x=1;x<=n;x++)for(int j=0;j<topK[x];j++){int y=nbr[x][j];
wk[x][y]=lround(min(edgeScale*.47,Mast::cone(x,y)*(price*invB*.22)));W[x][y]-=wk[x][y];}for(int it=0;it<3;++it){
for(int x=1;x<=n;++x){int a[N],t=0;for(int y=1;y<=n;++y)if(good[x][y])a[t++]=W[x][y]-v[y];
if(t){int h=min(3,(t-1)/5);nth_element(a,a+h,a+t,greater<int>());u[x]=a[h];}}for(int y=1;y<=n;++y){int a[N],t=0;
for(int x=1;x<=n;++x)if(good[x][y])a[t++]=W[x][y]-u[x];
if(t){int h=min(3,(t-1)/5);nth_element(a,a+h,a+t,greater<int>());v[y]=a[h];}}}u[0]=-accumulate(v+1,v+n+1,0)/n;
v[0]=-accumulate(u+1,u+n+1,0)/n;for(int x=0;x<=n;++x)for(int y=0;y<=n;++y)W[x][y]-=u[x]+v[y]-wk[x][y];}
alignas(64) float noise[8192];inline double jitter(){uint32_t u=rng(),j=u&4095;if(j==4095)j=4096+((u>>12)&4095);
return noise[j];}long long chains,steps,imps,scanned;int spanCap[11][N],maxspan=760,swapprob=97,full=1;
#define Ck(a) oldW[p[a]]
void initSpan(){for(int h=0;h<=10;++h)for(int x=1;x<=n;++x) spanCap[h][x]=h==10?n:min(n,2+int(maxspan*(.22+h*.17)/x));}
int arcMode=1,arcGate=645,arcHistory=0,arcExact=5;double arcMin=.16,arcMax=.395;ll arcCalls=0,arcPairs=0,arcWould=0;
struct Arm {int floor[N],next[N],mid[N],ok[N];} armF,armR;namespace Pend {int mode=7,span=99,capacity=3;
double weight=.85,minimum=.10,margin=0.,ceiling=.95;ll enqueued,promoted,held,cut,records;struct Hold{
int count=0,x[3],y[3];int pos(int j=0)const{return j>=count?-1:ix[x[j]];}
int debt(int j=0)const{return j>=count?0:max(0,-W[x[j]][y[j]]);}double rebate()const{
auto v=[&](int i){return clamp(debt(i)-minimum*edgeScale,0.,ceiling*edgeScale);};return weight*v(0);}
bool apply(const Move& q,int& p){int* a=cur.a;int r[7],m=0,prev=-1;auto key=[&](int j){return oldW[a[j]];};
for(int i=0;i<count;++i){int z=ix[x[i]];if(a[z+1]==y[i]){++held;r[m++]=z;if(prev<0)prev=z;}else ++cut;}
bool changed=prev>=0&&key(prev)+margin*edgeScale<min(0,key(p));if(changed){++promoted;p=prev;}
r[m++]=q.a;r[m++]=q.d;r[m++]=q.a+q.d-q.b;if(q.b!=q.c)r[m++]=q.a+q.d-q.c;count=0;for(int i=0;i<m;++i){
int z=r[i],v=key(z);if(z==p||v>= -minimum*edgeScale)continue;int j=count;if(j==capacity&&oldW[x[j-1]]<=v)continue;
if(j==capacity)--j;else ++count;while(j&&oldW[x[j-1]]>v){x[j]=x[j-1];y[j]=y[j-1];--j;}x[j]=a[z];y[j]=a[z+1];++enqueued;
}return changed;}};}namespace Ledger {constexpr int S=1<<23;int now,quota[2]={51,51},balance[2];
double toll[2]={.30,.08};inline int code(int x){return (S/2-x)>>23;}inline int age(int i){return i!=now;}
inline int lift(int& a,int& b,int& c,int& d,int m){int r=code(m),slot=age(r);if(!balance[slot])return -1;
if(m==a)a+=r*S;else if(m==b)b+=r*S;else if(m==c)c+=r*S;else d+=r*S;return slot;}struct Entry{int *where,before;};
struct Book{Entry a[512];int used=0;void mark(int& x,int d){a[used++]={&x,x};x+=d;}void undo(int b=0){
while(used>b){auto [p,v]=a[--used];*p=v;}}void post(int& x){if(x< -S/2){int r=code(x),k=age(r);
mark(x,r*S);mark(balance[k],-1);}}};}struct Repair {int f[3],g[3],owed;double extra=0.,discount=0.,low,cap;bool active;
void prepare(const Pend::Hold& wait,bool two,int k=0){
owed=wait.count;for(int i=0;i<3;++i){f[i]=wait.pos(i);g[i]=min(250000,wait.debt(i));}
active=(Pend::mode&2)&&(Pend::span<0?owed||k<-1-Pend::span:k<Pend::span);discount=two?Pend::weight:0.;
low=Pend::minimum*edgeScale;cap=Pend::ceiling*edgeScale;
extra=beta*max(g[0]+discount*clamp(g[1]-low,0.,cap),discount*cap)+.01;}
inline double add(int a,int b,int c,int d,int x,int y,int z,int t=0){int prev[2]={},s=0;for(int i=0;i<owed&&s<2;++i){
int h=f[i];if(h!=a&&h!=b&&h!=c&&h!=d)prev[s++]=g[i];}int j=min(x,y),k=min(z,t),l=max(j,k),m=min(max(x,y),max(z,t));
int one=clamp(-min(j,k),0,250000),two=clamp(-min(l,m),0,250000);int p=max({two,min(prev[0],one),prev[1]});
return beta*(max(0,prev[0]-one)+discount*clamp(p-low,0.,cap));}int pivot; double beta,temp,coeff;
double highest,second;Move move,backup;int next,alternate;inline void offer(double h,int a,int b,int c,int d,int nx){
if(h>highest){second=highest;backup=move;alternate=next;highest=h;move.a=a;move.b=b;move.c=c;move.d=d;next=nx;}else{
second=h;backup.a=a;backup.b=b;backup.c=c;backup.d=d;alternate=nx;}}
template<bool reverse>inline void tryIt(int a,int b,int d){++scanned;int* p=cur.a;
int x=W[p[a]][p[b+1]], y=W[p[b]][p[d+1]], z=W[p[d]][p[a+1]];int weak=min(x,min(y,z)),paid=-1;if(weak< -Ledger::S/2){
int zero=0;paid=Ledger::lift(x,y,z,zero,weak);weak=min(x,min(y,z));if(paid<0||weak< -Ledger::S/2)return;}
ll dc=ll(po[d]-po[b])*(pp[b]-pp[a])-ll(po[b]-po[a])*(pp[d]-pp[b]);if(cur.c+dc>B)return;
double h=x+y+z-Ck(a)-Ck(b)-Ck(d)-beta*max(-250000,min(0,weak))-coeff*dc+temp*jitter();
if(paid>=0)h-=Ledger::toll[paid]*edgeScale;if(active&&h>second-extra)h+=add(a,b,b,d,x,y,z);
if(h>second)offer(h,a,b,b,d,weak==x?a:weak==y?d:a+d-b);}template<bool reverse>inline void doSwap(int i,int j){
++scanned;int* p=cur.a;int x=W[p[i-1]][p[j]],y=W[p[j]][p[i+1]];int z=W[p[j-1]][p[i]],t=W[p[i]][p[j+1]];
int weak=min(min(x,y),min(z,t)),paid=-1;if(weak< -Ledger::S/2){paid=Ledger::lift(x,y,z,t,weak);
weak=min(min(x,y),min(z,t));if(paid<0||weak< -Ledger::S/2)return;}
ll dc=ll(po[j]-po[i])*(pp[i]-pp[i-1])-ll(po[i]-po[i-1])*(pp[j]-pp[i])
+ll(po[j]-po[j-1])*(pp[j-1]-pp[i])-ll(po[j-1]-po[i])*(pp[j]-pp[j-1]);if(cur.c+dc>B)return;
double h=x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-beta*max(-250000,min(0,weak))-coeff*dc+temp*jitter();
if(paid>=0)h-=Ledger::toll[paid]*edgeScale;if(active&&h>second-extra)h+=add(i-1,i,j-1,j,x,y,z,t);
if(h>second)offer(h,i-1,i,j-1,j,weak==x?i-1:weak==y?i:weak==z?j-1:j);}
template<int side>inline int flank(Arm& f,const int *limit,int tau){
const int x=side>0?pivot:n-pivot,last=n-x;int *p=cur.a;int room[N],block[N],stack[N],in[N];int troom=n,flat=n,mid=n;
for(int t=1;t<=last;++t){int i=x+t,j=side>0?i:n+1-i;int a=side>0?i:n-i,b=pivot;
int tail=side>0?W[p[b]][p[a+1]]:W[p[a]][p[b+1]];int head=side>0?W[p[a]][p[b+1]]:W[p[b]][p[a+1]];
f.ok[t]=tail-(oldW[p[a]]/2)>=tau;in[t]=head-(oldW[p[a]]/2)>=tau;int left=side>0?sl[j]:sr[j],right=side>0?sr[j]:sl[j];
room[t]=troom=min(troom,right);f.floor[t]=flat=min(flat,left);int z=left;for(int y:(side>0?V[p[j]].pre:V[p[j]].suc)){
int s=(side>0?ix[y]:n+1-ix[y])-x;if(s>0)z=min(z,s-1);else if(side<0)mid=min(mid,-s);}block[t]=z;
if(side<0)f.mid[t]=min(mid,flat);}int top=0,take=last+1,next=last+1,count=0;int follow[N];for(int t=last;t>=1;--t){
f.next[t]=next;if(f.ok[t])next=t;follow[t]=take;if(in[t])take=t;}f.next[0]=next;for(int t=last-1;t>=1;--t){
if(block[t+1]<t)stack[top++]=t+1;while(top&&block[stack[top-1]]>=t)--top;
int end=min(t+min(room[t],limit[t]),top?stack[top-1]-1:last);count+=end-t;if(f.ok[t]){
if(side>0)for(int u=t+1;u<=end;++u)tryIt<false>(pivot,pivot+t,pivot+u);
else for(int u=t+1;u<=end;++u)tryIt<true>(pivot-u,pivot-t,pivot);}else{
if(side>0)for(int u=follow[t];u<=end;u=follow[u])tryIt<false>(pivot,pivot+t,pivot+u);
else for(int u=follow[t];u<=end;u=follow[u])tryIt<true>(pivot-u,pivot-t,pivot);}}return count;}
inline void filtered(const int* limit){int tau=int(-edgeScale*(arcMin+uni()*(arcMax-arcMin)));
++arcCalls;ll before=scanned;int count=flank<1>(armF,limit,tau); count+=flank<-1>(armR,limit,tau);int cap=n-pivot;
for(int t=1;t<=pivot;++t){cap=min(cap,armR.mid[t]);while(cap&&armF.floor[cap]<t)--cap;if(!cap)break;
int end=min(limit[t],cap);count+=end;if(armR.ok[t]){for(int u=1;u<=end;++u)tryIt<false>(pivot-t,pivot,pivot+u);}
else for(int u=armF.next[0];u<=end;u=armF.next[u])tryIt<false>(pivot-t,pivot,pivot+u);}
arcHistory=(arcHistory*15+count)/16;arcPairs+=scanned-before;arcWould+=count;}void scan(){second=highest=-1e100;
const int* limit=spanCap[pick(1000)<full?10:pick(10)];const int x=pivot;int* p=cur.a;if(pick(100)<swapprob){
for(int i=max(1,x);i<=min(x+1,n);++i){int l=le(p[i]),r=ri(p[i]);for(int j=l;j<=r;++j){
if(j<i-1){if(ri(p[j])<i)continue;doSwap<true>(j,i);}if(j>i+1){if(le(p[j])>i)continue;doSwap<false>(i,j);}}}}
if(arcMode==2||(arcMode&&arcHistory>=arcGate&&pick(100)>=arcExact)){filtered(limit);return;}ll from=scanned;int cap=n;
for(int b=x+1;b<n;++b){cap=min(cap,sr[b]);if(!cap)break;int end=min(b+min(cap,limit[b-x]),n);
if(le(p[b+1])>x+1)continue;tryIt<false>(x,b,b+1);for(int d=b+2;d<=end;++d){if(sl[d]<b-x)break;bool bad=false;
for(int j:V[p[d]].pre)if(ix[j]>x&&ix[j]<=b){bad=true;break;}if(bad)break;tryIt<false>(x,b,d);}}cap=n;
for(int b=x-1;b>0;--b){cap=min(cap,sl[b+1]);if(!cap)break;int beg=max(b-min(cap,limit[x-b]),0);if(ri(p[b])<x)continue;
tryIt<true>(b-1,b,x);for(int a=b-2;a>=beg;--a){if(sr[a+1]<x-b)break;bool bad=false;
for(int j:V[p[a+1]].suc)if(ix[j]>b&&ix[j]<=x){bad=true;break;}if(bad)break;tryIt<true>(a,b,x);}}cap=n;
for(int a=x-1;a>=0;--a){cap=min(cap,sr[a+1]);for(int j:V[p[a+1]].suc)if(ix[j]>x)cap=min(cap,ix[j]-x-1);if(!cap)break;
int end=min(n,x+min(cap,limit[x-a]));for(int d=x+1;d<=end;++d){if(sl[d]<x-a)break;tryIt<false>(a,x,d);}}
arcHistory=(15*arcHistory+int(scanned-from))/16;}};int widthChord=36,probChord=9,topChord=6;
ll chordWins=0,chordReps=0,chordPairs=0;int rescueMode=3,rescueProb=100;ll ropen,rhits,rpairs,rok;
template<int D>bool cross(Repair& f,const Move* rescue=nullptr){const int x=D>0?f.pivot:n-f.pivot;int *p=cur.a;
auto slot=[](int i){return D>0?i:n+1-i;};auto node=[&](int i){return p[slot(i)];};
auto price=[&](int i,int j){return D>0?W[p[i]][p[j+1]]:W[p[n-j]][p[n-i+1]];};
auto rm=[](int i){return D>0?sr[i]:sl[n+1-i];};auto lm=[](int i){return D>0?sl[i]:sr[n+1-i];};
struct Chord {int a,c,v,w;double key;};Chord list[10];int count=0;auto top=[&](int a,int c){if(!rm(a+1))return;
if(D>0?le(p[c+1])>a+1:ri(p[n-c])<n-a)return;int v=price(a,c),w=price(c,a);if(rescue){int weak=min(v,w);
if(weak>= -Ledger::S/2||Ledger::code(weak)!=Ledger::now||!Ledger::balance[0])return;
weak==v?v+=Ledger::now*Ledger::S:w+=Ledger::now*Ledger::S;if(min(v,w)< -Ledger::S/2)return;
list[count++]={a,c,v,w,0.};return;}if(min(v,w)< -Ledger::S/2)return;
double key=v+w-price(a,a)-price(c,c)-f.beta*min(0,min(v,w))*.83+f.temp*jitter();
if(count==topChord&&key<=list[count-1].key)return;int idx=count<topChord?count++:count-1;
while(idx&&list[idx-1].key<key){list[idx]=list[idx-1];--idx;}list[idx]={a,c,v,w,key};};if(rescue){++ropen;
int h[]={rescue->a,rescue->a+rescue->d-rescue->b,rescue->d};for(int j=0;j<3;++j)for(int k=j+1;k<3;++k){
int a=D>0?h[j]:n-h[k],c=D>0?h[k]:n-h[j];if((rescueMode==3||x==a||x==c)&&c>=a+2&&c<n)top(a,c);}}else if(x<n){
for(int c=x+2;c<n;++c)top(x,c);for(int a=0;a<x-1;++a)top(a,x);}int ml[N],mr[N];bool won=false;for(int u=0;u<count;++u){
++chordReps;auto [a,c,v,w,ignore]=list[u];int len=c-a,umax=a,hi=c;for(int d=c+1;d<=min(n,c+widthChord);++d){
if(lm(d)<len)break;bool bad=false;if(d>c+1)for(int y:(D>0?V[node(d)].pre:V[node(d)].suc)){
int t=slot(ix[y]);if(t>a&&t<=c){bad=true;break;}}if(bad)break;hi=d;}if(hi==c)continue;ml[c]=mr[c]=n;
for(int i=c-1;i>a;--i){ml[i]=min(ml[i+1],lm(i+1));mr[i]=min(mr[i+1],rm(i+1));}int lim=n;
int ox=D>0?po[c]-po[a]:po[n-a]-po[n-c];int px=D>0?pp[c]-pp[a]:pp[n-a]-pp[n-c];
for(int b=a+1;b<=min(c-1,a+widthChord);++b){lim=min(lim,rm(b));if(!lim)break;
for(int y:(D>0?V[node(b)].suc:V[node(b)].pre)){int t=slot(ix[y]);if(t<=c)umax=max(umax,t);}if(umax>b)continue;
int end=min({hi,b+lim,b+len+mr[b]});for(int d=max(c+1,b+len-ml[b]);d<=end;++d){if(b==a+1&&d==c+1)continue;
++chordPairs;rpairs+=rescue!=nullptr;int oy=D>0?po[d]-po[b]:po[n-b]-po[n-d];int py=D>0?pp[d]-pp[b]:pp[n-b]-pp[n-d];
ll dc=D*(ll(px)*oy-ll(ox)*py);if(cur.c+dc>B)continue;int m=price(b,d),t=price(d,b);
int weak=min(min(v,w),min(m,t));if(weak< -Ledger::S/2)continue;
double z=v+w+m+t-price(a,a)-price(b,b)-price(c,c)-price(d,d)-f.coeff*dc-f.beta*max(-250000,min(weak,0))+f.temp*jitter();
if(rescue){++rok;z-=Ledger::toll[0]*edgeScale;}
if(f.active&&z>f.highest-f.extra)z+=D>0?f.add(a,b,c,d,v,w,m,t):f.add(n-d,n-c,n-b,n-a,v,w,m,t);if(z>f.highest){
f.backup=f.move;f.alternate=f.next;f.second=f.highest;f.highest=z;won=true;
if(D>0){f.move.a=a;f.move.b=b;f.move.c=c;f.move.d=d;}else{f.move.a=n-d;f.move.b=n-c;f.move.c=n-b;f.move.d=n-a;}
int where=weak==v?a:weak==w?a+d-b:weak==m?d:a+d-c;f.next=D>0?where:n-where;}}}}if(rescue&&won)++rhits;return won;}
namespace Learn {double out[N],in[N],err=0;ll samples=0,refreshed=0;struct Note{int x,y,w;double value;};
Note notes[128];int count=0,every=2100,last=0;int prior[N][N],blend=1;double rho=.039,seen=.1,debt=.25,ridge=.03;
void init(){for(int i=0;i<=n;++i)memcpy(prior[i],W[i],sizeof W[i]);}void sample(int k,double value){
int x=cur.a[k],y=cur.a[k+1];notes[count++]={x,y,prior[x][y],value};}void finish(bool truncated){
double future=notes[count-1].value;for(int i=count-1;i>=0;--i){auto [x,y,w,value]=notes[i];if(i+1<count||!truncated){
double gap=(future-value)*price;double estimate=(-w+out[x]+in[y]);if(estimate>seen*edgeScale){
double e=clamp(gap-estimate,-edgeScale,edgeScale);++samples;err+=abs(e);
out[x]=clamp((1.-rho*ridge)*out[x]+rho*e,-debt*edgeScale,debt*edgeScale);
in[y]=clamp((1.-rho*ridge)*in[y]+rho*e,-debt*edgeScale,debt*edgeScale);}}future=max(future,value);}count=0;}
void sync(){if(steps-last<every)return;++refreshed;last=steps;
int x[N],y[N];for(int i=0;i<=n;++i)x[i]=int(out[i]),y[i]=int(in[i]);
for(int i=0;i<=n;++i)for(int j=0;j<=n;++j)W[i][j]=prior[i][j]-x[i]-y[j];
int* p=cur.a;for(int i=0;i<=n;++i)oldW[p[i]]=W[p[i]][p[i+1]];}}namespace Flux {
constexpr int CAP=4096,ITEM=CAP*4,HASH=8192;using U=uint64_t;struct Mask{U a[8]{};
void set(int i){a[i>>6]|=U(1)<<(i&63);}void del(int i){a[i>>6]&=~(U(1)<<(i&63));}
bool has(int i)const{return (a[i>>6]>>(i&63))&1;}bool intersects(const Mask& b)const{
U v=0;for(int j=0;j<8;++j)v|=a[j]&b.a[j];return v!=0;}};struct Group{Mask rest,ready;U pre[16],hash;int d,head,alt;
bool anchor;};struct Label{ll dc;double val;float rank;int prev,group,k,next;};Group GA[CAP],GB[CAP];
Label pool[ITEM],live[CAP];int links[N][CAP],slot[HASH],items,groups;Mask need[N],release[N],due[N],cand[N];
int succ[N][N],cnt[N];U token[N],op[N],table[64][256];
double w[N][N],arc[N],mean,coef,gate=-1.25,impair=-.22,gamma=-.11,quad=-.016;bool rev;
int rounds=7,sequence=0;double mobility=0,freedom=89;double used=0.,late=.862;
int beam=640,radius=120,limit=12,preserve=1;inline int rk(int x){return rev&&x?n+1-x:x;}
ll trials=0,joined=0,scans=0,survive=0,completed=0,wins=0;double tangent,gain;Plan parent;
int atB[N],rankB[N],preB[N],sucB[N];bool weighted=false;double share=.285,shift=0.,bval[N];void alternate(){shift=0.;
for(int t=1;t<=n;++t){int x=parent.a[rk(t)],k=rk(ix[x]);atB[t]=k;rankB[k]=t;preB[k]=atB[t-1];sucB[atB[t-1]]=k;}
sucB[atB[n]]=0;for(int i=0;i<=n;++i){double v=max(mean,w[i][sucB[i]]);bval[i]=v;shift+=share*(v-arc[i]);}}
inline double credit(int k,const Mask& r){int x=sucB[k];double a=k==n||r.has(k+1)?arc[k]:mean;
double b=!x||r.has(x)?bval[k]:mean;return a+share*(b-a);}inline int diffB(const Group& z,int t,int k){
return z.alt+z.rest.has(atB[t])-(rankB[k]<=t);}void prepare(){int* p=cur.a;
Group& root=GA[0];root={};root.anchor=true;root.head=0;live[0]={0,0.,0.f,0,0,0,-1};groups=1;
double q=.000002*max(cur.g,1);coef=max(cur.g,1)*invB;mean=0.;U x=1399123439;for(int i=0;i<=n;++i){
release[i]={};due[i]={};need[i]={};cand[i]={};cnt[i]=0;int u=p[rk(i)];
op[i]=rev?(U(V[u].o)<<32)+V[u].p:(U(V[u].p)<<32)+V[u].o;x^=x<<13;x^=x>>7;x^=x<<17;token[i]=x;for(int j=0;j<=n;++j){
int v=p[rk(j)];int r=rev?E[v][u].e:E[u][v].e;w[i][j]=(rev?W[v][u]:W[u][v])+lround(.000002*price*r)-q*r;
if(w[i][j]>=edgeScale*gate||j==i+1)cand[i].set(j);}arc[i]=w[i][i==n?0:i+1];mean+=arc[i];}
mean=mean/(n+1)+impair*edgeScale;alternate();for(int i=1;i<=n;++i){int u=p[rk(i)];const Node& h=V[u];
due[rev?n+1-h.l:h.r].set(i);release[max(rev?n+1-h.r:h.l,i-radius)].set(i);const auto& pred=rev?h.suc:h.pre;
if(pred.empty())root.ready.set(i);for(int v:pred){
int j=rk(ix[v]);if(!need[i].has(j)){need[i].set(j);succ[j][cnt[j]++]=i;}}root.rest.set(i);root.hash^=token[i];}
live[0].val=shift-credit(0,root.rest);for(int t=2;t<=n;++t)for(int q=0;q<8;++q)release[t].a[q]|=release[t-1].a[q];
U total=0;for(int j=1;j<=n;++j){if(!(j&31))root.pre[j/32]=total;total+=op[j];}
for(int j=0;j<=n/8;++j)for(int k=1;k<256;++k){int i=j*8+__builtin_ctz(k);table[j][k]=table[j][k&(k-1)]+(i<=n?op[i]:0);}
}inline U before(const Group& g,int k){int i=k>>5,b=i*4;unsigned r=unsigned(g.rest.a[k>>6]>>(i%2*32))&((1u<<(k&31))-1);
return g.pre[i]+table[b][r&255]+table[b+1][(r>>8)&255]+table[b+2][(r>>16)&255]+table[b+3][r>>24];}namespace Fare {
double share=.41,cap=1.25;float future[N][N];void init(){for(int i=1;i<=n;++i){
int x=cur.a[rk(i)],r=rev?n+1-V[x].l:V[x].r;ll best=0;for(int t=n;t>=i;--t){if(t<r&&!need[t+1].has(i)){
best+=ll(int(op[i]))*int(op[t+1]>>32)-ll(int(op[i]>>32))*int(op[t+1]);best=max(best,0LL);}else best=0;
future[t][i]=float(share*min(cap*edgeScale,coef*best));}}}inline double subtotal(const Group& g,int t,int first){
if(first>t)return 0.;double q=0.;for(int i=first>>6;i<=(t>>6);++i){
U bits=g.rest.a[i];if(i==t>>6)bits&=~U(0)>>(63-(t&63));
while(bits){q+=future[t][64*i+__builtin_ctzll(bits)];bits&=bits-1;}}return q;}}inline float trim(){
if(items<=beam)return -1e30f;
nth_element(pool,pool+beam,pool+items,[](const Label& a,const Label& b){return a.rank>b.rank;});items=beam;
return pool[beam].rank;}bool optimize(double end){double old=bestVal;prepare();Fare::init();Group* active=GA,*next=GB;
for(int t=1;t<=n;++t){if(cpu()>=end)return false;items=0;float worst=-1e30f;for(int g=0;g<groups;++g){
if(!(g&255)&&cpu()>=end)return false;Group& z=active[g];++scans;int f=0,mandatory=0;for(int i=0;i<8;++i){
U bits=z.rest.a[i];if(!f&&bits)f=i*64+__builtin_ctzll(bits);U d=bits&due[t].a[i];if(d){
if(mandatory||(d&(d-1))){mandatory=-1;break;}mandatory=i*64+__builtin_ctzll(d);}}if(mandatory<0)continue;
if(t-f>radius){if(mandatory&&mandatory!=f)continue;mandatory=f;}double fare=Fare::subtotal(z,t,f);
int d=z.d+z.rest.has(t);auto add=[&](int k){++trials;int nd=d-(k<=t),bd=diffB(z,t,k);if(min(nd,bd)>limit)return;
U a=before(z,k);ll diff=ll(int(op[k]))*int(a>>32)-ll(int(a))*int(op[k]>>32);double val=-1e100;int sel=-1;
for(int h=z.head;h>=0;h=live[h].next){++joined;double r=live[h].val+w[live[h].k][k];if(r>val)val=r,sel=h;}
val-=coef*diff;if(z.rest.has(k-1))val+=(1.-share)*(mean-arc[k-1]);
int b=preB[k];if(z.rest.has(b))val+=share*(mean-bval[b]);if(t==n)val+=w[k][0]-credit(k,z.rest);
double env=weighted?nd+share*(bd-nd):double(min(nd,bd));
float priority=val+fare-(k<=t?Fare::future[t][k]:0.f)+edgeScale*env*(gamma+quad*env);
if(preserve&&((k==t&&z.anchor)||(k==atB[t]&&!z.alt)))priority=1e30f;if(priority<worst)return;
pool[items++]={live[sel].dc+diff,val,priority,sel,g,k,nd};if(items==ITEM)worst=trim();};if(mandatory){
if(z.ready.has(mandatory)&&release[t].has(mandatory))add(mandatory);}else{for(int i=0;i<8;++i){
U bits=z.ready.a[i]&release[t].a[i];if(!bits)continue;if(gate>-9.){U can=0;
for(int h=z.head;h>=0;h=live[h].next)can|=cand[live[h].k].a[i];if(i==f/64)can|=U(1)<<(f&63);bits&=can;}
while(bits){int k=i*64+__builtin_ctzll(bits);bits&=bits-1;add(k);}}}}if(!items)return false;trim();survive+=items;
if(t==n)break;memset(slot,0,sizeof slot);groups=0;for(int h=0;h<items;++h){auto u=pool[h];int k=u.k;
links[t][h]=(u.prev<<9)+k;const Group& z=active[u.group];Mask r=z.rest;r.del(k);
U hash=z.hash^token[k];int idx=hash&(HASH-1);while(slot[idx]){auto& old=next[slot[idx]-1];
if(old.hash==hash&&!memcmp(&old.rest,&r,sizeof r))break;idx=(idx+1)&(HASH-1);}if(!slot[idx]){
Group& y=next[groups];slot[idx]=++groups;y=z;y.hash=hash;y.rest=r;y.alt=diffB(z,t,k);
y.d=u.next;y.head=-1;y.anchor=!y.d;y.ready.del(k);for(int i=0;i<cnt[k];++i){
int v=succ[k][i];if(!r.intersects(need[v]))y.ready.set(v);}for(int i=(k>>5)+1;i<=n/32;++i)y.pre[i]-=op[k];}
Group& y=next[slot[idx]-1];u.next=y.head;y.head=h;u.val-=credit(k,r);live[h]=u;}swap(active,next);}
++completed;tangent=-1e90;int at=-1;
for(int i=0;i<items;++i)if(pool[i].val>tangent&&cur.c+pool[i].dc<=B)tangent=pool[i].val,at=i;if(at<0)return false;
Plan trial=cur;trial.a[rk(n)]=cur.a[rk(pool[at].k)];
for(int i=n-1,h=pool[at].prev;i;--i){int z=links[i][h];trial.a[rk(i)]=cur.a[rk(z&511)];h=z>>9;}trial.assess();
if(trial.value()>bestVal+1e-14){++wins;best=trial;bestVal=trial.value();
gain+=100.*(exp(bestVal)-exp(old))/(Q+100000*(n-1));}return true;}bool recorded=false;void capture(double progress){
if(!recorded&&progress>=.25){parent=best;recorded=true;}}void final(double end){double begin=cpu();
if(begin+.004>=end)return;cur=best;reset();mobility=0.;if(!recorded)parent=cur;for(int i=1;i<=n;++i){int x=cur.a[i];
mobility+=min(i-le(x),120)+min(ri(x)-i,120);}mobility*=.5/n;if(mobility>freedom)return;
double stop=begin+(end-begin)*(mobility>53?.55:.92);double factor=sqrt(480./n)*clamp(sqrt((stop-begin)/.49),.25,1.1);
int base=clamp(int(beam*factor),64,1800),miss=0;double pace=0.;for(int i=0;i<rounds;++i){double a=cpu(),left=stop-a;
if(left<.004||miss>=3)break;rev=(i+sequence)&1;cur=best;reset();weighted=i>=3;beam=base;if(i>=2){
beam=clamp(int(base*(.72+uni()*.93)),64,2048);radius=43+pick(137);gate=-.95-.55*uni();
gamma=-.038-.14*uni();impair=-.095-.215*uni();quad=-.004-.018*uni();}if(pace>0){if(left<pace*74)break;
beam=min(beam,int(min(3000.,left*.82/pace)));}double mark=bestVal;if(!optimize(stop))break;double speed=(cpu()-a)/beam;
pace=pace?.4*pace+.6*speed:speed;if(bestVal>mark+1e-14)miss=0;else ++miss;}used+=cpu()-begin;}}namespace Site{
double value[N],avg;double bonus(int t){return clamp(.83*value[t],-.65*edgeScale,.65*edgeScale);}
void note(int t,double next){double y=max(0.,next)-max(0,-W[cur.a[t]][cur.a[t+1]]);
double a=clamp(y,-2.*edgeScale,2.*edgeScale);avg+=.0017*(a-avg);value[t]+=.116*(a-avg-value[t]);}}namespace Recourse{
int mode=1,maxBack=5;double margin=.09,faith=.35,trigger=.14,spread=.69;ll offered,rewound,won,descended;
struct Pending{Move original,other;int otherPivot,base,count;double paid,alt;bool valid;
void reverse(Ledger::Book& book){book.undo(base);int a=original.a,b=original.b,c=original.c,d=original.d;
Move m{a,a+d-c,a+d-b,d,0,{}};m.eval();m.apply();for(int i:{a,b,c,d})oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
--Learn::count;}};}int ctrl=7;double heat=.275,gumb=.067,wide=.94;double goal=.47,tmax=.59,targetEnd=.024,cut=.32;
double coolPow=1.,roll=.50,wPeak=1.012,branchTax=2.3,speed=.8;int dmin=9,dband=43,cperiod=40,tourMax=3;namespace Cup {
constexpr int K=4;int owner[N],seen[N],stamp,nxt[N],target[N][N],degree[N];int q,task[K][N],size[K];
bool augment(int i){for(int k=0;k<degree[i];++k){int j=target[i][k];if(seen[j]==stamp)continue;
if(!owner[j]){owner[j]=i;return true;}}for(int k=0;k<degree[i];++k){int j=target[i][k];if(seen[j]==stamp)continue;
seen[j]=stamp;if(augment(owner[j])){owner[j]=i;return true;}}return false;}bool cover(bool){for(int i=1;i<=n;++i){
owner[i]=nxt[i]=degree[i]=0;for(int j=i+1;j<=n;++j){
int x=cur.a[i],y=cur.a[j];if(desc[x][y]||V[x].r<=V[y].l)target[i][degree[i]++]=j;}}
for(int i=n;i;--i){++stamp;augment(i);}q=0;for(int i=1;i<=n;++i)if(owner[i])nxt[owner[i]]=i;else ++q;
if(q>K||q<2)return false;q=0;for(int i=1;i<=n;++i)if(!owner[i]){size[q]=0;
for(int j=i;j;j=nxt[j])task[q][++size[q]]=cur.a[j];++q;}return true;}}
namespace Loom {using Byte=unsigned char;constexpr double neg=-1e90;constexpr int cap=80000000;
int d[4],x[4][N],ch[N],r[N],O[4][N],P[4][N],lo[4][N],hi[4][N];
int dep[4][4][N],start[4][N],finish[4][N],beg[N],L[N],H[N];
int bot[N][N],top[N][N],stamp[N][N],rank0[N],left[4][4][N],right[4][4][N];struct Arena{int r=0,m=0,c=0;
unique_ptr<double[]> buf;unique_ptr<int[]> addr;unique_ptr<Byte[]> trace;void reserve(int a,int b,int t){
if(r<a)buf.reset(),buf.reset(new double[r=a]);if(m<b)addr.reset(),addr.reset(new int[m=b]);
if(c<t)trace.reset(),trace.reset(new Byte[c=t]);}} arena;double a[N][N],b[N][N],z[N][N],w[N][N],co;
int why,states,rows,used;inline double fee(int i,int k,int y){
return co*(ll(O[i][d[i]]-O[i][k])*V[y].p-ll(P[i][d[i]]-P[i][k])*V[y].o);}void setup(int rad){int id[]={0,1,2,3};
for(int i=0;i<Cup::q;++i)for(int j=0;j<i;++j)if(Cup::size[id[i]]>Cup::size[id[j]])swap(id[i],id[j]);
for(int i=0;i<4;++i){d[i]=i<Cup::q?Cup::size[id[i]]:0;for(int u=1;u<=d[i];++u){
int y=x[i][u]=Cup::task[id[i]][u];ch[y]=i;r[y]=u;O[i][u]=O[i][u-1]+V[y].o;P[i][u]=P[i][u-1]+V[y].p;}}
for(int i=0;i<4;++i){for(int u=1;u<=d[i];++u){int y=x[i][u];lo[i][u]=max(V[y].l,lo[i][u-1]+1);
for(int j=0;j<4;++j)dep[i][j][u]=dep[i][j][u-1];for(int p:V[y].pre)dep[i][ch[p]][u]=max(dep[i][ch[p]][u],r[p]);}
hi[i][d[i]]=n;for(int u=d[i];u;--u)hi[i][u-1]=min(V[x[i][u]].r,hi[i][u])-1;}int m=0;for(int i=1;i<=n;++i){
int y=cur.a[i];rank0[y]=i;if(ch[y])beg[++m]=i;}beg[m+1]=n+1;for(int j=1;j<4;++j){int k=0;for(int u=0;u<=d[j];++u){
if(u>rad)lo[j][u]=max(lo[j][u],rank0[x[j][u-rad]]);if(u+rad<d[j])hi[j][u]=min(hi[j][u],rank0[x[j][u+rad+1]]-1);
while(k<d[0]&&dep[0][j][k+1]<=u)++k;start[j][u]=dep[j][0][u];finish[j][u]=k;}}
for(int i=1;i<4;++i)for(int j=1;j<4;++j)if(i!=j){int a=0,b=0;for(int u=0;u<=d[i];++u){
while(a<=d[j]&&(hi[j][a]<lo[i][u]||a<dep[i][j][u]))++a;while(b<d[j]&&lo[j][b+1]<=hi[i][u]&&dep[j][i][b+1]<=u)++b;
left[i][j][u]=a;right[i][j][u]=b;}}int l=0,h=0;for(int i=0;i<=m;++i){while(h<d[0]&&lo[0][h+1]-h-1<=i)++h;
while(l<d[0]&&hi[0][l]-l<i)++l;L[i]=max(l,beg[max(0,i-rad)]-i);H[i]=min(h,beg[min(m,i+rad)+1]-1-i);}
double g=max(1,cur.g);co=g*invB;auto cost=[&](int u,int v){return E[u][v].g-.000002*g*E[u][v].e;};
for(int v=1;v<=n;++v){double base=cost(x[ch[v]][r[v]-1],v);for(int u=0;u<=n;++u)w[u][v]=cost(u,v)-base;}
for(int u=0;u<=n;++u)for(int k=0;k<=d[0];++k){a[u][k]=w[x[0][k]][u];b[u][k]=w[u][x[0][k]];z[u][k]=fee(0,k,u);}}
using D2 [[gnu::vector_size(16)]]=double;using I2 [[gnu::vector_size(16)]]=long long;
inline D2 load(const double *p){D2 v;memcpy(&v,p,16);return v;}
inline I2 readTag(const ll *p){I2 v;memcpy(&v,p,16);return v;}
inline void store(void *p,const auto &v){memcpy(p,&v,16);}inline D2 mx(D2 x,D2 y){return x>y?x:y;}
double solve(int rad,Plan& out,double end){states=rows=used=why=0;if(!Cup::cover(false)||Cup::q>4){why=2;return neg;}
setup(rad);int K=d[0]+1,A=d[1]+1,B=d[2]+1,C=d[3]+1,sz=B*C*K;arena.reserve(4*sz,A*B*C,min(cap,A*sz));
double *buf=arena.buf.get();int *addr=arena.addr.get();Byte *trace=arena.trace.get();memset(stamp,-1,sizeof stamp);
int v[4]={},step[]={0,0,C,1};for(int &u=v[1];u<A;++u)
for(int v2=left[1][2][u];v2<=right[1][2][u];++v2){v[2]=v2;
for(int v3=max(left[1][3][u],left[2][3][v2]),e=min(right[1][3][u],right[2][3][v2]);v3<=e;++v3){
if(!(rows++&1023)&&cpu()>=end){why=1;return neg;}v[3]=v3;int h=u+v2+v3;int l=L[h],p=H[h],id=v2*C+v3;
for(int i=1;i<4;++i){int j=v[i];l=max(l,max(start[i][j],lo[i][j]-h));p=min(p,min(finish[i][j],hi[i][j]-h));}
if(l>p)continue;if(states+p-l+1>cap){why=3;return neg;}addr[u*B*C+id]=states-l;Byte *path=trace+states;
states+=p-l+1;ll tag[N];memset(tag+l,0,(p-l+1)*sizeof(ll));double *dst=buf+id*K;
int last[]={0,x[1][u],x[2][v2],x[3][v3]};for(int i=1;i<4;++i){double *row=dst+i*sz;if(!v[i]){
fill(row+l,row+p+1,neg);if(!h)row[0]=0;continue;}int j=v2-(i==2),k=v3-(i==3);
if(stamp[j][k]!=u-(i==1)){fill(row+l,row+p+1,neg);continue;}int ll=max(l,bot[j][k]),rr=min(p,top[j][k]);
if(ll>rr){fill(row+l,row+p+1,neg);continue;}fill(row+l,row+ll,neg);fill(row+rr+1,row+p+1,neg);int y=last[i];double f=0;
for(int c=1;c<i;++c)f+=fee(c,v[c],y);double d1=i==1?0:w[last[1]][y],d2=i==2?0:w[last[2]][y],d3=i==3?0:w[last[3]][y];
double *src=dst-step[i]*K;int k0=ll;for(;k0<rr;k0+=2){int k=k0;
D2 e0=load(src+k)+load(a[y]+k),e1=load(src+sz+k)+d1,e2=load(src+2*sz+k)+d2,e3=load(src+3*sz+k)+d3;
D2 p0=mx(e0,e1),p1=mx(e2,e3),e=mx(p0,p1);I2 s=p1>p0;I2 t=(s&2)|((s?(e3>e2):(e1>e0))&1);store(row+k,e+load(z[y]+k)+f);
store(tag+k,readTag(tag+k)|(t<<(i*2)));}for(int k=k0;k<=rr;++k){
double e0=src[k]+a[y][k],e1=src[sz+k]+d1,e2=src[2*sz+k]+d2,e3=src[3*sz+k]+d3;double p0=max(e0,e1),p1=max(e2,e3);
int t=((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));row[k]=max(p0,p1)+z[y][k]+f;tag[k]|=t<<(i*2);}}
dst[l]=h?neg:0.;path[0]=tag[l];for(int k=l+1;k<=p;++k){
double e0=dst[k-1],e1=dst[sz+k-1]+b[last[1]][k],e2=dst[2*sz+k-1]+b[last[2]][k],e3=dst[3*sz+k-1]+b[last[3]][k];
double p0=max(e0,e1),p1=max(e2,e3);path[k-l]=tag[k]|((p1>p0)<<1)|((e3>e2)&(p1>p0))|((e1>e0)&(p1<=p0));
dst[k]=max(p0,p1);}++used;stamp[v2][v3]=u;bot[v2][v3]=l;top[v2][v3]=p;}}double best=neg;int h=-1;
for(int i=0;i<4;++i)if(buf[(i+1)*sz-1]>best)best=buf[(i+1)*sz-1],h=i;if(h<0){why=4;return neg;}
for(int i=0;i<4;++i)v[i]=d[i];out=cur;for(int t=n;t;--t){int where=addr[(v[1]*B+v[2])*C+v[3]]+v[0];
int prev=(trace[where]>>(2*h))&3;assert(v[h]>0);out.a[t]=x[h][v[h]--];h=prev;}out.assess();
double g=max(1,cur.g),real=out.g-cur.g-co*(out.c-cur.c)-g*.000002*(out.e-cur.e);return real;}}namespace Loom {
int radius=8,passes,wins,all;double spent,saved;bool small(){int stack[4],c=0;for(int i=1;i<=n;++i){
int x=best.a[i],j=0;for(;j<c;++j){int z=stack[j];if(desc[z][x]||V[z].r<=V[x].l)break;}if(j==c){if(c==4)return false;
stack[c++]=x;}}return true;}void run(double end){double start=cpu();if(start+.01>=end||!small())return;cur=best;
if(!Cup::cover(false))return;int states=1;for(int i=0;i<Cup::q;++i)states*=Cup::size[i]+1;
int rad=states<(end-start)*25.e6?n:min(n,radius);int miss=0;for(int i=0;i<20&&miss<2&&cpu()+.005<end;++i){Plan out;
double gain=solve(rad,out,end-.003);if(why)break;++passes;all+=rad==n;
if(gain>1.e-8&&out.c<=B&&out.value()>bestVal+1.e-13){double old=bestVal;cur=out;retain();++wins;miss=0;
saved+=100.*(exp(bestVal)-exp(old))/(Q+100000.*(n-1));}else{if(rad==n)break;rad=min(n,rad*2);++miss;}}
spent=cpu()-start;}}namespace DimerEngine {
using Bits=bitset<N>;
double value(ll c,int g,int r){return (g==0&&n>1?-60.:log((double)max(1,g)))-c*invB-.000002*r;}
bool verified(Plan& p){
 Bits used;
 for(int i=1;i<=n;++i){int x=p.a[i];if(x<1||x>n||used[x]||V[x].l>i||V[x].r<i||(anc[x]&~used).any())return false;used.set(x);}
 return p.c<=B;
}
}
namespace PairIsland {
constexpr int M=10,T=1<<M;
struct Part{int a,b,o,p,start,l,r;};
struct Item{ll c;int g,r,from;};
struct Trail{int from,v;};
struct Data{
 int m=0,L[M],R[M],need[M],touch[M];Part q[M];Edge gain[M][M];
 ll fixedFee,unary[M][M];int restG,restR,floorG[M+1];
 ll O[T],P[T],floorC[T],allP;
 int allowed[M],mask[M+1];
};
int scopes,finished,dpSlots,trans,dropped,won,caps;double paid,peak;
bool shape(Data&d,const Plan&a,const vector<int>&places,int span){
 const int m=d.m=places.size();if(m<2||m>M)return false;
 int owners[N],rank[N],prefO[N]={},prefP[N]={};fill(owners,owners+N,-1);
 for(int i=0;i<m;++i){
    int t=places[i];if(t<1||t+span-1>n||(i&&places[i-1]+span>t))return false;
    int x=a.a[t],y=a.a[t+span-1];owners[x]=owners[y]=i;
    d.q[i]={x,y,V[x].o+(span>1?V[y].o:0),V[x].p+(span>1?V[y].p:0),t,max(V[x].l,V[y].l-span+1),min(V[x].r,V[y].r-span+1)};
    d.touch[i]=i&&places[i-1]+span==t;
 }
 for(int j=1;j<=n;++j){int z=a.a[j];rank[z]=j;bool fixed=owners[z]<0;
    prefO[j]=prefO[j-1]+(fixed?V[z].o:0);prefP[j]=prefP[j-1]+(fixed?V[z].p:0);
 }
 d.fixedFee=a.c;d.restG=a.g;d.restR=a.e;d.allP=0;
 for(int x=0;x<m;++x){
    auto&u=d.q[x];int l=u.l,r=u.r,req=0;
    for(int z=1;z<=n;++z)if(owners[z]<0){
       if(anc[u.a][z]||anc[u.b][z])l=max(l,rank[z]+1);
       if(desc[u.a][z]||desc[u.b][z])r=min(r,rank[z]-span);
    }else if(owners[z]!=x&&(anc[u.a][z]||anc[u.b][z]))req|=1<<owners[z];
    d.need[x]=req;d.L[x]=l;d.R[x]=r;d.allP+=u.p;
    for(int k=0;k<m;++k){
       const int t=places[k];d.unary[k][x]=ll(prefO[t-1])*u.p+ll(prefP[n]-prefP[t+span-1])*u.o;
       d.gain[k][x]={0,0};
       if(!d.touch[k])d.gain[k][x]=d.gain[k][x]+E[a.a[t-1]][u.a];
       if(k+1==m||!d.touch[k+1])d.gain[k][x]=d.gain[k][x]+E[u.b][a.a[t+span]];
       if(l<=t&&t<=r)d.allowed[k]|=1<<x;
    }
    d.fixedFee-=d.unary[x][x];d.restG-=d.gain[x][x].g;d.restR-=d.gain[x][x].e;
    if(d.touch[x]){auto e=E[d.q[x-1].b][u.a];d.restG-=e.g;d.restR-=e.e;}
    for(int y=0;y<x;++y)d.fixedFee-=ll(d.q[y].o)*u.p;
 }
 d.O[0]=d.P[0]=d.floorC[0]=0;const int ALL=(1<<m)-1;
 for(int mask=1;mask<=ALL;++mask){
    int x=__builtin_ctz((unsigned)mask),k=mask^(1<<x);auto&u=d.q[x];
    d.O[mask]=d.O[k]+u.o;d.P[mask]=d.P[k]+u.p;d.floorC[mask]=d.floorC[k];
    for(int v=k;v;v&=v-1){const auto&y=d.q[__builtin_ctz((unsigned)v)];d.floorC[mask]+=min(ll(u.o)*y.p,ll(y.o)*u.p);}
 }
 return d.fixedFee>=0&&d.restG>=0&&d.restR>=0;
}
bool dominates(const Item&a,const Item&b){return a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
bool add(vector<Item>&v,Item a,int cap){
 for(const auto&b:v)if(dominates(b,a)){++dropped;return false;}
 size_t n=0;for(const auto&b:v)if(!dominates(a,b))v[n++]=b;v.resize(n);
 if(cap>0&&n>=size_t(cap)){
   auto key=[](const Item&q)->double{return .000015*q.g-.000002*q.r-q.c*invB;};
   auto it=min_element(v.begin(),v.end(),[&](auto x,auto y){return key(x)<key(y);});
   if(key(*it)>=key(a)){++caps;return false;}*it=v.back();v.pop_back();++caps;
 }
 return true;
}
bool solve(Plan&out,const Plan&a,const vector<int>&places,double end,int cap,int span=2){
 const double start=cpu();if(end-start<.003)return false;
 Data d{};if(!shape(d,a,places,span))return false;++scopes;
 const int m=d.m,ALL=(1<<m)-1;vector<vector<Item>> h((1<<m)*m);
 vector<Trail> trail{{0,-1}};trail.reserve(4096);
 double base=a.value(),best=base;int answer=0;Item chosen{};
 auto push=[&](int mask,int x,Item q){
   if(mask==ALL){double score=DimerEngine::value(q.c,q.g,q.r);if(score<=best+1.e-13)return;
      best=score;answer=trail.size();trail.push_back({q.from,x});chosen=q;
   }else{
      auto&cell=h[mask*m+x];if(!add(cell,q,cap))return;
      trail.push_back({q.from,x});q.from=int(trail.size())-1;cell.push_back(q);
   }
 };
 ll least[M][M+1]={};
 for(int j=0;j<m;++j){
   least[j][m]=1LL<<55;for(int k=m-1;k>=0;--k)least[j][k]=(d.allowed[k]&(1<<j))?min(d.unary[k][j],least[j][k+1]):least[j][k+1];
 }
 auto extend=[&](int mask,int k,int y,int x,int rem,Item v){
   auto e=d.gain[k][x];if(k&&d.touch[k])e=e+E[d.q[y].b][d.q[x].a];
   v.c+=d.unary[k][x]+d.O[mask]*d.q[x].p;v.g+=e.g;v.r+=e.e;
   ll lower=d.floorC[rem]+(d.O[mask]+d.q[x].o)*d.P[rem];
   for(int d0=rem;d0;d0&=d0-1){lower+=least[__builtin_ctz((unsigned)d0)][k+1];if(v.c+lower>B)return;}
   if(v.c+lower<=B){++trans;push(ALL^rem,x,v);}
 };
 for(int x=0;x<m;++x)if((d.allowed[0]&(1<<x))&&!d.need[x])extend(0,0,0,x,ALL^(1<<x),{d.fixedFee,d.restG,d.restR,0});
 bool worked=true;
 for(int mask=1;mask<ALL;++mask){
   if(cpu()>=end||trail.size()>195000){worked=false;break;}
   int left=d.allowed[__builtin_popcount((unsigned)mask)]&~mask,k=__builtin_popcount((unsigned)mask);if(!left)continue;
   ++dpSlots;
   for(int i=left;i;i&=i-1){
      int x=__builtin_ctz((unsigned)i);if(d.need[x]&~mask)continue;
      const int rem=ALL^(mask|(1<<x));
      for(int b=mask;b;b&=b-1){
        int y=__builtin_ctz((unsigned)b);
        for(auto v:h[mask*m+y])extend(mask,k,y,x,rem,v);
      }
   }
 }
 finished+=worked;paid+=cpu()-start;
 if(!answer)return false;
 out=a;
 for(int i=m-1;i>=0;--i){if(!answer)return false;const auto z=trail[answer];const auto q=d.q[z.v];out.a[places[i]]=q.a;if(span>1)out.a[places[i]+1]=q.b;answer=z.from;}
 out.assess();if(answer||out.c!=chosen.c||out.g!=chosen.g||out.e!=chosen.r||!DimerEngine::verified(out))return false;
 ++won;peak=max(peak,best-base);return true;
}
}
namespace CycleWeir {
constexpr int Jump=11;
struct Arc{int to;float merit;};
struct Beam{int n;int a[9];double v;};
struct SetMark{vector<int> at;double merit;};
int calls,readiness,expanded,cycles,newSets,tried,adopted;double paid,peak;
double value(double G,ll fee,const Edge&e){return e.g-G*(invB*fee+.000002*e.e);}
vector<SetMark> choose(const Plan&a,int flavor,double stop){
 const double G=max(1,a.g),fund=flavor==0?.88:flavor==1?.23:1.41;
 int P[N]={},O[N]={};
 for(int k=1;k<=n;++k){int x=a.a[k];P[k]=P[k-1]+V[x].p;O[k]=O[k-1]+V[x].o;}
 vector<pair<float,int>> high;
 array<vector<Arc>,N> adj;
 auto cross=[&](int i,int j){
    const int x=a.a[i],y=a.a[j];ll o=O[j-1],p=P[n]-P[j];
    if(i<j)o-=V[x].o;else p-=V[x].p;
    ll actual=ll(O[i-1])*V[x].p+ll(P[n]-P[i])*V[x].o;
    return o*V[x].p+p*V[x].o-actual;
 };
 for(int i=1;i<=n;++i){
    if(!(i&7)&&cpu()>=stop)break;
    const int x=a.a[i];const auto old=E[a.a[i-1]][x]+E[x][a.a[i+1]];
    vector<Arc> v;
    for(int j=V[x].l;j<=V[x].r;++j)if(abs(i-j)>1){
       const int l=a.a[j-1],r=a.a[j+1],y=a.a[j];
       const bool a0=l&&desc[x][l],b0=r&&anc[x][r];
       if((a0&&V[l].l==V[l].r)||(b0&&V[r].l==V[r].r))continue;
       const auto e=E[l][x]+E[x][r]-old;
       double merit=value(G,cross(i,j),e)+(1-fund)*G*invB*cross(i,j)-14500.*(a0+b0);
       merit+=flavor==1?45.*min(70,abs(i-j)):20.*min(25,abs(i-j));
       if(merit>-45000.)v.push_back({j,float(merit)});
    }
    auto better=[](auto a,auto b){return a.merit>b.merit;};
    if(v.size()>Jump){nth_element(v.begin(),v.begin()+Jump,v.end(),better);v.resize(Jump);}
    if(!v.empty()){sort(v.begin(),v.end(),better);high.emplace_back(-v[0].merit,i);adj[i]=move(v);}
 }
 int focus=min(27,int(high.size()));if(int(high.size())>focus)nth_element(high.begin(),high.begin()+focus,high.end());high.resize(focus);sort(high.begin(),high.end());
 vector<SetMark> out,old;
 auto add=[&](const Beam&b,double score){
    vector<int> at(b.a,b.a+b.n);sort(at.begin(),at.end());score+=480.*b.n;
    for(auto&u:old)if(u.at==at){u.merit=max(u.merit,score);return;}
    old.push_back({move(at),score});
 };
 auto cmp=[](auto a,auto b){return a.v>b.v;};
 for(auto [_,u]:high)if(cpu()<stop){
    vector<Beam> now{{1,{u},0.}},next;float safe=-95000.f;
    for(int d=1;d<=7&&!now.empty()&&cpu()<stop;++d){
       next.clear();
       for(const auto& b:now)for(auto [j,merit]:adj[b.a[d-1]]){
          if(j==u&&d>=3){++cycles;add(b,b.v+merit);continue;}
          if(d>=7||find(b.a,b.a+d,j)!=b.a+d||b.v+merit<safe)continue;
          Beam v=b;v.a[d]=j;v.n=d+1;v.v+=merit;next.push_back(v);++expanded;
       }
       if(next.size()>11){nth_element(next.begin(),next.begin()+11,next.end(),cmp);next.resize(11);}
       now.swap(next);
    }
 }
 auto rank=[](const auto&a,const auto&b){return a.merit>b.merit;};
 sort(old.begin(),old.end(),rank);const int top=min<int>(17,old.size());
 newSets+=old.size();
 for(int i=0;i<top;++i){
    if(cpu()>=stop)break;
    if(i<8)out.push_back(old[i]);
    for(int j=i+1;j<top;++j){
       vector<int> v;set_union(old[i].at.begin(),old[i].at.end(),old[j].at.begin(),old[j].at.end(),back_inserter(v));
       if(v.size()<5||v.size()>PairIsland::M||v==old[i].at||v==old[j].at)continue;
       bool dup=false;for(const auto& z:out)if(z.at==v){dup=true;break;}
       if(!dup)out.push_back({move(v),.56*(old[i].merit+old[j].merit)+2500.});
       if(out.size()>=27)break;
    }
    if(out.size()>=27)break;
 }
 sort(out.begin(),out.end(),rank);return out;
}
bool run(Plan&out,const Plan&a,int flavor,double end){
 const double start=cpu();if(n<31||end-start<.025)return false;
 ++calls;auto groups=choose(a,flavor,min(end-.010,start+.047));if(groups.empty())return false;++readiness;
 Plan best=a;bool good=false;int k=0;
 for(auto& [v,r]:groups){
   if(cpu()+.004>=end||k>=10)break;++k;++tried;
   Plan p;if(PairIsland::solve(p,a,v,min(end,cpu()+.018),19,1)&&p.value()>best.value()+1.e-13){
      best=p;good=true;++adopted;
   }
 }
 paid+=cpu()-start;
 if(!good)return false;
 out=best;peak=max(peak,best.value()-a.value());return true;
}
}
namespace SeamBlocks {
constexpr int Max=6;
struct Swap{int i=0,j=0,k=0,deltaO=0,deltaP=0;ll cost=0;Edge g{};double rank=-1e90;};
struct Bag{Swap a[Max];int n=0;};
int polls,finished,winners,taken,proofPairs,overPair,peak,moved;
long long tried,links,rej;
double gain,paid;
void include(Bag& b,Swap x){
 int k=min(b.n,Max-1);if(b.n==Max&&x.rank<=b.a[k].rank)return;
 while(k&&x.rank>b.a[k-1].rank)b.a[k]=b.a[k-1],--k;
 b.a[k]=x;b.n=min(Max,b.n+1);
}
Edge left(const Plan&a,int i,int j){return E[a.a[i-1]][a.a[j]]-E[a.a[i-1]][a.a[i]];}
Edge right(const Plan&a,int i,int j,int w){return E[a.a[j+w-1]][a.a[i+w]]-E[a.a[i+w-1]][a.a[i+w]];}
Swap changes(const Plan&a,const ll*O,const ll*P,int i,int j,int w){
 ll q=O[i+w-1]-O[i-1],r=O[j+w-1]-O[j-1],p=P[i+w-1]-P[i-1],s=P[j+w-1]-P[j-1];
 ll fee=(r-q)*(P[j-1]-P[i+w-1])+(p-s)*(O[j-1]-O[i+w-1])+r*p-q*s;
 Edge e=left(a,i,j)+right(a,i,j,w)+left(a,j,i)+right(a,j,i,w);
 return {i,j,w,int(r-q),int(s-p),fee,e};
}
bool collide(Swap a,Swap b){
 for(int i:{a.i,a.j})for(int j:{b.i,b.j})if(i<j+b.k&&j<i+a.k)return true;
 return false;
}
pair<ll,Edge> mixed(const Plan&a,Swap x,Swap y){
 ll c=x.cost+y.cost;Edge e=x.g+y.g;int L[2]={x.i,x.j},R[2]={y.i,y.j};
 auto edge=[&](int a0,int a1,int b0,int b1){return E[a.a[a1]][a.a[b1]]-E[a.a[a1]][a.a[b0]]
                                                -E[a.a[a0]][a.a[b1]]+E[a.a[a0]][a.a[b0]];};
 for(int p=0;p<2;++p)for(int q=0;q<2;++q){
    const int i=L[p],j=R[q],sign=(p==q?1:-1);
    if(i<j){
       c+=ll(sign*x.deltaO)*y.deltaP;
       if(i+x.k==j)e=e+edge(i+x.k-1,L[p^1]+x.k-1,j,R[q^1]);
    }else{
       c+=ll(sign*y.deltaO)*x.deltaP;
       if(j+y.k==i)e=e+edge(j+y.k-1,R[q^1]+y.k-1,i,L[p^1]);
    }
 }
 return {c,e};
}
double merit(ll t,int g,int r){return (g?log(double(g)):-60.)-t*invB-.000002*r;}
bool run(Plan&out,const Plan&a,double stop){
 if(n<24||cpu()+.009>=stop)return false;
 ++polls;const double t=cpu(),until=t+.70*(stop-t),mass=max(1,a.g),rho=.000002*mass,pay=mass*invB;
 auto L=make_unique<array<array<Bag,2>,N>>(),R=make_unique<array<array<Bag,2>,N>>();
 ll O[N]{},P[N]{};
 for(int i=1;i<=n;++i){O[i]=O[i-1]+V[a.a[i]].o;P[i]=P[i-1]+V[a.a[i]].p;}
 auto quality=[&](Edge e){return e.g-rho*e.e;};
 for(int w:{7,1,13,3,21,5,34,9}){
    if(w*2+1>n||cpu()>=until)continue;
    int l[N],r[N];bitset<N> members[N],pred[N];
    for(int i=1;i+w-1<=n;++i){
       l[i]=1;r[i]=n-w+1;
       for(int j=0;j<w;++j){
          int x=a.a[i+j];l[i]=max(l[i],V[x].l-j);r[i]=min(r[i],V[x].r-j);
          members[i].set(x);pred[i]|=anc[x];
       }
    }
    for(int i=1;i+w*2<=n;++i){
       if((i&7)==0&&cpu()>=until)break;
       int z=w>=5?1:0;
       for(int j=max(i+w+1,l[i]);j<=r[i];++j){
          if(i<l[j]||i>r[j]||(pred[j]&members[i]).any())continue;
          ++tried;
          Swap q=changes(a,O,P,i,j,w);
          double v=quality(q.g)-pay*q.cost;
          q.rank=v-quality(left(a,i,j));include((*L)[i][z],q);
          q.rank=v-quality(left(a,j,i));include((*L)[j][z],q);
          q.rank=v-quality(right(a,i,j,w));include((*R)[i+w-1][z],q);
          q.rank=v-quality(right(a,j,i,w));include((*R)[j+w-1][z],q);
       }
    }
 }
 double old=a.value(),best=old+1.e-13;bool won=false;
 for(int k=1;k<n;++k){
    if((k&7)==0&&cpu()+.0007>=stop)break;
    for(auto& a0:(*R)[k])for(auto& a1:(*L)[k+1])for(int i=0;i<a0.n;++i)for(int j=0;j<a1.n;++j){
       Swap x=a0.a[i],y=a1.a[j];
       if(collide(x,y))continue;
       ++links;
       auto [fee,e]=mixed(a,x,y);const ll c=a.c+fee;
       if(c>B)continue;
       const bool m0=a.c+x.cost>B||merit(a.c+x.cost,a.g+x.g.g,a.e+x.g.e)<old+1.e-13;
       const bool m1=a.c+y.cost>B||merit(a.c+y.cost,a.g+y.g.g,a.e+y.g.e)<old+1.e-13;
       if(!m0&&!m1)continue;
       const double v=merit(c,a.g+e.g,a.e+e.e);if(v<=best)continue;
       Plan q=a;auto tack=[&](Swap z){for(int i=0;i<z.k;++i)swap(q.a[z.i+i],q.a[z.j+i]);};
       tack(x);tack(y);q.assess();
       if(q.g!=a.g+e.g||q.e!=a.e+e.e||q.c!=c){++rej;continue;}
       bitset<N> seen;bool valid=true;
       for(int i=1;i<=n;++i){
          int x=q.a[i];if(V[x].l>i||V[x].r<i||(anc[x]&~seen).any()){valid=false;break;}seen.set(x);
       }
       if(!valid)continue;
       const int width=max(x.k,y.k);peak=max(peak,width);
       moved=max(moved,2*(x.k+y.k));proofPairs+=m0&&m1;
       overPair+=a.c+x.cost>B||a.c+y.cost>B;
       best=v;out=q;won=true;
    }
 }
 ++finished;
 if(won){++winners;gain=max(gain,best-old);}
 paid+=cpu()-t;return won;
}
}

// This file is included after CF2291A BaseOwned's Plan/read/runner globals. See INTEGRATION.md.
// Equal-cost discard and active arms MUST call the same run function; it never advances owner's RNG.
namespace CutPriceBridge {
struct Outcome{int attempted=0,valid=0,secondary=0; long long nodes=0; double t=0,rootV=0,altV=0;};
bool run(Plan &out,const Plan& root,double end,Outcome& log,int companionMode=3,int primaryMode=2,
         int attempts=22,int width=18,int maxBand=140,uint64_t localSeed=0xfdfd84d52ULL) {
 if(n<7 || !feasible || cpu()+.014>=end)return false;
 double start=cpu();cutprice::Graph d(n);d.C0=Cbase;d.B=B;d.Q=Q;
 for(int x=1;x<=n;x++){d.O[x]=V[x].o;d.P[x]=V[x].p;d.lo[x]=V[x].l-1;d.hi[x]=V[x].r-1;
  for(int y:V[x].suc)d.arcs.emplace_back(x,y);for(int y=1;y<=n;y++){d.S[x*(n+1)+y]=E[x][y].g;d.R[x*(n+1)+y]=E[x][y].e;}}
 std::vector<int> old(root.a+1,root.a+n+1);cutprice::Router r(d,old);cutprice::Planner pl(r);cutprice::RNG gen(localSeed);cutprice::Options o;o.width=width;o.pad=5;o.maxBand=maxBand;
 auto ss=pl.seeds(attempts,primaryMode,maxBand-2*o.pad,gen);double hv=-1;bool found=false;log.rootV=root.value();
 for(auto &s:ss){if(cpu()+.002>=end)break;auto pp=pl.companion(s,companionMode,gen,maxBand-2*o.pad);++log.attempted;log.secondary+=pp.gg.size()>1;
  auto a=r.route(pp.gg,o);if(!a.ok)continue;++log.valid;if(a.best.e.score<=hv)continue;Plan q=root;std::bitset<N> used;bool ok=true;
  for(int j=1;j<=n;j++){int x=a.best.p[j-1];if(x<1||x>n||used[x]||V[x].l>j||V[x].r<j||(anc[x]&~used).any()){ok=false;break;}q.a[j]=x;used.set(x);}
  if(!ok)continue;q.assess();if(q.c>B||q.c!=a.best.e.C||q.g!=a.best.e.G||q.e!=a.best.e.R)continue;found=true;hv=a.best.e.score;out=q;log.altV=q.value();
 }
 log.nodes=r.stat.nodes;log.t=cpu()-start;return found;
}
}

void chained(double end){if(cpu()>=end)return;cur=best;reset();initW();Learn::init();
 int cpArm=1;double cpFire=.17,cpReserve=0;bool cpFired=false;
#ifdef CP_RESEARCH
 if(const char*v=std::getenv("CP_ARM"))cpArm=std::atoi(v);
#endif

for(int i=0;i<4096;++i){noise[i]=-log(-log((i+.5)/4096.));noise[i+4096]=-log(-log((4095.+(i+.5)/4096.)/4096.));}
double start=cpu(),blockT=heat*edgeScale;for(int i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
int accepted=0,attempt=0;ll improves=0,turn=0,stuck=0,same=0,stamp=0;double now=start;while(true){
if((chains&15)==0||scanned-stamp>=250000){now=cpu();stamp=scanned;}if(now>=end)return;
double progress=(now-start)/(end-start);
 if(cpArm>=1&&!cpFired&&progress>=cpFire&&n>=7&&end-now>.60){
   cpFired=true;Plan cpQ,from=best;CutPriceBridge::Outcome log;
   bool won=CutPriceBridge::run(cpQ,from,std::min(end-.38,now+.120),log);
   if(won){cur=cpArm==1?cpQ:from;retain();reset();for(int jj=0;jj<=n;jj++)oldW[cur.a[jj]]=W[cur.a[jj]][cur.a[jj+1]];cpReserve=cpu()+.25;}
#ifdef CP_RESEARCH
   unsigned long long hh=1,hq=1;for(int jj=1;jj<=n;jj++){hh=(hh^from.a[jj])*1099511628211ULL;if(won)hq=(hq^cpQ.a[jj])*1099511628211ULL;}
   std::fprintf(stderr,"CPHOOK %.8f %d %d %d %d %lld %.8f %.12g %.12g %llu %llu\n",now,cpArm,log.attempted,log.valid,log.secondary,log.nodes,log.t,log.rootV,log.altV,hh,hq);
#endif
   now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
 static bool weave=false;
 if(!weave&&progress>.38&&n>=39&&end-now>.27){
   weave=true;Plan q;
   if(CycleWeir::run(q,best,0,min(end-.084,now+.164))&&q.value()>bestVal+1.e-13){
     cur=q;retain();reset();for(int j=0;j<=n;++j)oldW[cur.a[j]]=W[cur.a[j]][cur.a[j+1]];
   }
   now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
 static bool paired=false;
 if(!paired&&progress>.60&&n>=31&&end-now>.29){
    paired=true;Plan q;bool got=SeamBlocks::run(q,best,min(end-.14,now+.107));
#ifndef SEAM_BLOCKS_KEEP
    if(got&&q.value()>bestVal+1.e-13){
       cur=q;retain();++SeamBlocks::taken;reset();
       for(int k=0;k<=n;++k)oldW[cur.a[k]]=W[cur.a[k]][cur.a[k+1]];
    }
#endif
    now=cpu();if(now>=end)return;progress=(now-start)/(end-start);
 }
 Flux::capture(progress);if(Flux::rounds&&progress>=Flux::late){
Plan current=cur;double old=bestVal;Loom::run(end);Flux::final(end);cur=bestVal>old+1e-12?best:current;reset();
for(int i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];Flux::rounds=0;now=cpu();if(now>=end)return;
progress=(now-start)/(end-start);}Repair r{};r.pivot=pick(n+1);int tour=(ctrl&2)?pick(tourMax):3;
for(int j=0;j<tour;++j){int d=pick(n+1);auto w=[](int k){return W[cur.a[k]][cur.a[k+1]];};if(w(d)<w(r.pivot))r.pivot=d;
}++chains;int lo=n,hi=0;int depth=(ctrl&2)?dmin+pick(dband):4+pick(14);Move trail[64];
Ledger::Book book;copy_n(Ledger::quota,2,Ledger::balance);auto forbid=[&](int e){
int x=cur.a[e],y=cur.a[e+1];int* p=&W[x][y];book.mark(*p,-Ledger::S*(1+Ledger::now));};
double T=(ctrl&1)?blockT:edgeScale*(heat*(1.-progress)+.006*progress);Plan keep,origin=cur;
double orig=cur.value(),record=bestVal;double kbest=-1e100;int changed=0;Recourse::Pending reroute{};
Pend::Hold wait{},saved{};bool switched=false,armed=false,had=false,waiting=false,contains=false;
bool visited=false,pickedBackup=false;for(int k=0;k<depth;++k){r.beta=(k+1==depth)?0.:wide+uni()*(wPeak-wide);
r.temp=edgeScale*gumb*(1.-roll*progress)*uni();r.coeff=cur.g*invB;Ledger::now=k;r.prepare(wait,k+2<depth,k);r.scan();
if(k&&rescueMode&&trail[k-1].b==trail[k-1].c&&Ledger::balance[0]&&pick(100)<rescueProb){auto p=&trail[k-1];
if(rescueMode>1){cross<1>(r,p);cross<-1>(r,p);}else if(rng()&1)cross<1>(r,p);else cross<-1>(r,p);}
if(pick(100)<probChord&&((rng()&1)?cross<1>(r):cross<-1>(r)))++chordWins;if(k)Site::note(r.pivot,r.highest);
if(reroute.valid){using namespace Recourse;++offered;double continuation=reroute.paid+max(0.,r.highest);
bool back=continuation+margin*edgeScale<reroute.alt+Site::bonus(reroute.otherPivot);if(mode==2)back=back&&k<=2;
if(mode==3)back=back&&progress>.42;if(back){
++rewound;reroute.reverse(book);wait=saved;switched=had;armed=waiting;--k;visited=true;
r.move=reroute.other;r.next=reroute.otherPivot;r.highest=reroute.alt;r.second=-1.e100;++reroute.count;}
reroute.valid=false;}if(r.highest< -1e10)break;double before=cur.value();int oldSize=book.used;Ledger::now=k;
saved=wait;had=switched;waiting=armed;switched|=armed;Move q=r.move;trail[k]=q;q.eval();
forbid(q.a);forbid(q.b);forbid(q.d);if(q.b!=q.c)forbid(q.c);lo=min(lo,q.a);hi=max(hi,q.d);q.apply();++steps;
auto update=[&](int i){int& w=W[cur.a[i]][cur.a[i+1]];book.post(w);oldW[cur.a[i]]=w;};
update(q.a);update(q.d);update(q.a+q.d-q.c);if(q.b!=q.c)update(q.a+q.d-q.b);retain();r.pivot=r.next;
if((Pend::mode&1)&&k+1<depth)armed=wait.apply(q,r.pivot);double val=cur.value();Learn::sample(r.pivot,val);
if(val>kbest){keep=cur;kbest=val;changed=k+1;pickedBackup=visited;contains=switched;if(visited)++Recourse::won;}
if(Recourse::mode&&reroute.count<Recourse::maxBack&&r.highest-r.second<Recourse::spread*edgeScale&&k+1<depth){
double paid=(val-before)*price;if(paid<r.second-Recourse::trigger*edgeScale){
reroute.original=q;reroute.other=r.backup;reroute.base=oldSize;reroute.paid=paid;reroute.otherPivot=r.alternate;
reroute.alt=r.second-Recourse::faith*r.temp*3.;reroute.valid=true;}}
if((steps&63)==0||scanned-stamp>=250000){now=cpu();stamp=scanned;if(now>=end)break;}if(ctrl&4){
double residual=(val-orig)*price-min(0,W[cur.a[r.pivot]][cur.a[r.pivot+1]]);
if((Pend::mode&4)&&k+1<depth)residual+=wait.rebate();if(residual<-(cut*edgeScale+branchTax*T)&&!reroute.valid)break;}}
book.undo();if(Learn::count)Learn::finish(Learn::count>=depth);++attempt;
if(changed&&kbest>orig+T/price*logt[rng()&65535]){cur=keep;if(kbest!=orig){++accepted;turn+=changed;}else ++same;
if(bestVal>record){++improves;if(contains)++Pend::records;if(pickedBackup)++Recourse::descended;}}else{++stuck;
cur=origin;}if((ctrl&1)&&attempt>=cperiod){double target=goal*pow(1.-progress,coolPow)+targetEnd;
blockT=clamp(blockT*exp(speed*(target-double(accepted)/attempt)),.004*edgeScale,tmax*edgeScale);accepted=attempt=0;}
if((ctrl&8)&&now>=cpReserve&&cur.value()<bestVal-24.*T/price){cur=best;lo=0;hi=n;}if(hi>lo){if((hi-lo)*12>n)reset();
else rebuild(lo+1,hi);for(int i=lo;i<=hi;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];}Learn::sync();}}namespace Fray {
using namespace Flux;int task[N],bound[N],slack[N],first[N][N],ht[CAP*8];ll must[N],passes,states,arcs,trims;
Mask by[N];struct Pick{ll value;U hash;int parent,k;} choices[CAP*2];int cutoff(int t,const Mask& rest){int d=t-1;
for(;;){int b=first[t][d],unselected=0;for(int i=0;i<8;++i)unselected+=__builtin_popcountll(rest.a[i]&by[b].a[i]);
int count=t-1-(b-slack[b])+unselected;if(count==slack[b])return b;if(count<0||count>=d)return 0;d=count;}}
bool solve(double end,int cap,bool backwards,ll ceiling){++passes;Group* active=GA,*next=GB;
Group& root=active[0];root={};int rank[N],l[N],o[N],p[N],freq[N]={};for(int i=1;i<=n;++i){task[i]=i;
o[i]=backwards?V[i].p:V[i].o;p[i]=backwards?V[i].o:V[i].p;}sort(task+1,task+n+1,[&](int x,int y){
int z=o[x]*p[y]-o[y]*p[x];return z?z<0:x<y;});for(int i=0;i<=n;++i){cnt[i]=0;need[i]={};release[i]={};by[i]={};}
U total=0,seed0=479811351;ll low=Cbase;op[0]=0;for(int i=1;i<=n;++i){int x=task[i];rank[x]=i;
bound[i]=backwards?n+1-V[x].l:V[x].r;l[i]=backwards?n+1-V[x].r:V[x].l;
++freq[bound[i]];release[l[i]].set(i);by[bound[i]].set(i);if(!(i&31))root.pre[i/32]=total;
op[i]=(U(p[x])<<32)+o[x];low+=ll(int(total))*p[x];total+=op[i];seed0^=seed0<<13;seed0^=seed0>>7;seed0^=seed0<<17;
token[i]=seed0;root.rest.set(i);root.hash^=token[i];}for(int i=1;i<=n;++i){int x=task[i];must[i]=0;
for(int j=1;j<i;++j){int y=task[j];if(bound[i]<=l[j]||(backwards?anc[x][y]:desc[x][y]))
must[i]+=o[x]*p[y]-o[y]*p[x];}low+=must[i];const auto& prev=backwards?V[x].suc:V[x].pre;
if(prev.empty())root.ready.set(i);for(int y:prev){
int j=rank[y];if(!need[i].has(j)){need[i].set(j);succ[j][cnt[j]++]=i;}}freq[i]+=freq[i-1];slack[i]=i-freq[i];
for(int j=0;j<8;++j){release[i].a[j]|=release[i-1].a[j];by[i].a[j]|=by[i-1].a[j];}}if(low>ceiling)return false;
for(int t=n;t;--t)for(int d=0;d<=n;++d)first[t][d]=slack[t]<=d?t:first[t+1][d];
for(int j=0;j<=n/8;++j)for(int k=1;k<256;++k){int i=j*8+__builtin_ctz(k);table[j][k]=table[j][k&(k-1)]+(i<=n?op[i]:0);}
int count=1,sz=8;while(sz<8*cap)sz*=2;live[0].dc=low;for(int t=1;t<=n;++t){if(cpu()>=end)return false;
int num=0;ll worst=ceiling;memset(ht,0,sz*sizeof(int));auto prune=[&](){++trims;
nth_element(choices,choices+cap,choices+num,[](const Pick& a,const Pick& b){
return a.value==b.value?a.hash<b.hash:a.value<b.value;});worst=choices[cap].value;num=cap;memset(ht,0,sz*sizeof(int));
for(int j=0;j<num;++j){int u=choices[j].hash&(sz-1);while(ht[u])u=(u+1)&(sz-1);ht[u]=j+1;}};for(int g=0;g<count;++g){
if(!(g&63)&&cpu()>=end)return false;auto& z=active[g];int b=cutoff(t,z.rest);++states;for(int i=0;i<8;++i){
U mask=z.ready.a[i]&release[t].a[i]&by[b].a[i];while(mask){int k=i*64+__builtin_ctzll(mask);mask&=mask-1;++arcs;
U a=before(z,k);ll extra=ll(int(op[k]))*int(a>>32)-ll(int(a))*int(op[k]>>32)-must[k];
ll v=live[g].dc+extra;if(v>worst)continue;U hash=z.hash^token[k];int u=hash&(sz-1);while(ht[u]){
auto& old=choices[ht[u]-1];if(old.hash==hash){Mask x=z.rest,y=active[old.parent].rest;x.del(k);y.del(old.k);
if(!memcmp(&x,&y,sizeof x))break;}u=(u+1)&(sz-1);}if(!ht[u]){ht[u]=++num;choices[num-1]={v,hash,g,k};}
else if(v<choices[ht[u]-1].value)choices[ht[u]-1]={v,hash,g,k};if(num==cap*2)prune();}}}if(!num)return false;
if(num>cap)prune();count=num;for(int j=0;j<num;++j){auto u=choices[j];int k=u.k;
links[t][j]=(u.parent<<9)|k;live[j].dc=u.value;
auto& y=next[j];y=active[u.parent];y.hash=u.hash;y.rest.del(k);y.ready.del(k);for(int d=0;d<cnt[k];++d){
int v=succ[k][d];if(!y.rest.intersects(need[v]))y.ready.set(v);}for(int d=(k>>5)+1;d<=n/32;++d)y.pre[d]-=op[k];}
swap(active,next);}Plan q=cur;for(int i=n,h=0;i;--i){int z=links[i][h];q.a[backwards?n+1-i:i]=task[z&511];h=z>>9;}
q.assess();if(q.c!=live[0].dc||q.c>ceiling)return false;bool seen[N]={};for(int i=1;i<=n;++i){
int x=q.a[i];if(!x||x>n||seen[x]||V[x].l>i||V[x].r<i)return false;for(int y:V[x].pre)if(!seen[y])return false;
seen[x]=true;}cur=q;retain();return true;}void find(double end){for(int cap:{128,1024,4096})for(int r=0;r<2;++r){
if(feasible||cpu()>=end)return;solve(end,cap,r,cap==128?cheap.c:B);}}}namespace Peel {using namespace Flux;
bool pilot(const vector<int>& p,int*before,int*after,double end,Plan&res){constexpr int Q=11;
int n0=p.size(),q=0,l[Q]={},a[Q][N],o[Q][N]={},band[N]={},slot[N]={},need0[N][Q]={};U weight[Q],prod=1;{
using namespace Cup;for(int i=1;i<=n0;i++){owner[i]=nxt[i]=degree[i]=0;
for(int j=i+1;j<=n0;j++)if(desc[cheap.a[p[i-1]]][cheap.a[p[j-1]]])target[i][degree[i]++]=j;}
for(int i=n0;i;--i)++stamp,augment(i);for(int i=1;i<=n0;i++)if(owner[i])nxt[owner[i]]=i;
for(int i=1;i<=n0;i++)if(!owner[i]){if(q==Q)return false;for(int j=i;j;j=nxt[j]){int y=cheap.a[p[j-1]];
o[q][l[q]+1]=o[q][l[q]]+V[y].o;a[q][l[q]++]=y;}q++;}}int first[N]={},low[N],high[N];for(int k=0;k<n0;k++){
if(k)band[k]=band[k-1]+(p[k]!=p[k-1]+1);if(k&&band[k]!=band[k-1])first[band[k]]=k;slot[band[k]]=k;
int x=cheap.a[p[k]];low[x]=0;high[x]=n0-1;while(low[x]<n0&&!cand[low[x]].has(x))low[x]++;
while(high[x]>=0&&!cand[high[x]].has(x))high[x]--;}if(q<2)return false;int m=band[n0-1],D=0,off[Q][Q];
for(int i=0;i<q;i++){weight[i]=prod;if(prod>(~U(0))/(l[i]+1))return false;prod*=l[i]+1;
for(int j=0;j<i;j++)off[i][j]=D,D+=(l[i]+1)*(l[j]+1);
for(int k:p)for(int y=0;y<l[i];y++)if(anc[cheap.a[k]][a[i][y]])need0[cheap.a[k]][i]=y+1;}const ll INF=1LL<<60;
if(ll(D)*(m+1)>1300000||m>12||ll(n0+1)*D>4500000)return false;int base[Q],span=0;
for(int i=0;i<q;i++)base[i]=span,span+=l[i]+1;vector<ll>d((m+1)*D),f((m+1)*D),cost(m*span*q),mu(cost.size());
ll tilt[N]={};auto pos=[&](int b,int i,int s,int j){return ((b*span+base[i]+s)*q+j);};
auto step=[&](int k,int i,int s,int j,int t){int y=a[i][s];auto&x=V[y];
bool fail=need0[y][j]>t||max({s+t,low[y],first[band[k]]})>min({s+t+n0-l[i]-l[j],high[y],k});
return 4000000000LL*fail+ll(o[i][s]+before[k]+(q-1)*o[j][t])*x.p+ll(after[k])*x.o;};for(int b=0;b<m;b++){
int v=slot[b];int gp=after[v]-after[v+1],go=before[v+1]-before[v];for(int i=0;i<q;i++){ll x=0;for(int z=1;z<=l[i];z++){
auto& u=V[a[i][z-1]];x+=ll(gp)*u.o-ll(go)*u.p;for(int j=0;j<q;j++)if(i!=j)cost[pos(b,i,z,j)]=-x;}}}int rounds=m?20:0;
for(int it=0;it<=rounds;it++){fill(d.begin(),d.end(),INF);fill(f.begin(),f.end(),INF);fill(mu.begin(),mu.end(),INF);
for(int i=1;i<q;i++)for(int j=0;j<i;j++){int w=l[j]+1,h=off[i][j];d[h+D*m+l[i]*w+l[j]]=f[h]=0;
for(int b=m;b>=0;b--)for(int s=l[i];s>=0;s--)for(int t=l[j];t>=0;t--){int r=h+D*b+s*w+t,k=slot[b];ll&v=d[r];
if(b<m)v=d[r+D]+cost[pos(b,i,s,j)]+cost[pos(b,j,t,i)];if(s<l[i])v=min(v,d[r+w]+step(k,i,s,j,t));
if(t<l[j])v=min(v,d[r+1]+step(k,j,t,i,s));}
if(it<rounds)for(int b=0;b<m;b++)for(int s=0;s<=l[i];s++)for(int t=0;t<=l[j];t++){
int r=h+D*b+s*w+t,k=slot[b],u=pos(b,i,s,j),v=pos(b,j,t,i);if(s<l[i])f[r+w]=min(f[r+w],f[r]+step(k,i,s,j,t));
if(t<l[j])f[r+1]=min(f[r+1],f[r]+step(k,j,t,i,s));ll z=f[r]+cost[u]+cost[v];f[r+D]=min(f[r+D],z);z+=d[r+D]-d[h];
mu[u]=min(mu[u],z);mu[v]=min(mu[v],z);}if(cpu()>=end)return false;}for(int b=m-1;b>=0;b--){int lim=slot[b]+1;
vector<ll> u(span),pref((q+1)*(lim+1),INF),suf(pref);for(int i=0;i<q;i++)for(int s=0;s<=l[i];s++){
for(int j=0;j<q;j++)if(j!=i)u[base[i]+s]-=cost[pos(b,i,s,j)];}int W=lim+1;pref[0]=suf[q*W]=0;
for(int k=0;k<q;k++)for(int y=0;y<=lim;y++){int a=k*W+y,z=(q-k)*W+y;if(pref[a]!=INF)for(int s=0;s<=min(l[k],lim-y);s++)
pref[a+W+s]=min(pref[a+W+s],pref[a]+u[base[k]+s]);if(suf[z]!=INF)for(int s=0;s<=min(l[q-1-k],lim-y);s++)
suf[z-W+s]=min(suf[z-W+s],suf[z]+u[base[q-1-k]+s]);}tilt[b]=tilt[b+1]+pref[q*W+lim];if(it==rounds)continue;
for(int i=0;i<q;i++)for(int s=0;s<=l[i];s++){ll h=INF;
for(int v=0;v+s<=lim;v++)if(pref[i*W+v]!=INF&&suf[(i+1)*W+lim-s-v]!=INF)
h=min(h,pref[i*W+v]+suf[(i+1)*W+lim-s-v]);if(h==INF)continue;ll avg=h+u[base[i]+s]-pref[q*W+lim];
for(int j=0;j<q;j++)if(i!=j)avg+=mu[pos(b,i,s,j)];for(int j=0;j<q;j++)if(i!=j){
int k=pos(b,i,s,j);ll z=(avg/q-mu[k])/(m+1);cost[k]+=z;if(abs(cost[k])>(1LL<<45))return false;}}}}
vector<ll>().swap(f);vector<ll>().swap(d);vector<ll>cal((n0+1)*D);for(int i=1;i<q;i++)for(int j=0;j<i;j++){
int w=l[j]+1,h=off[i][j];for(int k=n0-1;k>=0;k--){int b=band[k],hole=slot[b]==k&&b<m;
for(int s=l[i];s>=0;s--)for(int t=l[j];t>=0;t--){int r=h+D*k+s*w+t;auto get=[&](int x,int y){
return cal[D*(k+1)+h+x*w+y]+(hole?cost[pos(b,i,x,j)]+cost[pos(b,j,y,i)]:0LL);};ll z=get(s,t);
if(k==s+t+n0-l[i]-l[j])z+=4000000000000LL;
if(s<l[i]&&cand[k].has(a[i][s])&&need0[a[i][s]][j]<=t)z=min(z,get(s+1,t)+step(k,i,s,j,t));
if(t<l[j]&&cand[k].has(a[j][t])&&need0[a[j][t]][i]<=s)z=min(z,get(s,t+1)+step(k,j,t,i,s));cal[r]=z;}}
if(cpu()>=end)return false;}struct Item{ll paid;U key;int last,parent;};vector<Item> row={{0,0,0,-1}};
int ht=min(n0+2,19);vector<int>index(1<<ht);vector<pair<ll,int>> heap={{0,0}};int num=0;while(!heap.empty()){
pop_heap(heap.begin(),heap.end());auto [f,g]=heap.back();heap.pop_back();if(row[g].last<0)continue;
row[g].last=~row[g].last;if(!(++num&255)&&cpu()>=end)return false;Item cur=row[g];int x[Q],k=0,mass=0;
for(int i=0;i<q;i++)x[i]=cur.key/weight[i]%(l[i]+1),k+=x[i],mass+=o[i][x[i]];if(k==n0){res=cheap;
while(k)res.a[p[--k]]=~row[g].last,g=row[g].parent;return true;}for(int i=0;i<q;i++)if(x[i]<l[i]){
int y=a[i][x[i]];if(!cand[k].has(y))continue;bool ok=true;for(int j=0;j<q;j++)if(x[j]<need0[y][j])ok=false;
if(!ok)continue;U key=cur.key+weight[i];int h=(key*0xd15503cb18acdeb7ULL)>>(64-ht);
while(index[h]&&row[index[h]].key!=key)h=(h+1)&((1<<ht)-1);
ll fee=cur.paid+ll(mass+before[k])*V[y].p+ll(after[k])*V[y].o;if(!index[h]){if(row.size()>=200000){return false;}
index[h]=row.size();row.push_back({1LL<<60,key,0,0});}int id=index[h];auto&u=row[id];if(u.last<0||u.paid<=fee)continue;
u={fee,key,y,g};int z0=k+1==n0?m:band[k+1],h0=D*(k+1);ll key0=fee*(q-1)+tilt[z0];++x[i];
for(int z=1;z<q;z++)for(int j=0;j<z;j++)key0+=cal[h0+off[z][j]+x[z]*(l[j]+1)+x[j]];--x[i];
if(heap.size()>=450000)return false;heap.emplace_back(-key0,id);push_heap(heap.begin(),heap.end());}}return false;}
ll states,arcs;int parts,done;bool leaf(const vector<int>& p,double end){int m=p.size();if(m<=1)return true;
int rank[N],before[N],after[N],lo[N],hi[N];Mask all;for(int i=1;i<=n;++i)rank[cheap.a[i]]=i;
for(int i:p)all.set(cheap.a[i]);U hash=0,random=37499816439ULL;for(int j=0;j<m;++j){
int x=cheap.a[p[j]],l=V[x].l,r=V[x].r;need[x]={};
for(int y:V[x].pre)if(all.has(y))need[x].set(y);else l=max(l,rank[y]+1);
for(int y:V[x].suc)if(!all.has(y))r=min(r,rank[y]-1);
lo[x]=l;hi[x]=r;for(int t=0;t<m;++t)if(l<=p[t]&&p[t]<=r)cand[t].set(x);
random^=random<<13;random^=random>>7;random^=random<<17;token[x]=random;hash^=random;}int o=0,w=0;
for(int i=1;i<=n;++i)if(!all.has(cheap.a[i]))w+=V[cheap.a[i]].p;for(int i=1,t=0;i<=n;++i){int x=cheap.a[i];
if(all.has(x)){before[t]=o;after[t++]=w;}else o+=V[x].o,w-=V[x].p;}Plan q;if(pilot(p,before,after,end,q))goto publish;{
Mask dom[N]={};for(int z:p){int y=cheap.a[z];for(int h:p){int x=cheap.a[h];
if(y==x||hi[x]>hi[y]||anc[x][y]||anc[y][x])continue;bool ok=true;
for(int a:V[y].suc)if(all.has(a)&&!desc[x][a]&&lo[a]<=hi[x]){ok=false;break;}if(!ok)continue;
int a=V[y].o-V[x].o,b=V[x].p-V[y].p;ll d=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;if(a<0||b<0){if(d<=0||m>96)continue;
for(int t=1;t<=n&&d>=0;++t)if(t!=x&&t!=y){int bottom=all.has(t)?lo[t]:rank[t],top=all.has(t)?hi[t]:rank[t];
if(top>max(lo[x],lo[y])&&bottom<hi[x])
d+=min(0LL,ll(a)*V[t].p+ll(b)*V[t].o);}}if(d>0||(d==0&&x<y))dom[y].set(x);}if(cpu()>=end)return false;}
struct State{Mask rest;U h;int head;ll val;};vector<State> a,b;vector<unsigned> trace;
static int tab[1<<17];int start[N];a.assign(1,State{all,hash,0,0});trace.clear();for(int t=0;t<m;++t){
start[t]=trace.size();if(start[t]>12000000)return false;memset(tab,0,sizeof tab);b.clear();
for(int j=0;j<(int)a.size();++j){if(!(++states&63)&&cpu()>=end)return false;auto& u=a[j];Mask ready;
for(int z=0;z<8;++z){U f=u.rest.a[z]&cand[t].a[z];while(f){int y=z*64+__builtin_ctzll(f);f&=f-1;
if(!u.rest.intersects(need[y]))ready.set(y);}}for(int z=0;z<8;++z){U f=ready.a[z];while(f){
int y=z*64+__builtin_ctzll(f);f&=f-1;if(ready.intersects(dom[y]))continue;++arcs;
ll value=u.val+ll(u.head+before[t])*V[y].p+ll(after[t])*V[y].o;Mask rest=u.rest;rest.del(y);U h=u.h^token[y];
int id=h&131071;while(tab[id]){auto& v=b[tab[id]-1];if(h==v.h&&!memcmp(&v.rest,&rest,sizeof rest))break;
id=(id+1)&131071;}if(!tab[id]){if(b.size()==65536)return false;b.push_back({rest,h,u.head+V[y].o,1LL<<61});
tab[id]=b.size();trace.push_back(0);}int k=tab[id]-1;if(value<b[k].val)b[k].val=value,trace[start[t]+k]=(j<<9)|y;}}}
if(b.empty())return false;a.swap(b);}q=cheap;
for(int i=m-1,k=0;i>=0;--i){unsigned h=trace[start[i]+k];q.a[p[i]]=h&511;k=h>>9;}}publish:
q.assess();int seen[N]={};for(int i=1;i<=n;++i){int x=q.a[i];if(x<1||x>n||seen[x]||V[x].l>i||V[x].r<i)return false;
for(int y:V[x].pre)if(!seen[y])return false;seen[x]=1;}if(q.c<cheap.c){cur=q;retain();}return true;}
void run(double end){vector<vector<int>> pending(1);for(int i=1;i<=n;++i)pending[0].push_back(i);
while(!pending.empty()&&cpu()<end){auto p=move(pending.back());pending.pop_back();int m=p.size(),a=0,b=0,best=0;
for(int i=0;i<m;++i){int lo=n,hi=0;for(int j=i;j<m;++j){auto& v=V[cheap.a[p[j]]];lo=min(lo,v.l);hi=max(hi,v.r);
if(i&&lo<=p[i-1])break;if(j+1<m&&hi>=p[j+1])continue;int d=min(j+1-i,m-j-1+i);if(d>best)best=d,a=i,b=j+1;}}if(best){
pending.emplace_back(p.begin()+a,p.begin()+b);p.erase(p.begin()+a,p.begin()+b);pending.push_back(move(p));}else{
++parts;for(int j=0;j<m;++j)cand[j]={};done+=leaf(p,end);}}}}namespace Trim {int dropped=0;bool extra(int x,int y){
return V[x].r<V[y].l||(desc[x]&anc[y]).any();}void run(){for(int x=1;x<=n;++x){
dropped+=erase_if(V[x].suc,[&](int y){return extra(x,y);});erase_if(V[x].pre,[&](int y){return extra(y,x);});}}}
namespace SP {
struct Block{int O,P;vector<int> v;};
int para,seri,recursed;
bool before(const Block&a,const Block&b){return ll(a.P)*b.O>ll(b.P)*a.O;}
vector<vector<int>> components(bitset<N> rest,bool compar){
 vector<vector<int>> z;
 while(rest.any()){
  size_t x=rest._Find_first();rest.reset(x);z.emplace_back(1,x);auto& v=z.back();
  for(size_t i=0;i<v.size();++i){
   int u=v[i];auto mask=anc[u]|desc[u];mask=(compar?mask:~mask)&rest;rest^=mask;
   for(size_t y=mask._Find_first();y<N;y=mask._Find_next(y))v.push_back(y);
  }
 }
 return z;
}
bool solve(const vector<int>& jobs,vector<Block>& out,double end){
 if(cpu()>=end)return false;
 ++recursed;if(jobs.size()==1){int x=jobs[0];out.push_back({V[x].o,V[x].p,{x}});return true;}
 bitset<N> mask;for(int x:jobs)mask.set(x);
 auto z=components(mask,true);bool parallel=z.size()>1;
 if(!parallel){
  z=components(mask,false);if(z.size()==1)return false;
  sort(z.begin(),z.end(),[](const vector<int>&a,const vector<int>&b){return desc[a.front()][b.front()];});++seri;
 }else ++para;
 for(const auto& v:z){
  vector<Block> p;if(!solve(v,p,end))return false;
  for(auto& j:p){
    out.push_back(move(j));
    while(!parallel&&out.size()>=2&&before(out.back(),out[out.size()-2])){
      Block b=move(out.back());out.pop_back();auto& a=out.back();
      a.O+=b.O;a.P+=b.P;a.v.insert(a.v.end(),b.v.begin(),b.v.end());
    }
  }
 }
 if(parallel)stable_sort(out.begin(),out.end(),before);
 return true;
}
bool make(Plan& q,double end){
 for(int x=1;x<=n;++x)if(V[x].l>1+(int)anc[x].count()||V[x].r<n-(int)desc[x].count())return false;
 vector<int> z(n);iota(z.begin(),z.end(),1);vector<Block> blocks;
 if(!solve(z,blocks,end))return false;
 int p=0,at[N]={};for(const auto& b:blocks)for(int x:b.v){at[x]=++p;q.a[p]=x;}
 if(p!=n)return false;
 for(int x=1;x<=n;++x){if(at[x]<V[x].l||at[x]>V[x].r)return false;for(int y:V[x].suc)if(at[x]>=at[y])return false;}
 q.assess();return true;
}
void seed(){if(n<20)return;Plan z;if(make(z,cpu()+.014)&&z.c<=B){cur=z;retain();}}
}

int main(){
#ifdef CP_RESEARCH
 if(const char*v=std::getenv("CP_RNG"))seed=std::strtoull(v,nullptr,10);
#endif
 read();cheap.c=1LL<<62;construct(0.);if(n>1){for(int i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);
for(int i=0;i<8&&(!feasible||i<2);++i)construct(uni()*.25);if(!feasible)SP::seed();if(!feasible){Density::compute();construct(0.,true);
if(!feasible){cur=cheap;tiled(LIMIT*.8);}if(!feasible)Frame::rescue(LIMIT*.81);if(!feasible)Peel::run(LIMIT*.26);
if(!feasible)Fray::find(LIMIT*.68);}cur=cheap;reset();if(!feasible)anneal(cpu(),LIMIT,true);
if(feasible&&cpu()+.002<LIMIT){Trim::run();cur=best;reset();lists(Q+n*85000.);double fr=.09;
initSpan();double now=cpu();anneal(now,now+(LIMIT-now)*fr,false);chained(LIMIT);}}auto& res=feasible?best:cheap;
#ifdef TRACE_CWEIR
fprintf(stderr,"SEAM_BLOCKS start %d raw %lld links %lld finish %d wins %d adoption %d twoBad %d loan %d size %d moved %d gain %.9f time %.8f\n",
 SeamBlocks::polls,SeamBlocks::tried,SeamBlocks::links,SeamBlocks::finished,SeamBlocks::winners,SeamBlocks::taken,
 SeamBlocks::proofPairs,SeamBlocks::overPair,SeamBlocks::peak,SeamBlocks::moved,SeamBlocks::gain,SeamBlocks::paid);
fprintf(stderr,"WEIR flows %d nonempty %d paths %d cycle %d newSet %d paidSet %d win %d completed %d arcs %d gain %.8f paid %.8f\n",CycleWeir::calls,CycleWeir::readiness,CycleWeir::expanded,CycleWeir::cycles,CycleWeir::newSets,CycleWeir::tried,CycleWeir::adopted,PairIsland::finished,PairIsland::trans,CycleWeir::peak,CycleWeir::paid);
#endif

for(int i=1;i<=n;++i)printf("%d%c",res.a[i]," \n"[i==n]);}
