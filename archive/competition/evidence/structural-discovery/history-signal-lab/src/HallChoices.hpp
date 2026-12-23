#pragma once
#include "OrderedWordTrain.hpp"
namespace hallchoices {
using tb::Graph;using tb::Root;using tb::vector;using tb::i64;using orderedtrain::Train;
struct Slack{
 const int n;
 vector<int>minimum,lazy;
 explicit Slack(const vector<int>&A):n(A.size()-1),minimum(size_t(4*n+8)),lazy(minimum.size()){
  auto make=[&](auto&&go,int p,int l,int r)->void{
   if(l==r){minimum[p]=A[l];return;}int m=(l+r)/2;
   go(go,2*p,l,m);go(go,2*p+1,m+1,r);minimum[p]=std::min(minimum[p*2],minimum[p*2+1]);
  };make(make,1,1,n);
 }
 void bump(int p,int x){minimum[p]+=x;lazy[p]+=x;}
 void down(int p){if(lazy[p]){bump(p*2,lazy[p]);bump(p*2+1,lazy[p]);lazy[p]=0;}}
 void range(int a,int b,int x){
  if(a>b)return;
  auto go=[&](auto&&g,int p,int l,int r)->void{
   if(a<=l&&r<=b){bump(p,x);return;}down(p);int m=(l+r)/2;
   if(a<=m)g(g,p*2,l,m);if(b>m)g(g,p*2+1,m+1,r);
   minimum[p]=std::min(minimum[p*2],minimum[p*2+1]);
  };go(go,1,1,n);
 }
 int firstTight(int a){
  if(minimum[1]<0)throw std::logic_error("physical prefix has negative deadline capacity");
  auto f=[&](auto&&g,int p,int l,int r)->int{
   if(r<a||minimum[p]!=0)return n+1;
   if(l==r)return l;
   down(p);int m=(l+r)/2;int q=g(g,p*2,l,m);
   return q<=n?q:g(g,p*2+1,m+1,r);
  };return f(f,1,1,n);
 }
};
struct Geometry{
 const Train&T;const Graph&d;
 const int n;
 vector<int>order,L,R,need,initial;
 bool possible=false;
 Geometry(const Train&U,const vector<int>&start,bool check=true):T(U),d(T.d),n(d.n),order(n+1),L(n+1),R(n+1),need(n+1),initial(n+1){
  if(T.why||start.size()!=size_t(T.k+1))return;
  if(check&&T.assemble(start).empty())return;
  for(int j=1;j<=T.k;j++){
   const int a=start[j];if(a<1||a+T.len[j]-1>n)return;
   for(int t=0;t<T.len[j];t++){
    if(order[a+t])return;
    const int x=T.rigid[j-1][t];order[a+t]=x;L[x]=R[x]=a+t;
   }
  }
  for(int x:T.outside){
   L[x]=d.j[x].l;R[x]=d.j[x].r;
   if(T.alpha[x])L[x]=std::max(L[x],start[T.alpha[x]]+T.len[T.alpha[x]]);
   if(T.beta[x]<=T.k)R[x]=std::min(R[x],start[T.beta[x]]-1);
   if(L[x]>R[x])return;
   --initial[R[x]];
   for(int y:d.j[x].pre)if(!T.which[y])++need[x];
  }
  for(int t=1;t<=n;t++)initial[t]+=initial[t-1]+!order[t];
  if(*std::min_element(initial.begin(),initial.end())<0||initial[n])return;
  possible=true;
 }
};
struct State{
 const Geometry&G;const Graph&d;
 const int n;
 Slack slack;
 vector<int>order,need;
 vector<uint8_t>left;
 vector<i64>debt,ransom;
 int t=1,cut=0,touches=0;
 i64 lower=0,exact=0,O=0,P=0,H=0,R=0;
 bool price;
 explicit State(const Geometry&Q,bool useFee=true):G(Q),d(G.d),n(d.n),slack(G.initial),order(G.order),need(G.need),
 left(n+1,1),debt(n+1),price(useFee){
  if(!G.possible){t=n+1;return;}
  left[0]=0;lower=exact=d.C0;H=d.Q;
  for(int x=1;x<=n;x++)P+=d.j[x].p;
  if(!price)return;
  ransom.resize(size_t(n+1)*(n+1));
  for(int x=1;x<=n;x++)for(int y=x+1;y<=n;y++){
   i64 a=i64(d.j[x].o)*d.j[y].p,b=i64(d.j[y].o)*d.j[x].p;
   const bool right=G.R[x]<=G.L[y]||d.anc[y][x];
   const bool left=G.R[y]<=G.L[x]||d.anc[x][y];
   if(left&&right)throw std::logic_error("conditioned geometry incompatible with opposite necessary pair orders");
   const i64 v=right?a:left?b:std::min(a,b);
   lower+=v;
   ransom[at(x,y)]=right?0:left?-1:a-v;
   ransom[at(y,x)]=left?0:right?-1:b-v;
   if(ransom[at(x,y)]>=0)debt[x]+=ransom[at(x,y)];
   if(ransom[at(y,x)]>=0)debt[y]+=ransom[at(y,x)];
  }
 }
 int at(int x,int y)const{return x*(n+1)+y;}
 bool pinned()const{return t<=n&&G.order[t];}
 int tight(){
  if(t>n||pinned())return 0;
  cut=slack.firstTight(t);
  if(cut>n)throw std::logic_error("last physical free deadline should be tight");
  return cut;
 }
 bool okay(int x,int end)const{
  if(x<=0||x>n||t>n||!left[x])return false;
  if(pinned())return x==G.order[t];
  return !G.T.which[x]&&!need[x]&&G.L[x]<=t&&t<=G.R[x]&&G.R[x]<=end;
 }
 i64 charge(int x)const{return price?debt[x]:0;}
 bool affordable(int x)const{return !price||lower+debt[x]<=d.B;}
 vector<int> valid(){
  if(t>n)return {};
  if(pinned())return {G.order[t]};
  const int c=tight();vector<int>A;
  for(int x:G.T.outside)if(okay(x,c))A.push_back(x);
  if(A.empty())throw std::logic_error("proved feasible prefix has no eligible original task");
  return A;
 }
 void take(int x){
  if(!okay(x,pinned()?0:tight()))throw std::logic_error("selected task outside exact calendar safe choices");
  if(!pinned()){
   slack.range(t,G.R[x]-1,-1);
   for(int y:d.j[x].suc)if(!G.T.which[y])--need[y];
  }
  left[x]=0;
  if(price){
   lower+=debt[x];
   for(int y=1;y<=n;y++)if(left[y]){
    if(ransom[at(x,y)]<0)throw std::logic_error("calendar chooser reversed a prepaid necessary pair");
    if(ransom[at(y,x)]>=0)debt[y]-=ransom[at(y,x)];
   }
  }
  P-=d.j[x].p;exact+=O*d.j[x].p;O+=d.j[x].o;
  auto a=d.arc(order[t-1],x);H+=a.s;R+=a.r;
  order[t++]=x;
  if(price&&t>n&&lower!=exact)throw std::logic_error("prepaid fee floor is not exact once all tasks are emitted");
 }
};
struct Done{
 tb::Meter m;
 vector<int>w;
 i64 lower=0,fee=0,g=0,r=0;
 int candidates=0,firstBudgetBlock=0,optional=0;
};
template<class Score> Done realize(const Geometry&G,Score rank,bool keepBudget=true,bool fee=true){
 Done A;if(!G.possible)return A;
 State U(G,fee);A.lower=U.lower;
 for(;U.t<=U.n;){
  auto S=U.valid();A.candidates+=S.size();A.optional+=S.size()>1;
  int x=0;double best=-1e100;
  for(int y:S)if(!keepBudget||U.affordable(y)){
   double v=rank(U,y);
   if(v>best)x=y,best=v;
  }
  if(!x){A.firstBudgetBlock=U.t;return A;}
  U.take(x);
 }
 A.fee=U.exact;A.g=U.H;A.r=U.R;A.w=std::move(U.order);A.m=G.d.assess(A.w);
 if(A.m.c!=A.fee||A.m.g!=A.g||A.m.r!=A.r)throw std::logic_error("geometry builder failed integer original score components");
 return A;
}
}
