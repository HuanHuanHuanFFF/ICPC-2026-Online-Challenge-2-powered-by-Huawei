// Compress a costly mandatory Smith inversion around ALL of its true
// intermediate DAG tasks, not by pretending the endpoints can be adjacent.
// The requested consecutive block is found in the original graph.
#pragma once
#include "PaidTrianglePort.hpp"
namespace cutprice {
class PaidCorridor{
 public:
 const CalendarGeometry&g;const Graph&d;const std::vector<int>&p;int n;
 const std::vector<std::vector<int>>&past;
 PaidCorridor(const CalendarGeometry&G,const std::vector<int>&a,const std::vector<std::vector<int>>&b):g(G),d(g.d),p(a),n(d.n),past(b){}
 struct Opts{int mode=2,queries=19,maxInner=7,minSpan=8,history=48;std::function<bool()>stop;};
 struct Work{int pool=0,internals=0,asked=0,date=0,closed=0,legal=0,restore=0,negative=0,
  maxInside=0,maxSpan=0,maxChanged=0,minted=0,known=0,cut=0;L exposure=0;};
 struct Result{Candidate best,cold;bool has=false;Work w;std::vector<Candidate>s;};
 using W=__int128_t;
 std::vector<int> inner(int u,int v,int slot,const std::vector<int>&x,const Eval&b,int tax,const std::function<bool()>&stop={})const{
  int k=x.size();if(k>13)throw std::invalid_argument("corridor local dimension");int num=1<<k;constexpr W bad=-(W(1)<<122);
  std::vector<CalendarGeometry::Bound>pin{{u,slot,slot},{v,slot+k+1,slot+k+1}};
  auto a=HallSchedule(g).dates(pin);if(!a.ok)return {};
  std::vector<int>need(k);for(int i=0;i<k;i++)for(int j=0;j<k;j++)if(i!=j&&g.dist[x[j]*(n+1)+x[i]]>=0)need[i]|=1<<j;
  std::vector<L>O(num,d.O[u]);for(int q=1;q<num;q++)O[q]=O[q&(q-1)]+d.O[x[std::countr_zero(unsigned(q))]];
  std::vector<W>dp(num*(k+1),bad);std::vector<int>previous(dp.size(),-1);dp[k]=0;
  W SG=W(1000000)*d.B,SC=W(1000000)*std::max<L>(1,b.G)*(1+tax),SR=W(2)*d.B*std::max<L>(1,b.G);
  auto add=[&](int i,int j,L c){return SG*d.s(i,j)-SC*c-SR*d.r(i,j);};
  for(int q=0;q<num;q++){
   if((q&255)==0&&stop&&stop())return {};
   int t=slot+1+std::popcount(unsigned(q));
   for(int last=0;last<=k;last++){
    W d0=dp[q*(k+1)+last];if(d0==bad)continue;int z=last==k?u:x[last];
    for(int j=0;j<k;j++)if(!(q>>j&1)&&!(need[j]&~q)&&t>=a.l[x[j]]&&t<=a.h[x[j]]){
     int m=(q|(1<<j))*(k+1)+j;
     W value=d0+add(z,x[j],O[q]*d.P[x[j]]);
     if(value>dp[m]){dp[m]=value;previous[m]=last;}
    }
   }
  }
  int goal=num-1,which=-1;W best=bad;
  for(int j=0;j<=k;j++){
   W z=dp[goal*(k+1)+j];if(z==bad)continue;
   W value=z+add(j<k?x[j]:u,v,O[goal]*d.P[v]);
   if(value>best){which=j;best=value;}
  }
  if(which<0)return {};
  std::vector<int>ret(k+2);ret[0]=u;ret[k+1]=v;
  for(int i=k;i>0;i--){
   if(which<0||which>=k)return {};ret[i]=x[which];
   int y=previous[goal*(k+1)+which];goal^=1<<which;which=y;
  }
  return ret;
 }
 Result solve(const Opts&o){
  Result r;auto base=assess(d,p);r.best={p,base};if(!base.valid)throw std::invalid_argument("paid corridor needs legal founder");
  auto stop=[&](){return o.stop&&o.stop();};
  TriangleDebt T(g);TriangleDebt::Opts h;h.perArc=20;h.maxClauses=24000;h.stop=o.stop;auto t=T.solve({},h);if(!t.calendar||stop())return r;
  struct Receipt{int y;L value;bool active;};
  std::vector<std::vector<Receipt>>term(n*n);std::vector<int>at(n+1);
  std::vector<std::bitset<N>>before(n+1);
  for(int i=0;i<n;i++)at[p[i]]=i;
  for(int x=1;x<=n;x++)for(size_t y=t.before[x]._Find_first();y<=size_t(n);y=t.before[x]._Find_next(y))before[y].set(x);
  for(auto c:t.edges)if(c.rest){
   int x=T.smith[c.k],y=T.smith[c.j],z=T.smith[c.i];int s=(x-1)*n+z-1;
   term[s].push_back({y,c.rest,at[x]<at[y]&&at[y]<at[z]});
  }
  auto w=[&](int x,int y){return double(d.s(x,y))/std::max<L>(1,base.G)-2.e-6*d.r(x,y);};
  struct Portal{int x,y,at;std::vector<int>v;double rank;L price;};
  std::vector<Portal>menu;
  for(int u=1;u<=n&&!stop();u++)for(int v=1;v<=n;v++){
   if(!t.before[u][v]||at[v]-at[u]<o.minSpan)continue;
   auto mandatory=t.before[u]&before[v];if(int(mandatory.count())>o.maxInner){++r.w.cut;continue;}
   std::vector<int>inside,complete{u,v};
   for(size_t x=mandatory._Find_first();x<=size_t(n);x=mandatory._Find_next(x)){inside.push_back(x);complete.push_back(x);}
   mandatory.set(u);mandatory.set(v);
   L selected=0,aggregate=0;
   for(int x:complete)for(int y:complete)if(x!=y){
    for(const auto&a:term[(x-1)*n+y-1])if(!mandatory[a.y]){
     aggregate+=a.value;if(a.active)selected+=a.value;
    }
   }
   if(!aggregate||o.mode==2&&!selected)continue;
   std::stable_sort(inside.begin(),inside.end(),[&](int i,int j){return at[i]<at[j];});
   int width=inside.size()+1,l=std::max(g.e[u],g.e[v]-width),h=std::min(g.f[u],g.f[v]-width);if(l>h)continue;
   double raw=0;int last=u;for(int x:inside){raw+=w(last,x);last=x;}raw+=w(last,v);
   double shadow=o.mode==2?double(selected)/(2*d.B):o.mode==1?double(aggregate)/(2*d.B):0.;
   int A=at[u],B=at[v]-width;std::array<int,3>at0{{std::clamp(A,l,h),std::clamp(B,l,h),std::clamp((A+B)/2,l,h)}};
   std::sort(at0.begin(),at0.end());int last0=-1;
   for(int s:at0){
    if(s==last0)continue;last0=s;
    double val=shadow*3+raw/(width+.0)-.00022*(std::abs(s-A)+std::abs(s-B))/n;
    menu.push_back({u,v,s,inside,val,selected});
   }
  }
  r.w.pool=menu.size();if(stop()||menu.empty())return r;
  int keep=std::min<int>(menu.size(),8*o.queries);std::partial_sort(menu.begin(),menu.begin()+keep,menu.end(),[](auto&a,auto&b){
   return a.rank>b.rank;});menu.resize(keep);
  SparseSlotRepair R(g,p,past);std::set<std::vector<int>>seen;
  std::vector<uint8_t>role(n+1);
  auto emit=[&](const Candidate&c){
   if(c.p==p||!seen.insert(c.p).second)return;
   if(!c.e.valid){++r.w.negative;return;}
   ++r.w.legal;int off=0,k=0;for(int i=0;i<n;i++){off+=!R.stock[c.p[i]][i];k+=p[i]!=c.p[i];}
   r.w.minted+=off;r.w.maxChanged=std::max(r.w.maxChanged,k);
   r.s.push_back(c);
   if(!r.has||c.e.score>r.cold.e.score){r.cold=c;r.has=true;}
   if(c.e.score>r.best.e.score)r.best=c;
  };
  for(const auto&g0:menu){
   if(stop()||r.w.asked>=o.queries)break;if(role[g0.x]>=4||role[g0.y]>=4)continue;
   ++role[g0.x];++role[g0.y];++r.w.asked;
   auto shape=inner(g0.x,g0.y,g0.at,g0.v,base,0,o.stop);
   if(shape.empty())continue;
   ++r.w.internals;r.w.maxInside=std::max(r.w.maxInside,int(g0.v.size()));
   r.w.maxSpan=std::max(r.w.maxSpan,at[g0.y]-at[g0.x]);r.w.exposure+=g0.price;
   std::vector<CalendarGeometry::Bound>pin;
   for(int j=0;j<int(shape.size());j++)pin.push_back({shape[j],g0.at+j,g0.at+j});
   if(!g.contains(pin))continue;
   ++r.w.date;SparseSlotRepair::Opts a;a.maxNovel=o.history;a.pathTrials=1500;a.stop=o.stop;
   auto z=R.solve(pin,a);
   if(!z.possible)continue;
   ++r.w.closed;r.w.known+=z.missing==0;
   auto q=assess(d,z.words);emit({z.words,q});
   if(z.hasBridge)for(auto &x:z.bridges)emit(x);
   if(!q.valid&&z.stockSize<n&&q.bade&&!stop()){
    std::vector<int>at(n+1);for(int j=0;j<n;j++)at[z.words[j]]=j;int dist=-1,x=0,y=0;
    for(auto [a,b]:d.arcs)if(at[a]-at[b]>dist){dist=at[a]-at[b];x=a;y=b;}
    if(dist>0)for(auto w:{CalendarGeometry::Bound{x,0,(at[x]+at[y])/2},CalendarGeometry::Bound{y,(at[x]+at[y])/2+1,n-1}}){
     auto q=pin;q.push_back(w);if(stop())break;
     auto b=R.solve(q,a);if(b.possible){
      auto e=assess(d,b.words);r.w.restore+=e.valid;emit({b.words,e});
     }
    }
   }
  }
  return r;
 }
};
} //namespace cutprice
