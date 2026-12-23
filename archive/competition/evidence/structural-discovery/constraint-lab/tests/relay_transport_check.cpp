#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../src/RelayTransport.hpp"
#include <cassert>
#include <iostream>
#include <queue>
#include <random>
using namespace cutprice;
int main(){
 for(int n:{4,494}){
  Graph d(n);d.B=1e14;d.C0=n;std::vector<int>p(n);std::iota(p.begin(),p.end(),1);
  d.O[1]=1;d.O[2]=3;d.O[3]=6;d.O[4]=4;
  for(int x=1;x<=n;x++){
   d.P[x]=1;
   if(x>4)d.lo[x]=d.hi[x]=x-1;
   else d.lo[x]=2*((x-1)/2),d.hi[x]=d.lo[x]+1;
  }
  auto q=p,r=p,z=p;std::swap(q[0],q[1]);std::swap(r[2],r[3]);std::swap(z[0],z[1]);std::swap(z[2],z[3]);
  d.B=assess(d,p).C;
  for(int j=1;j<n;j++)d.S[p[j-1]*(n+1)+p[j]]=90000;
  for(int j=1;j<n;j++)d.S[z[j-1]*(n+1)+z[j]]=100000;
  d.S[2*(n+1)+1]=95000;d.S[4*(n+1)+3]=95000;
  auto x=assess(d,p),y=assess(d,z);assert(y.valid&&y.C==d.B&&y.score>x.score);
  RelayTransport X(d);RelayTransport::Option o;o.raw=false;o.rounds=7;o.mustMix=true;
  auto a=X.generate(p,{q,r},o);
  assert(a.seen&&a.mix&&a.bestMix.p==z&&a.mixedValid&&a.borrowed&&a.paid&&a.originalCredit==-2);
  o.mustMix=false;o.mode=1;
  auto b=X.generate(p,{q,r},o);
  assert(!b.mix&&(!b.seen||b.best.e.score<x.score));
  o.mustMix=true;o.mode=0;o.bundle=o.bundleOnly=true;
  auto c=X.generate(p,{q,r},o);assert(c.seen&&c.bestMix.p==z&&c.packSelected==2&&c.packSelectedOver==1&&c.packPaid>=1);
  o.mustMix=false;o.bundleLimit=1;
  auto r0=X.generate(p,{q,r},o);assert(!r0.mix&&(!r0.seen||r0.best.e.score<x.score));
  std::cout<<"genuine mixed-only out-of-all-parent cones "<<n<<" raw old "<<x.score<<" joint "<<a.best.e.score
   <<" exact B "<<a.best.e.C<<" interim borrowed "<<a.borrowed<<" true refund "<<a.paid<<" original credit "<<a.originalCredit<<'\n';
 }
 std::mt19937_64 rng(54293685848921ULL);auto r=[&](int n){return int(rng()%n);};
 L tests=0,states=0,mixedStates=0,transitions=0,novel=0,crossWin=0,rawChecked=0;
 for(int it=0;it<1550;it++){
  int n=4+r(3);Graph d(n);d.C0=1+r(500);d.B=1e15;
  std::vector<int>p(n);std::iota(p.begin(),p.end(),1);std::shuffle(p.begin(),p.end(),rng);
  std::set<std::vector<int>>know{p};std::vector<std::vector<int>>guide;
  for(int j=0,k=2+r(3);j<k;j++){
   auto w=p;
   if(it%2)std::shuffle(w.begin(),w.end(),rng);
   else for(int h=0;h<1+r(n);h++)std::swap(w[r(n)],w[r(n)]);
   if(know.insert(w).second)guide.push_back(w);
  }
  if(guide.size()<2)continue;
  int K=guide.size();unsigned full=(1u<<K)-1;
  auto R=[&](auto&w){std::vector<int>s(n+1);for(int i=0;i<n;i++)s[w[i]]=i;return s;};
  auto base=R(p);std::vector<std::vector<int>>rank;
  for(auto&w:guide)rank.push_back(R(w));
  for(int x=1;x<=n;x++){
   d.P[x]=1+r(1200);d.O[x]=r(50000);d.Q+=r(100000);
   int a=base[x],b=a;for(auto&w:rank){a=std::min(a,w[x]);b=std::max(b,w[x]);}
   d.lo[x]=r(2)?a:0;d.hi[x]=r(2)?b:n-1;
   for(int y=1;y<=n;y++){
    d.S[x*(n+1)+y]=r(100001);d.R[x*(n+1)+y]=r(1001);
    if(x!=y&&base[x]<base[y]&&r(3)==0){
     bool yes=true;for(auto&w:rank)if(w[x]>=w[y])yes=false;
     if(yes)d.arcs.emplace_back(x,y);
    }
   }
  }
  d.B=assess(d,p).C+r(70000);
  std::vector<std::bitset<N>>stock(n+1);
  for(auto&w:know)for(int j=1;j<n;j++)stock[w[j-1]].set(w[j]);
  RelayTransport X(d);
  if(it%7==0){
   CalendarGeometry G(d);auto q=X.raw(G,base,it%3,{});
   auto x=assess(d,q);assert(int(q.size())==n&&!x.badw&&!x.bade);++rawChecked;
  }
  std::vector<int>localCounts;std::vector<double>values;
  for(int mode:{0,1}){
   using Stack=std::pair<std::vector<int>,unsigned>;
   std::queue<Stack>todo;todo.emplace(p,full);
   std::set<Stack>used{{p,full}};
   double optimum=-1,mix=-1;
   while(!todo.empty()){
    auto [w,bits]=todo.front();todo.pop();++states;auto u=assess(d,w);
    assert(!u.badw&&!u.bade);
    bool fresh=false;
    for(int i=1;i<n;i++)if(!stock[w[i-1]][w[i]])fresh=true;
    unsigned h=full;
    for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)if(base[w[i]]>base[w[j]])
     for(int m=0;m<K;m++)if(rank[m][w[i]]>rank[m][w[j]])h&=~(1u<<m);
    if(u.valid&&fresh){
     optimum=std::max(optimum,u.score);++novel;
     if(!h){mix=std::max(mix,u.score);++mixedStates;}
    }
    for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){
     int x=w[i],y=w[j];auto s=w;std::swap(s[i],s[j]);
     auto cur=R(w),next=R(s);unsigned what=bits;
     for(int a=0;a<n;a++)for(int b=a+1;b<n;b++){
      int u=w[a],v=w[b];if(next[u]<next[v])continue;
      if(base[u]>base[v])what=0;
      for(int k=0;k<K;k++)if(rank[k][u]<rank[k][v])what&=~(1u<<k);
     }
     for(int k=0;k<K;k++)if(rank[k][x]<j||rank[k][y]>i)what&=~(1u<<k);
     if(!what)continue;
     auto c=assess(d,s);assert(!c.badw&&!c.bade);++transitions;
     unsigned left=mode==0?full:what;
     if(used.emplace(s,left).second)todo.emplace(s,left);
    }
   }
   RelayTransport::Option h;h.raw=false;h.smallAudit=true;h.mode=mode;h.pivots=n;h.beam=4096;h.rounds=25;h.branch=100;h.work=10000000;
   auto z=X.generate(p,guide,h);
   assert(z.seen==(optimum>=0));
   if(z.seen)assert(std::abs(z.best.e.score-optimum)<1e-11);
   assert(z.mix==(mix>=0));if(z.mix)assert(std::abs(z.bestMix.e.score-mix)<1e-11);
   values.push_back(optimum);
  }
  crossWin+=values[0]>values[1]+1e-12;++tests;
 }
 std::cout<<"entire small transport galleries "<<tests<<" independent original states "<<states<<" eligible physical steps "<<transitions
  <<" real novel states "<<novel<<" outside all single parent cones "<<mixedStates<<" joint beats one-guide "<<crossWin<<" raw original EDF guides checked "<<rawChecked<<'\n';
 L methods=0,totals=0,paid=0,earned=0;
 for(int g=0;g<800;g++){
  int n=4+r(5);Graph d(n);d.C0=15;d.B=1e15;std::vector<int>p(n);std::iota(p.begin(),p.end(),1);std::shuffle(p.begin(),p.end(),rng);
  for(int x=1;x<=n;x++){
   d.P[x]=1+r(140);d.O[x]=r(600);d.Q+=r(100001);
   for(int y=1;y<=n;y++)d.S[x*(n+1)+y]=r(100001),d.R[x*(n+1)+y]=r(1001);
  }
  auto old=assess(d,p);d.B=old.C+r(120000);
  std::vector<std::bitset<N>>stock(n+1);for(int i=1;i<n;i++)stock[p[i-1]].set(p[i]);
  std::vector<RelayBundle::Patch>S;std::vector<std::vector<int>>at(n);
  for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)if(r(2)){
   auto q=p;std::swap(q[i],q[j]);auto y=assess(d,q);unsigned h=1u+r(3);
   at[i].push_back(S.size());S.push_back({i,j,y.C-old.C,0,h,h});
  }
  RelayBundle X(d);RelayBundle::Option o;o.labels=100000;o.per=5000;o.cone=o.proof=3;o.mix=g%2;o.single=g%3==0;
  L minC=1e15;std::vector<L>lo(S.size(),1e15);double val=-1;
  std::vector<int>q=p,used;
  auto go=[&](auto&self,int i,unsigned h)->void{
   if(i==n){
    auto e=assess(d,q);assert(!e.badw&&!e.bade);++totals;minC=std::min(minC,e.C);
    for(int j:used)lo[j]=std::min(lo[j],e.C);
    if(!e.valid||used.size()<2||(o.mix&&h)||(o.single&&!h))return;
    bool news=false;for(int j=1;j<n;j++)news|=!stock[q[j-1]][q[j]];
    if(news)val=std::max(val,e.score);
    return;
   }
   self(self,i+1,h);
   for(auto j:at[i]){
    auto v=S[j];std::swap(q[i],q[v.hi]);used.push_back(j);self(self,v.hi+1,h&v.proof);
    used.pop_back();std::swap(q[i],q[v.hi]);
   }
  };
  go(go,0,3);
  int k=0;for(int j=0;j<int(S.size());j++)k+=old.C+S[j].dc>d.B&&lo[j]<=d.B;
  auto z=X.solve(p,stock,S,o);assert(z.exact&&z.minTotal==minC&&z.rescued==k&&z.seen==(val>=0));
  if(z.seen){assert(std::abs(z.best.e.score-val)<1e-11);++earned;}
  ++methods;paid+=k;
 }
 std::cout<<"simultaneous disjoint relay bundles "<<methods<<" original words "<<totals<<" previously over-budget patches conditionally supported "<<paid<<" exact best bundle "<<earned<<'\n';
}
