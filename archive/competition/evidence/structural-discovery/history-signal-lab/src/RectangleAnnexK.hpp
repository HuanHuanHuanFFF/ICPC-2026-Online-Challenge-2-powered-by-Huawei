#pragma once
#include "MeetJoin.hpp"
namespace rectangleannexk {
using meetjoin::Graph;
using meetjoin::Root;
using meetjoin::C;
using meetjoin::Label;
using meetjoin::Exact;
using meetjoin::GraphPaths;
using meetjoin::Price;
using meetjoin::nil;
using meetjoin::i64;
using meetjoin::vector;
using Bits=std::bitset<tb::MAXN>;
struct Project {
 Graph d;
 vector<int> orig{0},index,donors,p{0},q{0};
 Project(const Graph&G,const Root&A,const Root&B,vector<int> H):index(G.n+1),donors(std::move(H)){
  int k=donors.size();
  if(k<1||k>3||G.n<=k)throw std::invalid_argument("one to three distinct named original donors, some exterior required");
  std::sort(donors.begin(),donors.end());
  if(donors.front()<1||donors.back()>G.n||std::adjacent_find(donors.begin(),donors.end())!=donors.end())
   throw std::invalid_argument("distinct original donor IDs");
  for(int i=0;i<k;i++)index[donors[i]]=-i-1;
  for(int x=1;x<=G.n;x++)if(!index[x])index[x]=orig.size(),orig.push_back(x);
  d.n=G.n-k;d.C0=G.C0;d.Q=G.Q;d.B=G.B;d.j.resize(d.n+1);d.e.resize(size_t(d.n+1)*(d.n+1));
  for(int x=1;x<=d.n;x++){
   int z=orig[x];d.j[x]={G.j[z].o,G.j[z].p,1,d.n};
   for(int a:G.j[z].pre)if(index[a]>0)d.j[x].pre.push_back(index[a]);
   for(int a:G.j[z].suc)if(index[a]>0)d.j[x].suc.push_back(index[a]),++d.m;
   for(int y=1;y<=d.n;y++)d.e[x*(d.n+1)+y]=G.arc(z,orig[y]);
  }
  for(int i=1;i<=G.n;i++){
   if(index[A.w[i]]>0)p.push_back(index[A.w[i]]);
   if(index[B.w[i]]>0)q.push_back(index[B.w[i]]);
  }
  d.close();
 }
};
struct Vert {
 int physical=-1,last=0;
 uint8_t mask=0;
};
// Only reachable states emitted. Edges initially carry a raw key in
// (old topological vertex, ascending mask, last-mode) then map to dense IDs.
struct Annex{
 const Graph&d;
 const int n;
 Project P;
 vector<Vert>V;
 vector<meetjoin::Edge>E;
 vector<int>begin;
 int sink=-1,windowsCuts=0,dagCuts=0,donorMoves=0,regularMoves=0,baseVertices=0,discovered=0;
 bool bounded=false,timeout=false;
 Annex(const Graph&G,const Root&A,const Root&B,vector<int>H,int cap=440000,int edgeCap=1650000,double until=1e90,bool retainBase=false)
 :d(G),n(d.n),P(d,A,B,std::move(H)){
  if(cap<3||edgeCap<4)return;
  auto tick=[&](){return double(std::clock())/CLOCKS_PER_SEC>=until;};
  const int k=P.donors.size(),full=(1<<k)-1,N=P.d.n;
  Root X(P.d,P.p),Y(P.d,P.q);
  auto T0=std::make_unique<GraphPaths>(P.d,X,Y);
  GraphPaths&T=*T0;
  if(tick()){timeout=true;return;}
  baseVertices=T.V.size();
  std::array<std::array<int,4>,8>L{};
  vector<std::pair<int,int>>modes;
  for(int a=0;a<=full;a++){
   L[a].fill(-1);L[a][0]=modes.size();modes.emplace_back(a,0);
   for(int i=0;i<k;i++)if(a>>i&1)L[a][i+1]=modes.size(),modes.emplace_back(a,i+1);
  }
  const int K=modes.size(),term=T.sink*K;
  vector<int>id(term+1,-1);id[0]=-2;discovered=1;
  vector<Bits>p0(N+1),p1(N+1),r0(N+1),r1(N+1);
  Bits regular;
  for(int i=1;i<=N;i++){
   p0[i]=p0[i-1];p1[i]=p1[i-1];r0[i]=r0[i-1];r1[i]=r1[i-1];
   p0[i][P.orig[T.A.A[i]]]=p1[i][P.orig[T.A.B[i]]]=r0[i][P.orig[T.R.A[i]]]=r1[i][P.orig[T.R.B[i]]]=true;
   regular[P.orig[i]]=true;
  }
  vector<int>am(n+1);
  for(int i=1;i<=n;i++)for(int p=0;p<k;p++)if(d.anc[i][P.donors[p]])am[i]|=1<<p;
  std::array<int,8>total{};
  for(int m=1;m<=full;m++){
   int j=std::countr_zero(unsigned(m));
   total[m]=total[m&(m-1)]+d.j[P.donors[j]].o;
  }
  const int allO=T.A.X.back().o;
  auto fits=[&](int y,int t){return d.j[y].l<=t&&t<=d.j[y].r;};
  V.reserve(std::min(cap,T.sink*2+1));E.reserve(std::min(edgeCap,T.sink*5+1));
  begin.reserve(V.capacity()+1);
  for(int u=0;u<T.sink;u++){
   if((u&127)==0&&tick()){timeout=true;return;}
   int l=u*K,r=l+K;
   if(std::all_of(id.begin()+l,id.begin()+r,[](int x){return x==-1;}))continue;
   const auto old=T.V[u];
   const auto q=old.reverse?T.R.at(old.loc):T.A.at(old.loc);
   const int p=old.reverse?N-q.s:q.s,o=old.reverse?allO-q.o:q.o,regularLast=P.orig[old.last];
   const Bits missing=old.reverse?(r0[q.a]&r1[q.b]):(regular&~(p0[q.a]&p1[q.b]));
   int ready=0;for(int i=0;i<k;i++)if((missing&d.anc[P.donors[i]]).none())ready|=1<<i;
   for(int z=l;z<r;z++)if(id[z]==-2){
    auto [s,f]=modes[z-l];int last=f?P.donors[f-1]:regularLast,t=p+1+std::popcount(unsigned(s));
    id[z]=V.size();V.push_back({u,last,uint8_t(s)});begin.push_back(E.size());
    auto append=[&](int v,int x,i64 cost){
     if(v<=z)throw std::logic_error("projected Arc must advance base vertex or real donor mask");
     if(id[v]==-1){
      if(discovered>=cap-1&&v!=term)return false;
      ++discovered;id[v]=-2;
     }
     if(E.size()>=size_t(edgeCap))return false;
     auto a=d.arc(last,x);E.push_back({cost,v,a.s,a.r});return true;
    };
    for(int i=0;i<k;i++)if(!(s>>i&1)){
     int x=P.donors[i];
     if(!(ready>>i&1)||(am[x]&s)!=am[x]){++dagCuts;continue;}
     if(!fits(x,t)){++windowsCuts;continue;}
     if(!append(l+L[s|(1<<i)][i+1],x,i64(o+total[s])*d.j[x].p))return;
     ++donorMoves;
    }
    for(int h=T.begin[u];h<T.begin[u+1];h++){
     const auto e=T.E[h];
     if(e.to==T.sink){
      if(s==full){
       if(!append(term,0,0))return;
      }
      continue;
     }
     int y=P.orig[T.V[e.to].last];
     if((am[y]&s)!=am[y]){++dagCuts;continue;}
     if(!fits(y,t)){++windowsCuts;continue;}
     if(!append(K*e.to+L[s][0],y,e.c+i64(total[s])*d.j[y].p))return;
     ++regularMoves;
    }
   }
  }
  sink=V.size();V.push_back({T.sink,0,uint8_t(full)});id[term]=sink;begin.push_back(E.size());begin.push_back(E.size());
  for(auto&a:E){
   a.to=id[a.to];if(a.to<0)throw std::logic_error("previously discovered physical key missing");
  }
  if(retainBase)base=std::move(T0);
  bounded=true;
 }
 std::unique_ptr<GraphPaths>base;
};
struct Tables{
 const Annex&G;
 vector<Label>F,R;
 bool complete=false,minFee=false;
 explicit Tables(const Annex&A):G(A){if(G.bounded)F.resize(G.V.size()),R.resize(G.V.size());}
 template<class V>bool run(V v,double until=1e90){
  complete=minFee=false;if(!G.bounded)return false;
  std::fill(F.begin(),F.end(),Label{});std::fill(R.begin(),R.end(),Label{});
  const C base={G.d.C0,G.d.Q,0};F[0]={v(base),base,-1};R[G.sink]={0,{},-1};
  for(int i=0;i<G.sink;i++){
   if(!(i&511)&&double(std::clock())/CLOCKS_PER_SEC>=until)return false;
   if(F[i].v<=nil)continue;
   for(int e=G.begin[i];e<G.begin[i+1];e++){
    auto a=G.E[e];auto z=F[i].v+v(a.q());
    if(z>F[a.to].v)F[a.to]={z,F[i].q+a.q(),i};
   }
  }
  for(int i=G.sink-1;i>=0;i--){
   if(!(i&511)&&double(std::clock())/CLOCKS_PER_SEC>=until)return false;
   for(int e=G.begin[i];e<G.begin[i+1];e++){
    const auto a=G.E[e];if(R[a.to].v<=nil)continue;
    auto z=R[a.to].v+v(a.q());
    if(z>R[i].v)R[i]={z,R[a.to].q+a.q(),a.to};
   }
  }
  return complete=true;
 }
 bool fee(double until=1e90){return minFee=run([](C q){return -Price(q.c);},until);}
 vector<int> assemble(int x,int y)const{
  vector<int>w;
  for(int i=x;i>0;i=F[i].other)if(int z=G.V[i].last)w.push_back(z);
  w.push_back(0);std::reverse(w.begin(),w.end());
  for(int i=y;i>=0;i=R[i].other)if(int z=G.V[i].last)w.push_back(z);
  if(w.size()!=size_t(G.n+1))throw std::logic_error("full original physical state counts");
  return w;
 }
 vector<int>best()const{return !complete||F[G.sink].v<=nil?vector<int>{}:assemble(F[G.sink].other,G.sink);}
 template<class V> meetjoin::Tables::Request port(std::pair<int,int>w,V v)const{
  meetjoin::Tables::Request z;if(!complete)return z;
  for(int i=1;i<G.sink;i++)if(G.V[i].last==w.first&&F[i].v>nil)
   for(int e=G.begin[i];e<G.begin[i+1];e++){
    auto a=G.E[e];
    if(G.V[a.to].last!=w.second||R[a.to].v<=nil)continue;
    auto q=F[i].v+v(a.q())+R[a.to].v;
    if(q>z.v)z={q,F[i].q+a.q()+R[a.to].q,i,a.to};
   }
  return z;
 }
};
inline Exact exact(const Annex&G,const Tables&Cost,std::span<const std::pair<int,int>>tag={},int cap=120000,double until=1e90){
 Exact X;
 if(!Cost.complete||!Cost.minFee||&Cost.G!=&G||tag.size()>3||cap<2)return X;
 const int K=1<<tag.size();
 if(G.V.size()*K>1250000)return X;
 struct State{C q;int prev=-1,u=0;};
 vector<State>A{{{G.d.C0,G.d.Q,0},-1,0}};
 vector<vector<int>>F(G.V.size()*K);F[0]={0};int best=-1;
 auto dominance=[](C a,C b){return a.c<=b.c&&a.g>=b.g&&a.r<=b.r;};
 auto emit=[&](bool done){
  X.labels=A.size();X.complete=done&&X.precision;
  if(best<0)return X;
  X.found=true;X.truth=A[best].q;
  for(int i=best;i>=0;i=A[i].prev)if(int y=G.V[A[i].u].last)X.w.push_back(y);
  X.w.push_back(0);std::reverse(X.w.begin(),X.w.end());
  auto a=G.d.assess(X.w);
  if(!a.legal||C{a.c,a.g,a.r}!=X.truth)throw std::logic_error("multiple donor original true hard budget reconstruction");
  return X;
 };
 for(int u=0;u<G.sink;u++){
  if(!(u&511)&&double(std::clock())/CLOCKS_PER_SEC>=until)return emit(false);
  for(int m=0;m<K;m++)for(int i:F[u*K+m])for(int e=G.begin[u];e<G.begin[u+1];e++){
   auto a=G.E[e];if(Cost.R[a.to].v<=nil)continue;
   if(!(++X.seen&2047)&&double(std::clock())/CLOCKS_PER_SEC>=until)return emit(false);
   auto q=A[i].q+a.q();if(Price(q.c)-Cost.R[a.to].v>G.d.B){++X.feeCuts;continue;}
   int k=m;auto w=std::pair(G.V[u].last,G.V[a.to].last);
   for(size_t h=0;h<tag.size();h++)if(tag[h]==w)k|=1<<h;
   if(a.to==G.sink&&k!=K-1)continue;
   auto&L=F[a.to*K+k];
   if(std::any_of(L.begin(),L.end(),[&](int z){return dominance(A[z].q,q);})){++X.cuts;continue;}
   X.cuts+=std::erase_if(L,[&](int z){return dominance(q,A[z].q);});
   if(int(A.size())>=cap)return emit(false);
   int z=A.size();A.push_back({q,i,a.to});L.push_back(z);
   if(a.to==G.sink){
    if(best<0)best=z;
    else{
     int q=fixedtruescore::compare(A[z].q,A[best].q,G.d.B);
     if(q==1)best=z;else if(q==2)X.precision=false;
    }
   }
  }
 }
 return emit(true);
}
}
