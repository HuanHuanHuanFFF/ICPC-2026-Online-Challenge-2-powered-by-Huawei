// Safe true-fee lower from shared Smith inversion terms, exact cardinal
// rank rows, and one exclusive slot assignment. The dual movement is
// heuristic; EVERY completed lower is valid independently of convergence.
#pragma once
#include "HallSchedule.hpp"
#include <bit>
#include <climits>
namespace cutprice {
class SplitFeeRank{
 public:
 using Bound=CalendarGeometry::Bound;
 using Table=std::vector<std::vector<L>>;
 static constexpr L INF=1LL<<60;
 const CalendarGeometry&g;const Graph&d;int n,D,costUnit;
 L smith;
 std::vector<L>gap;
 std::vector<unsigned char>cheap;
 explicit SplitFeeRank(const CalendarGeometry&c,int unit=1):g(c),d(g.d),n(d.n),D(n+1),costUnit(unit),smith(unit*d.C0),gap(D*D),cheap(D*D){
  if(costUnit<1||costUnit>4)throw std::invalid_argument("unsupported true fee unit");
  for(int x=1;x<=n;x++)for(int y=x+1;y<=n;y++){
   L a=L(d.O[x])*d.P[y],b=L(d.O[y])*d.P[x],w=std::abs(a-b);
   gap[x*D+y]=gap[y*D+x]=costUnit*w;cheap[x*D+y]=a<=b;cheap[y*D+x]=a>b;smith+=costUnit*std::min(a,b);
  }
 }
 struct Opts{int scale=16,rounds=9;bool dagTolls=false;std::function<bool()>stop;};
 struct Stats{int rounds=0,adjust=0,ready=0,forced=0,exact=0,zero=0,dualReuse=0,lag=0;
  L edges=0,rankSlots=0,visits=0,costDrop=0;bool stopped=false;};
 struct Witness{std::vector<std::bitset<N>>before;int against=0,inconsistent=0;L weight=0;};
 struct Assignment{bool complete=false,has=false;L val=0;std::vector<int>p;std::vector<L>u,v;};
 struct Rates{int scale=16;std::vector<int>theta;std::vector<L>lag,shift;};
 struct Result{
  bool date=false,complete=false,has=false,certified=false,exact=false;
  L scale=16,first=0,lower=0;Stats w;Rates rates;
  Assignment a;Table table;Witness claim;Eval real;
 };
 struct Fenwick{
  std::vector<int>cnt;std::vector<L>sum;int n;
  explicit Fenwick(int N):cnt(N+1),sum(N+1),n(N){}
  void put(int i,int q,L z){for(++i;i<=n;i+=i&-i){cnt[i]+=q;sum[i]+=z*q;}}
  L cheapest(int need,const std::vector<L>&value)const{
   if(need<=0)return 0;L price=0;unsigned a=0;
   for(unsigned bit=std::bit_floor(unsigned(n));bit;bit>>=1){
    unsigned b=a+bit;if(b<=(unsigned)n&&cnt[b]<need){a=b;need-=cnt[b];price+=sum[b];}
   }
   if(a>=value.size())throw std::logic_error("rank cardinal Fenwick exhausted uncertainty");
   return price+L(need)*value[a];
  }
 };
 Rates half(int scale)const{
  if(scale<1||scale>1000)throw std::invalid_argument("invalid exact split scale");
  return {scale,std::vector<int>(D*D,scale/2),std::vector<L>(d.arcs.size(),0)};
 }
 int share(const Rates&a,int x,int y)const{
  return x<y?a.theta[x*D+y]:a.scale-a.theta[y*D+x];
 }
 std::pair<L,L> rowPair(const Rates&a,int x,int y)const{
  L pay=L(share(a,x,y))*gap[x*D+y];
  if(!a.shift.empty())pay+=x<y?a.shift[x*D+y]:-a.shift[y*D+x];
  return cheap[x*D+y]?std::pair{pay,L(0)}:std::pair{L(0),pay};
 }
 std::vector<L> toll(const Rates&a,L&constant)const{
  std::vector<L>u(D);constant=0;
  for(int e=0;e<int(d.arcs.size());e++)if(a.lag[e]){
   auto[x,y]=d.arcs[e];u[x]+=a.lag[e];u[y]-=a.lag[e];constant+=a.lag[e];
  }
  return u;
 }
 Table table(const HallSchedule::Dates&w,const Rates&a,Stats&log,const std::function<bool()>&stop={})const{
  Table q(D,std::vector<L>(n,INF));L c;auto mu=toll(a,c);
  std::vector<int>fixed(n);for(int x=1;x<=n;x++)if(w.l[x]==w.h[x])fixed[w.l[x]]=x;
  for(int x=1;x<=n;x++){
   if(stop&&stop()){log.stopped=true;return q;}
   const int low=w.l[x],high=w.h[x];
   std::vector<std::pair<L,int>>by;std::vector<L>delta(D);std::vector<int>hook(D);
   std::vector<std::vector<std::pair<int,int>>>event(n+1);
   int pre=0,live=0;L bias=0;
   auto add=[&](int t,int status,int y){if(0<=t&&t<n)event[t].emplace_back(status,y);};
   for(int y=1;y<=n;y++)if(x!=y){
    auto[b,f]=rowPair(a,x,y);delta[y]=b-f;
    if(g.dist[y*D+x]>=0){++pre;bias+=b;}
    else if(g.dist[x*D+y]>=0){bias+=f;}
    else{
     bias+=f;by.emplace_back(b-f,y);
     int l=w.l[y],h=w.h[y];
     if(l+1<h){add(l+1,0,y);add(h,1,y);}
     else add(h,2,y); // direct after→before; singleton rank itself is unavailable
    }
   }
   std::sort(by.begin(),by.end());std::vector<L>drift;
   drift.reserve(by.size());
   for(int k=0;k<int(by.size());k++){hook[by[k].second]=k;drift.push_back(by[k].first);}
   Fenwick active(by.size());
   for(int t=0;t<n;t++){
    for(auto[s,y]:event[t]){
     int i=hook[y];
     if(s==0){++live;active.put(i,+1,delta[y]);}
     else{
      if(s==1){--live;active.put(i,-1,delta[y]);}
      ++pre;bias+=delta[y];
     }
    }
    if(t<low||t>high)continue;
    // If another singleton must take t, x cannot select it.
    if(fixed[t]&&fixed[t]!=x)continue;
    int count=t-pre;if(count<0||count>live)continue;
    q[x][t]=bias+active.cheapest(count,drift)+mu[x]*t;++log.rankSlots;
   }
  }
  return q;
 }
 Witness witnesses(const HallSchedule::Dates&w,const Rates&a,const Table&M,const Assignment&q)const{
  Witness t;t.before.resize(D);std::vector<int>at(D);L constant;auto mu=toll(a,constant);
  for(int j=0;j<n;j++)at[q.p[j]]=j;
  for(int x=1;x<=n;x++){
   int k=at[x],needed=k;L base=0;std::vector<std::pair<L,int>>free;
   for(int y=1;y<=n;y++)if(x!=y){
    auto[b,f]=rowPair(a,x,y);
    bool prev=g.dist[y*D+x]>=0||(g.dist[x*D+y]<0&&w.h[y]<=k);
    bool next=g.dist[x*D+y]>=0||(g.dist[y*D+x]<0&&w.l[y]>=k);
    if(prev&&next)throw std::logic_error("rank cardinal witness accepted fixed collision");
    if(prev){t.before[x].set(y);--needed;base+=b;}
    else{base+=f;if(!next)free.emplace_back(b-f,y);}
   }
   std::sort(free.begin(),free.end());
   if(needed<0||needed>int(free.size()))throw std::logic_error("rank cardinal witness is empty");
   for(int i=0;i<needed;i++){t.before[x].set(free[i].second);base+=free[i].first;}
   if(base+mu[x]*k!=M[x][k])throw std::logic_error("fenwick vs independent row witness mismatch");
  }
  for(int x=1;x<=n;x++)for(int y=x+1;y<=n;y++){
   if(t.before[x][y]==t.before[y][x]){++t.inconsistent;t.weight+=gap[x*D+y];}
   if(t.before[x][y]!=(at[y]<at[x])||t.before[y][x]!=(at[x]<at[y]))++t.against;
  }
  return t;
 }
 Assignment solveTable(const Table&M,const Assignment*old,Stats&log,const std::function<bool()>&stop={})const{
  Assignment out;out.u.assign(D,0);out.v.assign(D,0);if(old&&old->v.size()==size_t(D))out.v=old->v;
  auto&u=out.u;auto&v=out.v;std::vector<int>mt(D),prev(D);std::vector<bool>have(D);
  for(int x=1;x<=n;x++){
   u[x]=INF;for(int j=1;j<=n;j++)if(M[x][j-1]!=INF)u[x]=std::min(u[x],M[x][j-1]-v[j]);
   if(u[x]==INF){out.complete=true;return out;}
  }
  if(old&&old->p.size()==size_t(n))for(int j=1;j<=n;j++){
   int x=old->p[j-1];if(M[x][j-1]!=INF&&M[x][j-1]==u[x]+v[j]){mt[j]=x;have[x]=true;++log.dualReuse;}
  }
  for(int i=0;i<n;i++){
   int x=g.order[i];if(have[x])continue;
   if(stop&&stop()){log.stopped=true;return out;}
   mt[0]=x;std::vector<L>cost(D,INF);std::vector<bool>used(D);int j0=0,j1=0;
   do{
    used[j0]=true;int y=mt[j0];L a=INF;
    for(int j=1;j<=n;j++)if(!used[j]){
     if(M[y][j-1]!=INF){
      L z=M[y][j-1]-u[y]-v[j];if(z<cost[j]){cost[j]=z;prev[j]=j0;}
     }
     if(cost[j]<a){a=cost[j];j1=j;}++log.visits;
    }
    if(a==INF){out.complete=true;return out;}if(a<0)throw std::logic_error("split fee lost assignment dual feasibility");
    for(int j=0;j<=n;j++)if(used[j]){u[mt[j]]+=a;if(j)v[j]-=a;}else if(cost[j]!=INF)cost[j]-=a;
    j0=j1;
    if((log.visits&8191)<n&&stop&&stop()){log.stopped=true;return out;}
   }while(mt[j0]);
   do{int z=prev[j0];mt[j0]=mt[z];j0=z;}while(j0);
  }
  out.complete=out.has=true;out.p.resize(n);L dual=0;
  for(int j=1;j<=n;j++){
   int x=mt[j];if(!x||M[x][j-1]==INF||M[x][j-1]!=u[x]+v[j])throw std::logic_error("split fee has no primal-dual equality");
   out.p[j-1]=x;out.val+=M[x][j-1];dual+=u[j]+v[j];
  }
  if(dual!=out.val)throw std::logic_error("split rank cost not equal its dual");
  return out;
 }
 Result solve(const std::vector<Bound>&fix,const Opts&o,const Rates*start=nullptr)const{
  auto w=HallSchedule(g).dates(fix);Result r;
  if(!w.ok||!g.contains(fix)){r.complete=true;return r;}
  r.date=true;r.scale=o.scale*costUnit;auto stop=[&](){if(o.stop&&o.stop()){r.w.stopped=true;return true;}return false;};
  Rates price=start?*start:half(o.scale);if(price.scale!=o.scale||price.theta.size()!=size_t(D*D)||price.lag.size()!=d.arcs.size()||(!price.shift.empty()&&price.shift.size()!=size_t(D*D)))
   throw std::invalid_argument("fee split portfolio dimensions");
  for(int x=1;x<=n;x++)for(int y=x+1;y<=n;y++)if(price.theta[x*D+y]<0||price.theta[x*D+y]>price.scale)
   throw std::invalid_argument("not a true nonnegative pair division");
  for(L x:price.lag)if(x<0||x>1000000000000LL)throw std::invalid_argument("precedence lower toll outside exact range");
  if(!price.shift.empty())for(L x:price.shift)if(std::abs(x)>100000000000LL)throw std::invalid_argument("fee shift beyond safe experimental range");
  Assignment old;
  for(int t=0;t<o.rounds&&!stop();t++){
   auto cost=table(w,price,r.w,o.stop);if(r.w.stopped)break;
   auto a=solveTable(cost,&old,r.w,o.stop);if(!a.complete)break;
   if(!a.has){r.complete=true;break;}
   auto q=witnesses(w,price,cost,a);auto e=assess(d,a.p);L add;toll(price,add);
   L lower=L(o.scale)*smith+a.val+add;
   if(!r.has)r.first=lower;
   ++r.w.rounds;
   if(!q.inconsistent){
    if(q.against||e.bade||e.badw)throw std::logic_error("pair coherence did not produce a valid precedence tournament");
    if(lower>e.C*r.scale)throw std::logic_error("coherent witness lower exceeded its fee");
   }
   bool exact=!e.badw&&!e.bade&&e.C*r.scale==lower;
   if(!r.has||lower>r.lower||(exact&&!r.exact)||(lower==r.lower&&q.inconsistent<r.claim.inconsistent)){
    r.has=true;r.lower=lower;r.rates=price;r.a=a;r.table=std::move(cost);r.claim=q;r.real=e;
   }
   r.exact=exact||r.exact;r.certified|=lower>r.scale*d.B;
   if(exact||r.certified){r.complete=true;break;}
   int changes=0;int step=std::max(1,o.scale/(2+t));
   for(int x=1;x<=n;x++)for(int y=x+1;y<=n;y++)if(gap[x*D+y]){
    bool a0=cheap[x*D+y]?q.before[x][y]:!q.before[x][y];
    bool b0=cheap[x*D+y]?!q.before[y][x]:q.before[y][x];
    int&z=price.theta[x*D+y];int v=std::clamp(z+(int(a0)-int(b0))*step,0,o.scale);changes+=z!=v;z=v;
   }
   if(o.dagTolls){
    std::vector<int>at(D);for(int i=0;i<n;i++)at[a.p[i]]=i;
    for(int j=0;j<int(d.arcs.size());j++){
     const auto[x,y]=d.arcs[j];L &b=price.lag[j];L z=std::clamp(b+1000000LL*step*(at[x]+1-at[y]),0LL,1000000000000LL);
     changes+=b!=z;r.w.lag+=b!=z;b=z;
    }
   }
   r.w.adjust+=changes;if(!changes){r.complete=true;break;}
   old=std::move(a);
  }
  if(!r.w.stopped&&r.w.rounds==o.rounds)r.complete=true;
  return r;
 }
 L rankLower(const Result&r,int x,int k)const{
  if(!r.has||x<1||x>n||k<0||k>=n||r.table[x][k]==INF)return INF;
  L z=r.table[x][k]-r.a.u[x]-r.a.v[k+1];if(z<0)throw std::logic_error("bad reduced triangular fee");
  return r.lower+z;
 }
};
} // namespace cutprice
