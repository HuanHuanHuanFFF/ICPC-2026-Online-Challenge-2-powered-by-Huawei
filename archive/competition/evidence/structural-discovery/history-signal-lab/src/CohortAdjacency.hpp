#pragma once
#include "CohortFeeCut.hpp"
namespace cohortadj {
using cohortcut::Big;using cohortcut::Model;using stablecohort::Shape;using stablecohort::Constraint;using stablecohort::Bits;using stablecohort::W;using tb::i64;using tb::vector;
constexpr Big INF=Big(1)<<114;
class Gap {
 int n;
 vector<Big>A;
public:
 using Builder=std::function<Big(int,int)>;
 explicit Gap(int n,const Builder&w):n(n),A(size_t(n+2)*(n+2)){
  for(int i=0;i<=n;i++)for(int j=i+1;j<=n+1;j++)A[i*(n+2)+j]=w(i,j);
 }
 int size()const{return n;}
 Big arc(int i,int j)const{return A[i*(n+2)+j];}
 Big gamma(int i,int j)const{return arc(i-1,j+1)-arc(i,j+1)-arc(i-1,j)+arc(i,j);}
 Big base()const{Big out=0;for(int i=0;i<=n;i++)out+=arc(i,i+1);return out;}
 Big actual(const Bits&s)const{
  Big b=0;int last=0;
  for(int i=1;i<=n;i++)if(s[i])b+=arc(last,i),last=i;
  return b+arc(last,n+1);
 }
 bool antiMonge()const{for(int i=1;i<n;i++)for(int j=i+1;j<=n;j++)if(gamma(i,j)>0)return false;return true;}
 Big relaxed(const Bits&s,const Bits*ref=nullptr,int maxRun=INT_MAX)const{
  Big b=base();
  for(int i=1;i<=n;i++){
   int hits=0,older=0;
   for(int j=i;j<=n&&j-i+1<=maxRun;j++){
    hits+=s[j];older+=ref&&(*ref)[j];auto v=gamma(i,j);
    if(i==j||v<0){if(!hits)b+=v;}
    else if(ref&&!older)b+=v*(1-hits);
   }
  }
  return b;
 }
 // `id[local rank]` supplies each original task's binary selector.
 // Complement means the model selector takes away a kept exterior member.
 // Long maxRun clipping is exact only on assignments whose unselected runs fit.
 int extra(int maxRun=INT_MAX)const{
  int a=0;for(int i=1;i<=n;i++)a+=std::min(n-i,maxRun==INT_MAX?n-i:maxRun-1);return a;
 }
 Big lowerGraph(braidcut::Flow&F,int s,int t,int&next,const W&id,bool complement,const Bits*ref=nullptr,int maxRun=INT_MAX)const{
  if(id.size()!=size_t(n+1)||maxRun<1)throw std::invalid_argument("original sequence member identities and positive gap cap");
  Big b=base();vector<Big> lag(n+2);
  auto unary=[&](int x,Big c){if(c>=0)F.add(x,t,c);else F.add(s,x,-c),b+=c;};
  for(int i=1;i<=n;i++){
   const auto w=gamma(i,i);
   if(complement)unary(id[i],w);else b+=w,unary(id[i],-w);
   int prev=id[i];bool old=ref&&(*ref)[i];
   for(int j=i+1;j<=n&&j-i+1<=maxRun;j++){
    old|=ref&&(*ref)[j];
    const int q=next++;
    if(q>=int(F.G.size()))throw std::invalid_argument("need interval OR/AND auxiliary capacity");
    if(complement)F.add(q,prev,braidcut::INF),F.add(q,id[j],braidcut::INF);
    else F.add(prev,q,braidcut::INF),F.add(id[j],q,braidcut::INF);
    const auto w=gamma(i,j);
    if(w<0){
     if(complement)b+=w,F.add(s,q,-w);
     else b+=w,F.add(q,t,-w);
    }else if(w>0&&ref&&!old){
     if(complement){b+=w*(1-(j-i+1));lag[i]+=w;lag[j+1]-=w;}
     else{b+=w;lag[i]-=w;lag[j+1]+=w;}
    }
    prev=q;
   }
  }
  Big v=0;for(int i=1;i<=n;i++)if((v+=lag[i]))unary(id[i],v);
  return b;
 }
};
struct ExactOutside {
 bool ok=false;
 Big cost=0;
 Bits U;
};
struct ArcPrice{
 const tb::Graph&d;
 Big G=0,R=0;
 ArcPrice(const tb::Graph&d,Big G,Big R):d(d),G(G),R(R){}
 Big operator()(int x,int y)const{auto a=d.arc(x,y);return R*a.r-G*a.s;}
};
struct Exterior {
 const Shape&S;
 const ArcPrice&price;
 Exterior(const Shape&S,const ArcPrice&p):S(S),price(p){}
 ExactOutside solve(Constraint g,const vector<Big>&hire,int rightHeadFrom=0)const{
  const auto&d=S.d;const auto&P=S.old;
  if(hire.size()!=size_t(d.n+1)||g.h<0||g.h>d.n)throw std::invalid_argument("expected absolute stable exterior metadata");
  g.yes|=S.must;g.no|=S.never;if(g.h)g.no[P.w[g.h]]=true;
  if((g.yes&g.no).any())return {};
  const int K=S.K,n=d.n,t=S.t,h=g.h,k=h-(t-1),Z=K+1;
  if(k<0||k>K||(t==1&&h))return {};
  vector<Big>A(size_t(n+2)*Z,INF),sum(n+1);vector<int>N(n+1);
  vector<int16_t> pred(A.size(),-1);
  A[0]=0;
  for(int i=1;i<=n;i++)sum[i]=sum[i-1]+hire[P.w[i]],N[i]=N[i-1]+g.no[P.w[i]];
  for(int i=0;i<=n;i++)for(int u=0;u<=K;u++){
   const auto v=A[i*Z+u];if(v==INF)continue;
   for(int j=i+1;j<=n+1&&u+j-i-1<=K;j++){
    int c=u+j-i-1;
    if(N[j-1]!=N[i])break;
    if(j==n+1){if(c!=K)continue;}
    else{
     int x=P.w[j],before=j-c,day=before+(j>h?K:0);
     if(g.yes[x]||((before<t)!=(j<=h))||(j==h&&c!=k)||day<d.j[x].l||day>d.j[x].r)continue;
    }
    Big w=v+sum[j-1]-sum[i];
    if(i&&j<=n&&((i<=h)==(j<=h)))w+=price(P.w[i],P.w[j]);
    if(rightHeadFrom&&j<=n&&i<=h&&j>h)w+=price(rightHeadFrom,P.w[j]);
    int idx=j*Z+c;
    if(w<A[idx])A[idx]=w,pred[idx]=i;
   }
  }
  ExactOutside R;
  R.cost=A[(n+1)*Z+K];if(R.cost==INF)return R;
  R.ok=true;
  for(int j=n+1,c=K;j;){
   int i=pred[j*Z+c];if(i<0)throw std::logic_error("chain kept-jump reconstruction");
   for(int k=i+1;k<j;k++)R.U[P.w[k]]=1,--c;
   j=i;
  }
  if(int(R.U.count())!=K||(R.U&g.yes)!=g.yes||(R.U&g.no).any())throw std::logic_error("actual external protected memberships");
  return R;
 }
};
struct Whole{
 bool ok=false;
 Big value=0;
 Bits Z;
};
struct Tangent {
 const Model&M;
 const Shape&Q;
 const tb::Graph&d;
 Big fee=0,H=0;
 ArcPrice price;
 Exterior outside;
 vector<Big>body;
 Big ports=0;
 Tangent(const Model&m,i64 h,bool incoming=false):M(m),Q(m.Q),d(m.Q.d),fee(Big(500000)*h),H(h),price(d,Big(500000)*d.B,Big(h)*d.B),outside(Q,price),body(d.n+1){
  if(h<=0)throw std::invalid_argument("positive reference actual quality for concave tangent");
  Big l=INF,r=INF;
  for(int x=1;x<=d.n;x++)if(!M.proto.no[x]){
   for(int y=1;y<=d.n;y++)if(y!=x){
    const int a=incoming?y:x,b=incoming?x:y;
    if(!M.proto.no[y]&&d.possible(a,b))body[x]=std::min(body[x],price(a,b));
    if(!M.proto.yes[y]){
     if(M.L[y]&&d.possible(y,x))l=std::min(l,price(y,x));
     if(!M.L[y]&&d.possible(x,y))r=std::min(r,price(x,y));
    }
   }
  }
  // Zero is also a safe lower than any unavailable/positive boundary;
  // if true side count is zero, that physical seam does not exist.
  if(Q.t>1)ports+=std::min<Big>(0,l);
  if(Q.t+Q.K-1<d.n)ports+=std::min<Big>(0,r);
  for(auto[x,y]:Q.seams)body[incoming?y:x]=price(x,y);
 }
 Whole cut(const vector<Big>&lambda)const{
  if(!M.consistent)return {};
  if(lambda.size()!=size_t(d.n+1))throw std::invalid_argument("wide actual tangent dual length");
  const auto&g=M.proto;const int s=0,t=d.n+1;braidcut::Flow N(d.n+2);
  Big base=fee*M.C0+ports;vector<Big>A(d.n+1);
  for(int x=1;x<=d.n;x++)A[x]=fee*M.A[x]+body[x]+lambda[x];
  for(auto w:M.B){
   int a=w.x,b=w.y;Big c=fee*w.fee;if(g.no[a]||g.no[b])continue;
   if(g.yes[a])A[b]+=c;
   else if(g.yes[b])A[a]+=c;
   else A[a]+=c,N.add(a,b,-c);
  }
  for(int x=1;x<=d.n;x++){
   if(g.yes[x])base+=A[x],N.add(s,x,braidcut::INF);
   else if(g.no[x])N.add(x,t,braidcut::INF);
   else if(A[x]>=0)N.add(x,t,A[x]);
   else base+=A[x],N.add(s,x,-A[x]);
   for(int y:d.j[x].suc)if(M.L[x]&&M.L[y])N.add(x,y,braidcut::INF);
    else if(!M.L[x]&&!M.L[y])N.add(y,x,braidcut::INF);
  }
  auto c=N.cut(s,t);if(c>=braidcut::INF)return {};
  Whole w;w.ok=true;w.value=base+c;
  Big exact=ports;
  for(int x=1;x<=d.n;x++)if(N.dep[x]>=0)w.Z[x]=true,exact+=lambda[x]+body[x];
  exact+=fee*M.value(w.Z);
  if(!M.cutLegal(w.Z,g)||exact!=w.value)throw std::logic_error("whole tangent fee/body-degree cut ledger");
  return w;
 }
 struct Dual{
  bool ok=false,equal=false,impossibleShape=false;
  Big value=0;
  Bits cut,ext;
 };
 Dual dual(const vector<Big>&w)const{
  const auto C=cut(w);if(!C.ok)return {false,false,true,0,{},{}};
  auto X=w;for(auto&x:X)x=-x;
  const auto t=outside.solve(M.proto,X);if(!t.ok)return {false,false,true,0,{},{}};
  return {true,t.U==C.Z,false,C.value+t.cost,C.Z,t.U};
 }
 Big actual(const tb::Meter&w)const{return fee*w.c+price.R*w.r-price.G*(w.g-d.Q);}
};
}
