#pragma once
#include "MultiCohortLoom.hpp"
#include "PastIslandEnvelope.hpp"
namespace floatingco{
using multico::ArcPrice;using multico::Big;using multico::Bits;using multico::Dock;using multico::W;
using tb::Graph;using tb::Root;using tb::i64;using tb::vector;
struct Req{
 Bits yes,no;
 W low,high; // only for a task kept outside; restrict from original conflict.
};
struct Layout{
 const Graph&d;
 const Root&P;
 vector<Dock>A;
 W target,slot,phase,radix;
 Bits yes,no;
 bool compatible=true;
 int K=0,span=1;
 Layout(const Graph&d,const Root&p,vector<Dock>T,W U,Bits a={},Bits b={}):d(d),P(p),A(std::move(T)),target(std::move(U)),slot{0},phase(d.n+1),radix(A.size()),yes(a),no(b){
  if(A.empty()||A.size()>9||target.size()!=size_t(d.n+1)||yes[0]||no[0])throw std::invalid_argument("finite true calendar phases and original role nomination");
  int end=0;
  for(int g=0;g<int(A.size());g++){
   auto&q=A[g];if(q.k<1||q.k>9||q.t<=end||q.t+q.k-1>d.n||span>400000/(q.k+1))throw std::invalid_argument("disjoint true intervals/finite card product");
   for(int j=end+1;j<q.t;j++)slot.push_back(j),phase[j]=g*2;
   for(int j=q.t;j<q.t+q.k;j++)phase[j]=g*2+1;
   end=q.t+q.k-1;K+=q.k;radix[g]=span;span*=q.k+1;
  }
  for(int t=end+1;t<=d.n;t++)slot.push_back(t),phase[t]=2*A.size();
  for(int x=1;x<=d.n;x++){
   int g=target[x];if(g<0){no[x]=true;continue;}
   if(g>=int(A.size()))throw std::invalid_argument("one valid nominated cohort per original identity");
   const auto&a=A[g];if(d.j[x].r<a.t||d.j[x].l>a.t+a.k-1)no[x]=true;
  }
  compatible=(yes&no).none();
 }
 multico::Chart solve(const Req&Q,const vector<Big>&fee,const ArcPrice&seams,int cap=400000,double until=1e90)const{
  multico::Chart Z;Z.complete=true;
  if(fee.size()!=size_t(d.n+1)||Q.low.size()!=size_t(d.n+1)||Q.high.size()!=Q.low.size())throw std::invalid_argument("scoped outside physical labels");
  const Bits taking=yes|Q.yes,keep=no|Q.no;
  if(!compatible||(taking&keep).any())return Z;
  const int n=d.n,k=A.size();W count(span);
  for(int s=0;s<span;s++)for(int g=0;g<k;g++)count[s]+=s/radix[g]%(A[g].k+1);
  struct Node{Big v;int code,prev,pos;};
  vector<Node>X{{0,0,-1,0}};vector<std::unordered_map<int,int>>L(n+2);L[0][0]=0;
  for(int i=0;i<=n&&Z.complete;i++)for(auto[s,x]:L[i]){
   if(!(++Z.visits&127)&&double(std::clock())/CLOCKS_PER_SEC>=until){Z.complete=false;break;}
   auto o=X[x];int code=s,from=i-count[s],c=count[s];Big q=o.v;
   for(int j=i+1;j<=n+1;j++){
    if(j>i+1){int x=P.w[j-1],g=target[x];if(g<0||keep[x]||code/radix[g]%(A[g].k+1)==A[g].k)break;
     code+=radix[g];++c;q+=fee[x];
    }
    Big z=q;
    if(j<=n){
     int u=P.w[j],b=j-c;
     if(taking[u]||b<1||b>=int(slot.size()))continue;
     const int t=slot[b];
     if(t<std::max(d.j[u].l,Q.low[u])||t>std::min(d.j[u].r,Q.high[u]))continue;
     if(i&&slot[from]+1==t)z+=seams(P.w[i],u);
    }else if(code!=span-1)continue;
    ++Z.jumps;
    auto k=L[j].find(code);
    if(k==L[j].end()){
     L[j][code]=X.size();X.push_back({z,code,x,j});if(int(X.size())>=cap){Z.complete=false;break;}
    }else if(z<X[k->second].v)X[k->second].v=z,X[k->second].prev=x;
   }
  }
  Z.labels=X.size();auto u=L[n+1].find(span-1);if(u==L[n+1].end())return Z;
  Z.found=true;Z.price=X[u->second].v;
  for(int r=u->second;r>0;){
   int j=X[r].pos,i=X[X[r].prev].pos;
   for(int q=i+1;q<j;q++)Z.selected[P.w[q]]=true;
   r=X[r].prev;
  }
  if(int(Z.selected.count())!=K||(Z.selected&taking)!=taking||(Z.selected&keep).any())throw std::logic_error("actual living physical member reconstruction");
  return Z;
 }
 W actualOutside(const Bits&U)const{
  W seat(d.n+1);int b=0;
  for(int i=1;i<=d.n;i++)if(int x=P.w[i];!U[x]){
   if(++b>=int(slot.size()))throw std::invalid_argument("real cohort uses declared count");
   seat[x]=slot[b];
  }
  if(b+1!=int(slot.size()))throw std::invalid_argument("must use every actual remaining exterior position");
  return seat;
 }
 std::pair<int,int> conflict(const Bits&U,const W&seat)const{
  W role(d.n+1);
  for(int x=1;x<=d.n;x++)role[x]=U[x]?2*target[x]+1:phase[seat[x]];
  for(int x=1;x<=d.n;x++)for(int y:d.j[x].suc)if(role[x]>role[y])return {x,y};
  return {};
 }
 multico::Whole fill(const Bits&U,const vector<vector<std::pair<int,int>>>&literal={},double until=1e90,int cap=120000)const{
  auto p=actualOutside(U);if(conflict(U,p).first){multico::Whole w;w.complete=true;return w;}
  auto v=A;int h=0,g=0;
  for(int i=1;i<=d.n&&g<int(v.size());i++)if(int x=P.w[i];!U[x]){
   while(g<int(v.size())&&p[x]>=v[g].t)v[g++].h=h;
   h=i;
  }
  while(g<int(v.size()))v[g++].h=h;
  multico::Layout M(d,P,v,target,yes,no);
  return M.fill(U,literal,until,cap);
 }
 struct Found{
  bool complete=false,found=false;int visited=0,tasks=0,outsideRole=0,insidePair=0,Cfail=0,clipped=0;
  Bits first,selected;
  Big nominee=0;
  W word;
 };
 Found choose(const vector<Big>&fee,const ArcPrice&sp,const vector<vector<std::pair<int,int>>>&literal={},int limit=90,int cap=400000,double until=1e90)const{
  Found F;
  struct Item{Req q;multico::Chart w;int id=0;};
  auto cmp=[](const Item&a,const Item&b){return std::pair(a.w.price,a.id)>std::pair(b.w.price,b.id);};
  std::priority_queue<Item,vector<Item>,decltype(cmp)> Q(cmp);int serial=0;bool clipped=false;
  auto add=[&](Req q){
   if(clipped)return;
   auto r=solve(q,fee,sp,cap,until);++F.tasks;
   if(!r.complete){clipped=true;++F.clipped;return;}
   if(r.found)Q.push({std::move(q),std::move(r),serial++});
  };
  add({yes,no,W(d.n+1,1),W(d.n+1,d.n)});
  while(!Q.empty()&&!clipped){
   if(++F.visited>limit||double(std::clock())/CLOCKS_PER_SEC>=until)return F;
   auto q=Q.top();Q.pop();const auto&U=q.w.selected;
   if(F.visited==1)F.first=U;
   const auto seat=actualOutside(U);auto[x,y]=conflict(U,seat);
   if(x){
    if(U[x]&&U[y]){
     ++F.insidePair;auto a=q.q,b=q.q;a.no[x]=true;b.yes[x]=true;b.no[y]=true;add(a);add(b);
    }else if(U[x]){
     ++F.outsideRole;auto a=q.q,b=q.q,c=q.q;a.no[x]=true;b.yes[x]=b.yes[y]=true;
     c.yes[x]=c.no[y]=true;c.low[y]=std::max(c.low[y],A[target[x]].t+A[target[x]].k);add(a);add(b);add(c);
    }else if(U[y]){
     ++F.outsideRole;auto a=q.q,b=q.q,c=q.q;a.no[y]=true;b.yes[y]=b.yes[x]=true;
     c.yes[y]=c.no[x]=true;c.high[x]=std::min(c.high[x],A[target[y]].t-1);add(a);add(b);add(c);
    }else throw std::logic_error("exterior relative P real original D order inherited");
    continue;
   }
   auto s=fill(U,literal,until,cap);if(!s.complete)return F;
   if(s.found){F.found=F.complete=true;F.selected=U;F.nominee=q.w.price;F.word=std::move(s.w);return F;}
   ++F.Cfail;
   auto a=q.q;for(int x=1;x<=d.n;x++)if(U[x]&&!a.yes[x]&&!yes[x]){auto b=a;b.no[x]=true;add(b);a.yes[x]=true;}
  }
  F.complete=!clipped;return F;
 }
};
}
