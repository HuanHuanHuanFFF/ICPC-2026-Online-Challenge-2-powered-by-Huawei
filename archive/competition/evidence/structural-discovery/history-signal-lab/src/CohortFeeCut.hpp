#pragma once
#include "StableCohort.hpp"
#include "BraidCuts.hpp"
namespace cohortcut {
using stablecohort::Shape;using stablecohort::Constraint;using stablecohort::Bits;using stablecohort::Exterior;
using stablecohort::i64;using stablecohort::INF;using stablecohort::W;using stablecohort::vector;
using Big=braidcut::W;
struct Pair{int x=0,y=0;i64 fee=0;};
struct Quoted{bool ok=false;i64 value=0;Bits U;};
struct Dual{
 bool available=false,common=false,noCommon=false;
 i64 bound=0;Bits low,outer;
};
struct Coord{
 bool bothFinite=false,provedEmpty=false;
 i64 old=0,now=0,left=0,right=0;
};
struct Model{
 const Shape&Q;
 const int h;
 const Bits L;
 Constraint proto;
 bool consistent=false;
 i64 C0=0;
 vector<i64>A;
 vector<Pair>B;
 explicit Model(const Shape&s,int h0):Q(s),h(h0),L(s.left(h)),proto{h,s.must,s.never},A(s.d.n+1){
  if(h<Q.t-1||h>Q.t-1+Q.K||h>Q.d.n||(Q.t==1&&h))throw std::invalid_argument("actual stable candidate old boundary");
  const auto&d=Q.d;const auto&P=Q.old;
  consistent=Q.close(proto,L);
  C0=d.C0;for(int i=1;i<=d.n;i++)C0+=P.O[i-1]*d.j[P.w[i]].p;
  for(int i=1;i<=d.n;i++){
   int x=P.w[i];const auto&j=d.j[x];
   if(i<=h)A[x]=(P.O[h]-P.O[i])*j.p-(P.P[h]-P.P[i])*j.o;
   else A[x]=(P.P[i-1]-P.P[h])*j.o-(P.O[i-1]-P.O[h])*j.p;
   for(int k=i+1;k<=d.n;k++){
    int y=P.w[k];i64 df=i64(d.j[y].o)*j.p-i64(j.o)*d.j[y].p;
    i64 w=std::min<i64>(0,df)-((i<=h)==(k<=h)?df:0);
    if(w>0)throw std::logic_error("unknown cohort min true fee weight must be submodular");
    if(w)B.push_back({x,y,w});
   }
  }
 }
 i64 value(const Bits&z,const vector<i64>&price={})const{
  i64 result=C0;
  for(int x=1;x<=Q.d.n;x++)if(z[x])result+=A[x]+(price.empty()?0:price[x]);
  for(auto a:B)if(z[a.x]&&z[a.y])result+=a.fee;
  return result;
 }
 W build(const Bits&z,const W&body)const{
  if(body.size()!=z.count())throw std::invalid_argument("selected actual ids and literal body must agree");
  Bits S;for(int x:body){if(S[x]||!z[x])throw std::invalid_argument("literal real order of member set");S[x]=true;}
  W v{0};for(int i=1;i<=h;i++)if(!z[Q.old.w[i]])v.push_back(Q.old.w[i]);
  v.insert(v.end(),body.begin(),body.end());
  for(int i=h+1;i<=Q.d.n;i++)if(!z[Q.old.w[i]])v.push_back(Q.old.w[i]);
  return v;
 }
 W smith(const Bits&z)const{
  W v;for(int i=1;i<=Q.d.n;i++)if(z[i])v.push_back(i);
  std::sort(v.begin(),v.end(),[&](int a,int b){const auto&x=Q.d.j[a];const auto&y=Q.d.j[b];
   i64 c=i64(x.o)*y.p-i64(y.o)*x.p;return c?c<0:a<b;
  });
  return v;
 }
 i64 literal(const W&w)const{
  i64 fee=Q.d.C0,O=0;
  for(int i=1;i<int(w.size());i++){
   auto&j=Q.d.j[w[i]];fee+=O*j.p;O+=j.o;
  }
  return fee;
 }
 bool cutLegal(const Bits&w,const Constraint&g)const{
  if((g.yes&w)!=g.yes||(g.no&w).any())return false;
  for(int x=1;x<=Q.d.n;x++)if(w[x]&&(Q.imply(x,L)&~w).any())return false;
  return true;
 }
 Quoted optimal(const vector<i64>&l={},int pin=0,int on=0)const{
  if(!consistent)return {};
  const int n=Q.d.n,S=0,T=n+1;
  if(!l.empty()&&l.size()!=size_t(n+1))throw std::invalid_argument("membership price length");
  auto u=proto;
  if(pin){
   if(on)u.yes[pin]=true,u.yes|=Q.imply(pin,L);
   else u.no[pin]=true,u.no|=L[pin]?(Q.d.anc[pin]&L):(Q.d.desc[pin]&~L);
  }
  if((u.yes&u.no).any())return {};
  braidcut::Flow N(n+2);vector<Big>a(n+1);Big base=C0;
  for(int x=1;x<=n;x++)a[x]=A[x]+Big(l.empty()?0:l[x]);
  for(auto f:B){
   int x=f.x,y=f.y;
   if(u.no[x]||u.no[y])continue;
   if(u.yes[x])a[y]+=f.fee;
   else if(u.yes[y])a[x]+=f.fee;
   else{
    a[x]+=f.fee;N.add(x,y,-Big(f.fee));
   }
  }
  for(int x=1;x<=n;x++){
   if(u.yes[x])base+=a[x],N.add(S,x,braidcut::INF);
   else if(u.no[x])N.add(x,T,braidcut::INF);
   else if(a[x]>=0)N.add(x,T,a[x]);
   else base+=a[x],N.add(S,x,-a[x]);
  }
  const auto&d=Q.d;
  for(int x=1;x<=n;x++)for(int y:d.j[x].suc)if(L[x]&&L[y])N.add(x,y,braidcut::INF);
   else if(!L[x]&&!L[y])N.add(y,x,braidcut::INF);
  const auto c=N.cut(S,T);
  if(c>=braidcut::INF)return {};
  Bits pick;for(int x=1;x<=n;x++)pick[x]=N.dep[x]>=0;
  const auto exact=value(pick,l);
  if(!cutLegal(pick,u)||Big(exact)!=base+c||literal(build(pick,smith(pick)))+(exact-value(pick))!=exact)
   throw std::logic_error("true physical fee mincut must reconstruct exactly");
  return {true,exact,pick};
 }
 Exterior outside(const vector<i64>&l,int pin=0,int on=0)const{
  if(!consistent)return {};
  Shape H=Q;auto u=proto;
  for(int x=1;x<=Q.d.n;x++)H.hire[x]=-l[x];
  if(pin)(on?u.yes:u.no)[pin]=true;
  return H.lower(u);
 }
 Dual eval(const vector<i64>&l)const{
  Dual d;const auto a=optimal(l);const auto b=outside(l);
  if(!a.ok||!b.legal){d.noCommon=true;return d;}
  d.available=true;d.low=a.U;d.outer=b.picked;
  d.common=d.low==d.outer;d.bound=a.value+b.nomination;return d;
 }
 Coord turn(vector<i64>&l,int x)const{
  if(x<1||x>Q.d.n)throw std::invalid_argument("coordinate original identity");
  auto a=optimal(l,x,0),b=optimal(l,x,1);auto c=outside(l,x,0),d=outside(l,x,1);
  Coord z;
  if(!(a.ok&&b.ok&&c.legal&&d.legal)){
   z.provedEmpty=(!a.ok&&!d.legal)||(!b.ok&&!c.legal)||(!a.ok&&!b.ok)||(!c.legal&&!d.legal);
   return z;
  }
  z.bothFinite=true;
  z.left=a.value-(b.value-l[x]);z.right=(d.nomination+l[x])-c.nomination;
  z.old=std::min(a.value,b.value)+std::min(c.nomination,d.nomination);
  const auto low=std::min(z.left,z.right),hi=std::max(z.left,z.right);
  const auto p=std::clamp(l[x],low,hi);
  const auto shift=p-l[x];z.now=std::min(a.value,b.value+shift)+std::min(c.nomination,d.nomination-shift);
  if(z.now<z.old)throw std::logic_error("concave coordinate dual exact point must never worsen");
  l[x]=p;return z;
 }
};
}
