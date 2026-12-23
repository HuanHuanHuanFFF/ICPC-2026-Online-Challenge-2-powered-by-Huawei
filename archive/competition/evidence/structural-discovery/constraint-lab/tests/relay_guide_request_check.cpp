#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../src/RelayGuideRequest.hpp"
#include <cassert>
#include <iostream>
#include <random>
using namespace cutprice;
int main(){
 std::mt19937_64 rng(791081453524771019ULL);auto r=[&](int n){return int(rng()%n);};
 std::array<int,4>f{0,0,0,0};L original=0,asked=0;
 for(int age=0;age<685;age++){
  int n=4+r(4);Graph d(n);d.C0=1+r(400);d.B=1e14;std::vector<int>p(n);std::iota(p.begin(),p.end(),1);std::shuffle(p.begin(),p.end(),rng);
  for(int j=0;j<n;j++){
   int x=p[j];d.P[x]=1+r(300);d.O[x]=r(300);d.lo[x]=r(2)?0:r(j+1);d.hi[x]=r(2)?n-1:j+r(n-j);
   for(int k=j+1;k<n;k++)if(!r(5))d.arcs.emplace_back(x,p[k]);
  }
  std::vector<std::bitset<N>>may(n+1);
  std::vector<int>q(n);std::iota(q.begin(),q.end(),1);
  do{
   auto u=assess(d,q);if(u.badw||u.bade)continue;++original;
   for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)may[q[i]].set(q[j]);
  }while(std::next_permutation(q.begin(),q.end()));
  CalendarGeometry G(d);RelayGuideRequest X(G);
  for(int u=1;u<=n;u++)for(int v=1;v<=n;v++)if(u!=v){
   auto w=X.one(u,v,p,age%2);assert(bool(may[u][v])==!w.code);++f[w.code];++asked;
  }
 }
 std::cout<<"exact original relative-guide requests "<<asked<<" independent original words "<<original
  <<" feasible "<<f[0]<<" cycle "<<f[1]<<" window "<<f[2]<<" Hall "<<f[3]<<'\n';
 for(int n:{4,494}){
  Graph d(n);d.B=1e14;d.C0=n;std::vector<int>p(n);std::iota(p.begin(),p.end(),1);
  d.O[1]=1;d.O[2]=3;d.O[3]=6;d.O[4]=4;
  for(int x=1;x<=n;x++){
   d.P[x]=1;if(x>4)d.lo[x]=d.hi[x]=x-1;else d.lo[x]=2*((x-1)/2),d.hi[x]=d.lo[x]+1;
  }
  auto q=p,r0=p,z=p;std::swap(q[0],q[1]);std::swap(r0[2],r0[3]);std::swap(z[0],z[1]);std::swap(z[2],z[3]);
  d.B=assess(d,p).C;for(int j=1;j<n;j++)d.S[p[j-1]*(n+1)+p[j]]=90000;
  for(int j=1;j<n;j++)d.S[z[j-1]*(n+1)+z[j]]=100000;
  d.S[2*(n+1)+1]=95000;d.S[4*(n+1)+3]=95000;
  auto previous=assess(d,q);assert(!previous.valid&&!previous.badw&&!previous.bade&&previous.C==d.B+2);
  ReactiveRelay X(d);ReactiveRelay::Option o;o.raw=false;o.birth=1;
  auto A=X.run(p,{q},o);
  assert(A.deficit==2&&A.failedFee==d.B+2&&!A.remaining&&A.guide==1&&A.born[0]==r0);
  assert(A.edges[0].first==4&&A.edges[0].second==3&&A.seen&&A.postMixed>0&&A.best.p==z&&A.best.e.C==d.B);
  o.mode=2;auto B=X.run(p,{q},o);assert(B.guide==1&&B.born==A.born&&!B.seen&&!B.postMixed);
  o.mode=0;o.nearFail=true;auto w=X.run(p,{q},o);assert(w.direct&&w.best.p==z&&w.born[0]==z&&w.direct);
  std::cout<<"blind debt-generated guide "<<n<<" original prior "<<assess(d,p).score
   <<" -> "<<A.best.e.score<<" exact B "<<A.best.e.C<<" new requested order "<<A.edges[0].first<<" before "<<A.edges[0].second
   <<" old proved deficit "<<A.deficit<<" paid-but-dropped control no new roof"<<'\n';
 }
 for(int n:{6,494}){
  Graph d(n);d.B=1e14;d.C0=200000LL*n;
  std::vector<int>p(n);std::iota(p.begin(),p.end(),1);
  d.O[1]=0;d.O[2]=30001;d.O[3]=30001;d.O[4]=49999;d.O[5]=20000;d.O[6]=1;
  for(int x=1;x<=n;x++){
   d.P[x]=1;d.C0+=d.O[x];
   if(x<=2)d.lo[x]=0,d.hi[x]=1;
   else if(x<=6)d.lo[x]=2,d.hi[x]=5;
   else d.lo[x]=d.hi[x]=x-1;
  }
  d.arcs={{3,5},{4,6}};
  auto q=p,z=p;std::swap(q[0],q[1]);int goal[]{2,1,4,6,3,5};std::copy(goal,goal+6,z.begin());
  d.B=assess(d,p).C;assert(assess(d,q).C-d.B==30001&&assess(d,z).C==d.B);
  for(int i=1;i<n;i++)d.S[p[i-1]*(n+1)+p[i]]=49000;
  for(int i=1;i<n;i++)d.S[z[i-1]*(n+1)+z[i]]=100000;
  ReactiveRelay Y(d);ReactiveRelay::Option o;o.raw=false;o.birth=1;o.batchWidth=2;
  const auto a=Y.run(p,{q},o);auto t=assess(d,z);
  assert(a.deficit==30001&&a.guide==1&&a.mostTogether==2&&a.cores&&a.coreCuts&&a.postMixed>0);
  assert(a.best.p==z&&a.best.e.C==d.B&&a.best.e.score==t.score);
  assert((a.edges==std::vector<std::pair<int,int>>{{6,3},{6,5}}));
  o.ignoreCore=true;auto f=Y.run(p,{q},o);
  assert(f.cores&&f.coreCuts==0&&(!f.seen||f.best.e.score<t.score));
  o.ignoreCore=false;o.mode=2;auto sham=Y.run(p,{q},o);
  assert(sham.edges==a.edges&&sham.guide==1&&(!sham.seen||sham.best.e.score<t.score));
  std::cout<<"blind debt contradiction -> swapped donor portfolio "<<n
   <<" requested "<<a.requested<<" macro cores "<<a.cores<<" real replacement "<<a.coreCuts<<" proved old gap "<<a.deficit
   <<" eventual referee C/B "<<a.best.e.C<<"/"<<d.B<<" raw "<<assess(d,p).score<<" -> "<<a.best.e.score<<'\n';
 }
}
