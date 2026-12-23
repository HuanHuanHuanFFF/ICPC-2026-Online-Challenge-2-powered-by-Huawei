#pragma once
#include "CohortAdjacency.hpp"
namespace cohortmm {
using cohortadj::Big;using cohortadj::INF;using cohortadj::Gap;using cohortadj::ArcPrice;using cohortadj::Exterior;
using stablecohort::Graph;using stablecohort::Root;using stablecohort::Shape;using stablecohort::Constraint;using stablecohort::Bits;using stablecohort::W;using stablecohort::i64;using stablecohort::vector;
struct Major {
 Big constant=0;
 vector<Big> linear;
 bool validUpper=true;
 Big at(const Bits&S)const{Big z=constant;for(int x=1;x<int(linear.size());x++)if(S[x])z+=linear[x];return z;}
};
struct Output {
 bool complete=false,found=false;
 Bits subset,first;
 Big linearExact=0,quoted=0;
 int visits=0,scopes=0,xD=0,due=0,budget=0,wide=0;
 W word;
};
struct Model {
 const Graph&d;
 const Root&P;
 Shape Q;
 const int h,next,first,last;
 Constraint C;
 bool valid=true;
 W prior,where,alphabet;
 vector<i64>A;
 vector<cohortcut::Pair>B;
 i64 C0=0;
 Big weight=0,cross=0;
 ArcPrice price;
 Exterior outside;
 Model(const Graph&d,const Root&P,int t,int K,int h,int next,int first,int last,const W&priority,i64 H):d(d),P(P),
  Q(d,P,t,K,vector<i64>(d.n+1)),h(h),next(next),first(first),last(last),C{h,{},{}},where(d.n+1),A(d.n+1),weight(Big(500000)*H),
  price(d,Big(500000)*d.B,Big(H)*d.B),outside(Q,price){
  if(K<2||h<t-1||h>t-1+K||h>d.n||first<1||last<1||first>d.n||last>d.n||first==last||priority.size()!=size_t(d.n+1)||priority[0]||H<=0)
   throw std::invalid_argument("real fixed-order body clock, two actual endpoints and finite reference tangent");
  const bool hasRight=t+K-1<d.n;
  if(hasRight&&next&&(next<=h||next>d.n||next>h+K+1))throw std::invalid_argument("actual first retained right exterior pivot");
  if(!hasRight&&next)throw std::invalid_argument("no physical right seam at the end");
  C.yes[first]=C.yes[last]=true;
  if(hasRight&&next){
   for(int i=h+1;i<next;i++)C.yes[P.w[i]]=true;
   C.no[P.w[next]]=true;cross+=price(last,P.w[next]);
  }
  if(h)cross+=price(P.w[h],first);
  if(d.j[first].l>t||d.j[first].r<t||d.j[last].l>t+K-1||d.j[last].r<t+K-1)valid=false;
  valid&=Q.close(C,Q.left(h));
  // Actual body order is fully specified only relative to the other selected names.
  int i=0;for(int x:priority)if(x){
   if(x<1||x>d.n||where[x])throw std::invalid_argument("priority is a named whole permutation");
   where[x]=++i;
   if(x!=first&&x!=last)prior.push_back(x);
  }
  if(i!=d.n)throw std::invalid_argument("complete actual body order priority");
  where[first]=0;where[last]=d.n+1;
  for(int x:prior)if(!C.no[x])alphabet.push_back(x);
  const auto&D=P.w;
  C0=d.C0;
  for(int i=1;i<=d.n;i++){
   int x=D[i];const auto&j=d.j[x];
   C0+=P.O[i-1]*j.p;
   if(i<=h)A[x]=(P.O[h]-P.O[i])*j.p-(P.P[h]-P.P[i])*j.o;
   else A[x]=(P.P[i-1]-P.P[h])*j.o-(P.O[i-1]-P.O[h])*j.p;
   if(C.no[x])continue;
   for(int k=i+1;k<=d.n;k++){
    int y=D[k];if(C.no[y])continue;
    i64 w=i64(d.j[y].o)*j.p-i64(j.o)*d.j[y].p;
    i64 v=w*((where[x]>where[y])-((i<=h)==(k<=h)));
    if(v)B.push_back({x,y,v});
   }
  }
 }
 Big literalMajorPart(const Bits&S)const{
  if((S&C.no).any()||(S&C.yes)!=C.yes)throw std::invalid_argument("real original scope excludes/forces named tasks");
  i64 c=C0;Big b=cross;
  for(int x=1;x<=d.n;x++)if(S[x])c+=A[x];
  for(auto q:B)if(S[q.x]&&S[q.y])c+=q.fee;
  int last0=first;
  for(int x:alphabet)if(S[x])b+=price(last0,x),last0=x;
  return weight*c+b+price(last0,last);
 }
 Major over(const Bits&S,bool includeBodyPrice=true)const{
  if(!valid||(S&C.no).any()||(S&C.yes)!=C.yes)throw std::invalid_argument("reference belongs to fixed partial membership and original exterior pins");
  Major Z;Z.constant=weight*C0+cross;Z.linear.resize(d.n+1);
  for(int x=1;x<=d.n;x++)Z.linear[x]=weight*A[x];
  for(auto w:B){
   int x=w.x,y=w.y;Big c=weight*w.fee;
   if(C.yes[x])Z.linear[y]+=c;
   else if(C.yes[y])Z.linear[x]+=c;
   else if(c<0){
    if(S[x]||S[y])Z.constant-=c,Z.linear[x]+=c,Z.linear[y]+=c;
   }else{
    int k=!S[x]?x:!S[y]?y:std::min(x,y);
    Z.linear[k]+=c;
   }
  }
  if(!includeBodyPrice){Z.validUpper=false;return Z;}
  int n=alphabet.size();W idx{first};idx.insert(idx.end(),alphabet.begin(),alphabet.end());idx.push_back(last);
  Gap D(n,[&](int i,int j){return price(idx[i],idx[j]);});Z.constant+=D.base();
  vector<Big>range(n+2);
  for(int i=1;i<=n;i++){
   int witness=0;
   for(int j=i;j<=n;j++){
    const int x=idx[j];
    if(C.yes[x])break; // all current/future ranges contain a mandatory selection
    if(!witness&&S[x])witness=x;
    const auto a=D.gamma(i,j);
    if(a<0){
     if(!witness)Z.constant+=a,range[i]-=a,range[j+1]+=a;
    }else if(a>0){
     Z.constant+=a;Z.linear[witness?witness:idx[i]]-=a;
    }
   }
  }
  Big b=0;for(int i=1;i<=n;i++)Z.linear[idx[i]]+=(b+=range[i]);
  if(Z.at(S)!=literalMajorPart(S))throw std::logic_error("true fee and arbitrary fixed-priority original adj upper not touching current recruitment");
  return Z;
 }
 W word(const Bits&U)const{
  W z{0};
  for(int i=1;i<=h;i++)if(!U[P.w[i]])z.push_back(P.w[i]);
  z.push_back(first);for(int x:alphabet)if(U[x])z.push_back(x);z.push_back(last);
  for(int i=h+1;i<=d.n;i++)if(!U[P.w[i]])z.push_back(P.w[i]);
  return z;
 }
 Big actual(const tb::Meter&w)const{return weight*w.c+price.R*w.r-price.G*(w.g-d.Q);}
 Big outerLedger(const Bits&U)const{
  int prev=0;Big s=0;
  for(int i=1;i<=d.n;i++)if(!U[P.w[i]]){
   if(prev&&(i<=h)==(prev<=h))s+=price(P.w[prev],P.w[i]);
   if(!next&&prev<=h&&i>h)s+=price(last,P.w[i]);
   prev=i;
  }
  return s;
 }
 Bits insideStop(const W&w)const{
  Bits H;
  const int t=Q.t,K=Q.K;
  W pos(d.n+1);
  for(int i=t;i<t+K;i++)pos[w[i]]=i;
  for(int i=t;i<t+K;i++){
   int x=w[i];const auto&q=d.j[x];
   if(i>q.r){
    H[x]=true;for(int j=t;j<=q.r&&j<i;j++)H[w[j]]=true;
    return H;
   }
   if(i<q.l){
    H[x]=true;for(int j=t+K-1;j>=q.l&&j>i;j--)H[w[j]]=true;
    return H;
   }
   for(int y:q.pre)if(pos[y]>i){H[x]=H[y]=true;return H;}
  }
  return H;
 }
 Output choose(const Major&m,Constraint R={},int limit=72,double until=1e90)const{
  Output W;if(!valid){W.complete=true;return W;}
  const Bits L=Q.left(h);
  struct Node{Constraint p;cohortadj::ExactOutside a;uint32_t x;};
  auto cmp=[](const Node&a,const Node&b){return std::pair(a.a.cost,a.x)>std::pair(b.a.cost,b.x);};
  std::priority_queue<Node,vector<Node>,decltype(cmp)>queue(cmp);uint32_t serial=0;
  auto add=[&](Constraint c){
   c.h=h;c.yes|=C.yes;c.no|=C.no;
   if(!Q.close(c,L))return;
   auto a=outside.solve(c,m.linear,next?0:last);++W.scopes;
   if(a.ok)queue.push({c,std::move(a),serial++});
  };
  add(R);
  while(!queue.empty()){
   if(++W.visits>limit||double(std::clock())/CLOCKS_PER_SEC>=until)return W;
   auto q=queue.top();queue.pop();const auto&U=q.a.U;
   if(W.visits==1)W.first=U;
   auto [x,y]=Q.conflict(U,L);if(x){
    ++W.xD;auto a=q.p,b=q.p;a.no[x]=true;b.yes[x]=b.yes[y]=true;add(a);add(b);continue;
   }
   auto w=word(U);if(w.size()!=size_t(d.n+1))throw std::logic_error("actual fixed priority body geometry length");
   auto F=insideStop(w);if(F.any())++W.due;
   else{
    auto C=d.assess(w);const Big calc=literalMajorPart(U)+outerLedger(U);
    if(calc!=actual(C))throw std::logic_error("actual body/outer tangent ledger must be true even if budget invalid");
    if(C.legal){
     W.complete=W.found=true;W.subset=U;W.word=std::move(w);W.linearExact=calc;W.quoted=m.constant+q.a.cost;
     if(m.validUpper&&W.quoted<calc)throw std::logic_error("tight major ordinate signed inequality");
     return W;
    }
    ++W.budget;F=U;
   }
   auto a=q.p;for(int x=1;x<=d.n;x++)if(F[x]&&!a.yes[x]){auto b=a;b.no[x]=true;add(b);a.yes[x]=true;}
  }
  W.complete=true;return W;
 }
};
}
