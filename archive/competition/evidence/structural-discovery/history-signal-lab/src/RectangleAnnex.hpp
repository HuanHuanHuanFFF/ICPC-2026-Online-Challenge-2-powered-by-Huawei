#pragma once
#include "MeetJoin.hpp"
namespace rectangleannex {
using namespace meetjoin;
struct Project{
 Graph d;
 vector<int>orig,index,p,q;
 Project(const Graph&G,const Root&A,const Root&B,int x):orig(1),index(G.n+1),p(1),q(1){
  if(x<1||x>G.n||G.n<3)throw std::invalid_argument("one original donor in the actual graph");
  d.n=G.n-1;d.C0=G.C0;d.Q=G.Q;d.B=G.B;d.j.resize(d.n+1);d.e.resize(size_t(d.n+1)*(d.n+1));
  for(int y=1;y<=G.n;y++)if(y!=x)index[y]=orig.size(),orig.push_back(y);
  for(int j=1;j<=d.n;j++){
   int y=orig[j];auto &v=d.j[j];v={G.j[y].o,G.j[y].p,1,d.n};
   for(int a:G.j[y].pre)if(a!=x)v.pre.push_back(index[a]);
   for(int a:G.j[y].suc)if(a!=x)v.suc.push_back(index[a]),++d.m;
   for(int a=1;a<=d.n;a++)d.e[j*(d.n+1)+a]=G.arc(y,orig[a]);
  }
  for(int i=1;i<=G.n;i++){
   if(A.w[i]!=x)p.push_back(index[A.w[i]]);
   if(B.w[i]!=x)q.push_back(index[B.w[i]]);
  }
  d.close();
 }
};
struct Annex{
 const Graph&d;
 const int n,donor;
 Project P;
 std::unique_ptr<GraphPaths>base;
 vector<Vert>V;
 vector<Edge>E;
 vector<int>begin;
 int sink=-1,slots=0,dagCuts=0,windowsCuts=0,geometry=0;
 bool bounded=false;
 Annex(const Graph&G,const Root&A,const Root&B,int x,int cap=85000):d(G),n(d.n),donor(x),P(d,A,B,x){
  const int N=P.d.n,m=N+1;Root X(P.d,P.p),Y(P.d,P.q);
  int inv=0;
  for(int a=1;a<=N;a++)for(int b=a+1;b<=N;b++)inv+=Y.pos[P.p[a]]>Y.pos[P.p[b]];
  if(4*(1+N+inv)+1>cap)return;
  base=std::make_unique<GraphPaths>(P.d,X,Y);
  if(base->V.size()>size_t(cap))return;
  const auto&G0=*base;
  // Query whether any real predecessor of donor remains in a reverse rectangle.
  vector<uint16_t>K(size_t(m)*m);
  int aa=0,bb=0;
  for(size_t y=d.anc[x]._Find_first();y<=size_t(n);y=d.anc[x]._Find_next(y)){
   const int t=P.index[y];
   aa=std::max(aa,G0.A.a[t]);bb=std::max(bb,G0.A.b[t]);
   K[G0.R.id(G0.R.a[t],G0.R.b[t])]=1;
  }
  for(int i=1;i<=N;i++)for(int j=1;j<=N;j++){
   int a=G0.R.id(i,j);K[a]+=K[a-1]+K[a-m]-K[a-m-1];
  }
  sink=G0.sink*3;V.resize(sink+1);begin.resize(V.size()+1);
  E.reserve(G0.E.size()*3+G0.V.size());
  const int Ototal=G0.A.X.back().o;
  auto fits=[&](int y,int slot){return d.j[y].l<=slot&&slot<=d.j[y].r;};
  for(int u=0;u<G0.sink;u++){
   const auto v=G0.V[u];const auto c=v.reverse?G0.R.at(v.loc):G0.A.at(v.loc);
   const int count=v.reverse?N-c.s:c.s,preO=v.reverse?Ototal-c.o:c.o,last=P.orig[v.last];
   bool legal=fits(x,count+1);
   if(v.reverse)legal&=K[v.loc]==0;else legal&=aa<=c.a&&bb<=c.b;
   slots+=legal;
   for(int mode=0;mode<3;mode++){
    const int here=3*u+mode;begin[here]=E.size();const int job=mode==2?x:last;
    V[here]={u,job,mode==2};
    if(mode==2&&!legal)continue;
    if(!mode&&legal){
     auto f=d.arc(last,x);
     E.push_back({i64(preO)*d.j[x].p,3*u+2,f.s,f.r});
    }
    for(int i=G0.begin[u];i<G0.begin[u+1];i++){
     auto e=G0.E[i];int y=P.orig[G0.V[e.to].last];
     if(!y){if(mode)E.push_back({0,sink,0,0});continue;}
     if(!fits(y,count+1+(mode!=0))){++windowsCuts;continue;}
     if(!mode&&d.desc[x][y]){++dagCuts;continue;}
     const int to=e.to*3+(mode!=0);
     auto a=d.arc(job,y);
     E.push_back({e.c+(mode?i64(d.j[x].o)*d.j[y].p:0),to,a.s,a.r});++geometry;
    }
   }
  }
  begin[sink]=begin[sink+1]=E.size();bounded=true;
 }
};
struct Path{
 vector<Label>F,R;
 const Annex&G;
 bool complete=false,feeMode=false;
 explicit Path(const Annex&A):F(A.V.size()),R(F.size()),G(A){}
 template<class PriceFn>bool run(PriceFn h,double deadline=1e90){
  complete=feeMode=false;if(!G.bounded)return false;
  std::fill(F.begin(),F.end(),Label{});std::fill(R.begin(),R.end(),Label{});
  C origin={G.d.C0,G.d.Q,0};F[0]={h(origin),origin,-1};R[G.sink]={0,{},-1};
  for(int u=0;u<G.sink;u++)if(F[u].v>nil){
   if(!(u&511)&&double(std::clock())/CLOCKS_PER_SEC>=deadline)return false;
   for(int e=G.begin[u];e<G.begin[u+1];e++){
    auto a=G.E[e];auto q=F[u].v+h(a.q());
    if(q>F[a.to].v)F[a.to]={q,F[u].q+a.q(),u};
   }
  }
  for(int u=G.sink-1;u>=0;u--){
   if(!(u&511)&&double(std::clock())/CLOCKS_PER_SEC>=deadline)return false;
   for(int e=G.begin[u];e<G.begin[u+1];e++){
    auto a=G.E[e];if(R[a.to].v<=nil)continue;auto q=R[a.to].v+h(a.q());
    if(q>R[u].v)R[u]={q,R[a.to].q+a.q(),a.to};
   }
  }
  complete=true;return true;
 }
 bool fee(double until=1e90){feeMode=run([](C q){return -Price(q.c);},until);return feeMode;}
 vector<int>assemble(int u,int v)const{
  vector<int>w;
  for(int a=u;a>0;a=F[a].other)if(int x=G.V[a].last)w.push_back(x);
  w.push_back(0);std::reverse(w.begin(),w.end());
  for(int a=v;a>=0;a=R[a].other)if(int x=G.V[a].last)w.push_back(x);
  if(w.size()!=size_t(G.n+1))throw std::logic_error("one donor remapped physical stage does not have n actual jobs");
  return w;
 }
 vector<int>best()const{return !G.bounded||F[G.sink].v<=nil?vector<int>{}:assemble(F[G.sink].other,G.sink);}
 template<class Fn> Tables::Request port(std::pair<int,int>e,Fn h)const{
  Tables::Request Z;if(!complete)return Z;
  for(int u=1;u<G.sink;u++)if(G.V[u].last==e.first&&F[u].v>nil)for(int v=G.begin[u];v<G.begin[u+1];v++){
   auto a=G.E[v];
   if(G.V[a.to].last!=e.second||R[a.to].v<=nil)continue;
   auto z=F[u].v+h(a.q())+R[a.to].v;
   if(z>Z.v)Z={z,F[u].q+a.q()+R[a.to].q,u,a.to};
  }
  return Z;
 }
};
inline Exact exact(const Annex&G,const Path&Cost,std::pair<int,int>want={},int cap=70000,double stop=1e90){
 Exact X;if(!Cost.complete||!Cost.feeMode||&Cost.G!=&G||!G.bounded)return X;
 const int K=want.first?2:1;
 if(G.V.size()*K>1100000)return X;
 struct State{C c;int prev=-1,u=0;};
 vector<State>A{{{G.d.C0,G.d.Q,0},-1,0}};
 vector<vector<int>>F(G.V.size()*K);F[0]={0};
 int best=-1;
 auto dominance=[](C a,C b){return a.c<=b.c&&a.g>=b.g&&a.r<=b.r;};
 auto output=[&](bool okay){
  X.complete=okay&&X.precision;X.labels=A.size();
  if(best<0)return X;
  X.truth=A[best].c;X.found=true;
  for(int i=best;i>=0;i=A[i].prev)if(int x=G.V[A[i].u].last)X.w.push_back(x);
  X.w.push_back(0);std::reverse(X.w.begin(),X.w.end());
  auto u=G.d.assess(X.w);
  if(!u.legal||C{u.c,u.g,u.r}!=X.truth)throw std::logic_error("original true Annex nonlinear/fee replay");
  return X;
 };
 for(int u=0;u<G.sink;u++){
  if(!(u&511)&&double(std::clock())/CLOCKS_PER_SEC>=stop)return output(false);
  for(int m=0;m<K;m++)for(int q:F[u*K+m])for(int e=G.begin[u];e<G.begin[u+1];e++){
   auto a=G.E[e];if(Cost.R[a.to].v<=nil)continue;
   if(!(++X.seen&1023)&&double(std::clock())/CLOCKS_PER_SEC>=stop)return output(false);
   auto c=A[q].c+a.q();if(Price(c.c)-Cost.R[a.to].v>G.d.B){++X.feeCuts;continue;}
   int k=m||(want.first&&want==std::pair(G.V[u].last,G.V[a.to].last));
   if(a.to==G.sink&&k!=K-1)continue;
   auto&Q=F[a.to*K+k];
   if(std::any_of(Q.begin(),Q.end(),[&](int t){return dominance(A[t].c,c);})){++X.cuts;continue;}
   X.cuts+=std::erase_if(Q,[&](int t){return dominance(c,A[t].c);});
   if(A.size()>=size_t(cap))return output(false);
   int i=A.size();A.push_back({c,q,a.to});Q.push_back(i);
   if(a.to==G.sink){
    if(best<0)best=i;
    else{int s=fixedtruescore::compare(c,A[best].c,G.d.B);if(s==1)best=i;else if(s==2)X.precision=false;}
   }
  }
 }
 return output(true);
}
}
