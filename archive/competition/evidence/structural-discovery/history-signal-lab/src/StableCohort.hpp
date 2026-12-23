#pragma once
#include "FlexibleTrains.hpp"
namespace stablecohort{
using flextrain::Graph;using flextrain::Root;using flextrain::Group;using flextrain::Work;using flextrain::C;using flextrain::W;using flextrain::i64;using flextrain::vector;
using Bits=std::bitset<tb::MAXN>;
constexpr i64 INF=LLONG_MAX/4;
struct Completion{
 bool complete=false,found=false;
 C metrics;
 W w;
 int bodies=0;
};
struct Constraint{
 int h=0;
 Bits yes,no;
};
struct Exterior{
 bool legal=false;
 Bits picked;
 i64 nomination=0;
};
struct Search{
 bool complete=false,found=false;
 bool cheapestCertified=false;
 i64 price=INF;
 int contextH=-1;
 Bits set,firstPicked;
 W w;
 C value;
 int nodes=0,dp=0,recruitConflicts=0,emptyBody=0,bodyBudget=0,badHall=0,labels=0,relaxedNodes=0;
};
struct Shape{
 const Graph&d;const Root&old;const int t,K;
 vector<i64> hire;
 Bits must,never;
 vector<std::pair<int,int>> seams;
 vector<Bits>A,R;
 Shape(const Graph&g,const Root&p,int at,int quota,vector<i64>price,Bits Y={},Bits N={},vector<std::pair<int,int>>s={}):
  d(g),old(p),t(at),K(quota),hire(std::move(price)),must(Y),never(N),seams(std::move(s)),A(d.n+1),R(d.n+1){
  if(t<1||K<1||K>9||t+K-1>d.n||hire.size()!=size_t(d.n+1)||old.w.size()!=size_t(d.n+1))
   throw std::invalid_argument("left actual slot, quota 1..9, valid earlier task ranks and price");
  for(int x=1;x<=d.n;x++){
   if(hire[x]<-INF/(d.n+1)||hire[x]>INF/(d.n+1))throw std::invalid_argument("must not overflow summed hire");
   if(d.j[x].l>=t&&d.j[x].r<=t+K-1)must[x]=true;
   if(d.j[x].r<t||d.j[x].l>t+K-1)never[x]=true;
   for(int y:d.j[x].pre)if(old.pos[y]>=old.pos[x])throw std::invalid_argument("original old rank must be a topological order");
   A[old.pos[x]]=d.anc[x];R[old.pos[x]]=d.desc[x];
  }
  for(auto[x,y]:seams){
   if(x<1||y<1||x>d.n||y>d.n||x==y)throw std::invalid_argument("named requested original edge endpoints");
   must[x]=must[y]=true;
  }
  if(must[0]||never[0])throw std::invalid_argument("cohort has no sentinel job");
 }
 Bits left(int h)const{Bits z;for(int i=1;i<=h;i++)z[old.w[i]]=true;return z;}
 Bits imply(int x,const Bits&L)const{return L[x]?(d.desc[x]&L):(d.anc[x]&~L);}
 bool close(Constraint&z,const Bits&L)const{
  if(z.h)z.no[old.w[z.h]]=true;
  z.yes|=must;z.no|=never;
  // Endpoint restrictions here are for recruitment, not extra original DAG.
  const Bits Y=z.yes,N=z.no;
  for(int x=1;x<=d.n;x++){
   if(Y[x])z.yes|=imply(x,L);
   if(N[x])z.no|=L[x]?(d.anc[x]&L):(d.desc[x]&~L);
  }
  if((z.yes&z.no).any()||int(z.yes.count())>K)return false;
  int q=z.h-(t-1),yesL=(z.yes&L).count(),yesR=z.yes.count()-yesL;
  return yesL<=q&&yesR<=K-q;
 }
 Exterior lower(const Constraint&z)const{
  Exterior a;
  if((z.yes&z.no).any())return a;
  const int n=d.n,k=z.h-(t-1),width=K+1;
  vector<i64>D(size_t(n+1)*width,INF);D[0]=0;
  vector<uint8_t>U(D.size());
  auto update=[&](int i,int u,i64 v,int take){
   size_t q=size_t(i)*width+u;
   if(i==z.h&&u!=k)return;
   if(D[q]>v)D[q]=v,U[q]=take;
  };
  if(!z.h&&k)return a;
  for(int i=1;i<=n;i++){
   int x=old.w[i];auto&w=d.j[x];
   for(int u=0;u<=K&&u<i;u++){
    auto v=D[size_t(i-1)*width+u];if(v==INF)continue;
    int l=i-u,day=l;
    if(i>z.h)day+=K;
    if(!z.yes[x]&&((l<t)==(i<=z.h))&&w.l<=day&&day<=w.r)update(i,u,v,0);
    if(!z.no[x]&&u<K)update(i,u+1,v+hire[x],1);
   }
  }
  a.nomination=D[size_t(n)*width+K];
  if(a.nomination==INF)return a;
  for(int i=n,u=K;i>=1;i--)if(U[size_t(i)*width+u])a.picked[old.w[i]]=true,--u;
  if(int(a.picked.count())!=K)throw std::logic_error("exterior calendar membership count mismatch");
  a.legal=true;return a;
 }
 std::pair<int,int> conflict(const Bits&U,const Bits&L)const{
  for(int i=1;i<=d.n;i++)if(U[old.w[i]]){
   const int x=old.w[i];Bits z=(L[x]?(R[i]&L):(A[i]&~L))&~U;
   for(int y=1;y<=d.n&&z.any();y++)if(z[y])return {x,y};
  }
  return {};
 }
 Bits internalHall(const Bits&S)const{
  Bits witness;
  int k=K+1;
  for(int a=t;a<t+K;a++)for(int b=a;b<t+K;b++){
   if(b-a+2>=k)continue;
   Bits z;int count=0;
   for(int x=1;x<=d.n&&count<b-a+2;x++)if(S[x]&&std::max(d.j[x].l,t)>=a&&std::min(d.j[x].r,t+K-1)<=b)
    z[x]=true,++count;
   if(count==b-a+2)k=count,witness=z;
  }
  return witness;
 }
 Completion completeBody(const Bits&S,int cap,double until,bool originalBudget=true,bool fixedOrder=false,const vector<W>*authored=nullptr)const{
  W body,sideL,sideR;int q=0;
  for(int i=1;i<=d.n;i++){
   int x=old.w[i];
   if(S[x])body.push_back(x);
   else if(++q<t)sideL.push_back(x);
   else sideR.push_back(x);
  }
  if(int(body.size())!=K||int(sideL.size())!=t-1)throw std::logic_error("scope is fixed actual left time and cohort width");
  Group G(d,body);
  Completion result;
  for(auto [a,b]:seams)if(!G.lock(a,b)){result.complete=true;return result;}
  Work J;J.bCap=cap;J.until=until;
  if(authored?!G.fixed(d,*authored,nullptr,J):(fixedOrder?!G.fixed(d,{body},nullptr,J):!G.build(d,nullptr,J)))return result;
  result.complete=true;result.bodies=G.at(t).size();
  C cost{d.C0,d.Q,0};int last=0;int O=0;
  auto extend=[&](const W&v){
   for(int x:v){auto a=d.arc(last,x);cost.g+=a.s;cost.r+=a.r;
    cost.c+=i64(O)*d.j[x].p;O+=d.j[x].o;last=x;
   }
  };
  extend(sideL);cost.c+=i64(O)*G.P;O+=G.O;
  int from=last,to=sideR.empty()?0:sideR[0];last=0;extend(sideR);
  double best=-1.;
  for(auto b:G.at(t)){
   auto a=d.arc(from,G.x[b.first]),v=d.arc(G.x[b.last],to);
   const C c=cost+b.c+C{0,i64(a.s)+v.s,i64(a.r)+v.r};
   if(originalBudget&&c.c>d.B)continue;
   double den=d.Q+100000.*(d.n-1);
   double score=100.*(den?c.g/den:1.)*std::exp(-double(c.c)/d.B-.000002*c.r);
   if(score>best){
    result.found=true;result.metrics=c;best=score;
    auto q=G.decode(b.body);result.w={0};result.w.insert(result.w.end(),sideL.begin(),sideL.end());
    result.w.insert(result.w.end(),q.begin(),q.end());result.w.insert(result.w.end(),sideR.begin(),sideR.end());
   }
  }
  if(result.found){
   auto c=d.assess(result.w);
   if((originalBudget&&!c.legal)||c.c!=result.metrics.c||c.g!=result.metrics.g||c.r!=result.metrics.r)throw std::logic_error("complete actual cohort score/account/final validation");
   for(auto[x,y]:seams){Root r(d,result.w);if(r.suc[x]!=y)throw std::logic_error("genuine requested original arc missing in complete draft");}
  }
  return result;
 }
 Search pick(int nodeLimit=64,double until=1e90,int groupCap=24000,bool fixedOrder=false)const{
  Search R;
  if(int(must.count())>K||(must&never).any()){R.complete=true;return R;}
  struct Entry{Constraint c;Exterior x;int serial;};
  auto cmp=[](const Entry&a,const Entry&b){return std::tie(a.x.nomination,a.serial)>std::tie(b.x.nomination,b.serial);};
  std::priority_queue<Entry,vector<Entry>,decltype(cmp)> queue(cmp);
  int serial=0;
  vector<Bits>D(d.n+1);for(int h=t-1;h<=std::min(d.n,t-1+K);h++)D[h]=left(h);
  auto add=[&](Constraint c){
   if(!close(c,D[c.h]))return;
   auto r=lower(c);++R.dp;
   if(r.legal)queue.push({std::move(c),std::move(r),serial++}),++R.relaxedNodes;
  };
  for(int h=t-1;h<=std::min(d.n,t-1+K);h++){
   if(t==1&&h)break;
   add({h,must,never});
  }
  while(!queue.empty()){
   const auto J=queue.top();queue.pop();
   if(++R.nodes>nodeLimit||double(std::clock())/CLOCKS_PER_SEC>=until)return R;
   if(R.nodes==1)R.firstPicked=J.x.picked;
   const Bits&s=J.x.picked;const Bits&L=D[J.c.h];
   auto [x,y]=conflict(s,L);
   if(x){
    ++R.recruitConflicts;
    auto a=J.c,b=J.c;a.no[x]=true;b.yes[x]=b.yes[y]=true;
    add(a);add(b);continue;
   }
   Bits F=internalHall(s);
   if(F.any())++R.badHall;
   else{
    const auto w=completeBody(s,groupCap,until,true,fixedOrder);
    if(!w.complete)return R;
    R.labels+=w.bodies;
    if(w.found){
     R.found=R.complete=R.cheapestCertified=true;
     R.set=s;R.w=w.w;R.value=w.metrics;R.price=J.x.nomination;R.contextH=J.c.h;return R;
    }
    if(w.bodies)++R.bodyBudget;else ++R.emptyBody;
    F=s;
   }
   // Any feasible sibling drops at least one named member of F.
   // Prefix inclusions make these subspaces mutually disjoint.
   auto a=J.c;
   for(int x=1;x<=d.n;x++)if(F[x]&&!a.yes[x]){
    auto b=a;b.no[x]=true;add(b);a.yes[x]=true;
   }
  }
  R.complete=true;return R;
 }
};
}
