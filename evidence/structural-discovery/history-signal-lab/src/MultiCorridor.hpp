#pragma once
#include "StableSplit.hpp"
namespace multicorridor {
using tb::Graph;using tb::Root;using tb::Meter;using tb::vector;using tb::i64;
using stablegate::Components;using stablegate::actualRaw;using gateproj::now;
constexpr int K=14;
using Wide=__int128_t;
using Starts=std::array<int,K>;
inline Components add(Components a,Components b){return {a.c+b.c,a.g+b.g,a.r+b.r};}
inline Components sub(Components a,Components b){return {a.c-b.c,a.g-b.g,a.r-b.r};}
struct Witness{int cause=0,job=0,word=-1;};  // cause 1 fixed word date; 2 original DAG; 3 outer date
struct Field{
 const Graph&d;
 vector<vector<int>>W;
 vector<int>Z,id,rank;
 int k=0,m=0,why=0;
 Starts L{},R{};
 Witness lower{},upper{};
 Components base;
 vector<vector<i64>>pC;
 vector<Components>ports;
 static constexpr i64 inf=1LL<<60;
 bool setup(const Root&Q,vector<vector<int>>words){
  W=std::move(words);k=W.size();why=0;
  if(k<1||k>K)throw std::invalid_argument("corridor named word count");
  const int n=d.n;id.assign(n+1,-1);rank.assign(n+1,0);vector<int>offset(n+1),pre(k+1);Z={0};
  for(int i=0;i<k;i++){
   if(W[i].empty())throw std::invalid_argument("empty fixed word");
   for(int j=0;j<(int)W[i].size();j++){
    int x=W[i][j];if(x<=0||x>n||id[x]>=0)throw std::invalid_argument("named corridor duplicate job");
    id[x]=i;offset[x]=j;
   }
   pre[i+1]=pre[i]+W[i].size();
  }
  for(int j=1;j<=n;j++)if(id[Q.w[j]]<0)rank[Q.w[j]]=Z.size(),Z.push_back(Q.w[j]);
  m=Z.size()-1;Z.push_back(0);
  vector<Witness>sourceL(k),sourceR(k);
  auto clampL=[&](int g,int t,Witness a){if(t>L[g]||(t==L[g]&&a.cause==2&&sourceL[g].cause!=2)){L[g]=t;sourceL[g]=a;}};
  auto clampR=[&](int g,int t,Witness a){if(t<R[g]||(t==R[g]&&a.cause==2&&sourceR[g].cause!=2)){R[g]=t;sourceR[g]=a;}};
  L.fill(0);R.fill(m);lower=upper={};
  for(int i=0;i<k;i++)for(int x:W[i]){
   clampL(i,d.j[x].l-1-pre[i]-offset[x],{1,x,i});
   clampR(i,d.j[x].r-1-pre[i]-offset[x],{1,x,i});
  }
  for(int u=1;u<=n;u++)for(int v:d.j[u].suc){
   int a=id[u],b=id[v];
   if(a<0&&b<0){if(rank[u]>=rank[v]){why=1;return false;}}
   else if(a>=0&&b>=0){if(a>b||(a==b&&offset[u]>=offset[v])){why=2;lower={2,u,a};upper={2,v,b};return false;}}
   else if(a<0)clampL(b,rank[u],{2,u,b});
   else clampR(a,rank[v]-1,{2,v,a});
  }
  for(int j=1;j<=m;j++){
   int x=Z[j];
   int a=std::lower_bound(pre.begin(),pre.end(),d.j[x].l-j)-pre.begin();
   int b=std::upper_bound(pre.begin(),pre.end(),d.j[x].r-j)-pre.begin()-1;
   if(a>b){why=3;lower={3,x,a-1};upper={3,x,b};return false;}
   if(a>0)clampR(a-1,j-1,{3,x,a-1});
   if(b<k)clampL(b,j,{3,x,b});
  }
  for(int i=1;i<k;i++)if(L[i]<L[i-1]||(L[i]==L[i-1]&&sourceL[i-1].cause==2&&sourceL[i].cause!=2))L[i]=L[i-1],sourceL[i]=sourceL[i-1];
  for(int i=k-2;i>=0;i--)if(R[i]>R[i+1]||(R[i]==R[i+1]&&sourceR[i+1].cause==2&&sourceR[i].cause!=2))R[i]=R[i+1],sourceR[i]=sourceR[i+1];
  for(int i=0;i<k;i++)if(L[i]>R[i]){
   why=4;lower=sourceL[i];upper=sourceR[i];return false;
  }
  pC.assign(k,vector<i64>(m+1));ports.assign(k+1,{});
  vector<i64>sumP(m+1),sumO(m+1);
  base={d.C0,d.Q,0};
  for(int j=1;j<=m;j++){
   int x=Z[j];base.c+=sumO[j-1]*d.j[x].p;base=add(base,arc(Z[j-1],x));
   sumP[j]=sumP[j-1]+d.j[x].p;sumO[j]=sumO[j-1]+d.j[x].o;
  }
  i64 p0=0;
  for(int i=0;i<k;i++){
   i64 E0=0,F0=0;int prev=0;
   for(int x:W[i]){
    base.c+=(p0+E0)*d.j[x].p;E0+=d.j[x].o;F0+=d.j[x].p;base=add(base,arc(prev,x));prev=x;
   }
   for(int j=0;j<=m;j++)pC[i][j]=sumO[j]*F0+E0*(sumP[m]-sumP[j]);
   p0+=E0;
  }
  for(int i=1;i<k;i++)ports[i]=add(ports[i-1],arc(W[i-1].back(),W[i][0]));
  return true;
 }
 Components arc(int x,int y)const{if(!x||!y)return {};auto a=d.arc(x,y);return {0,a.s,a.r};}
 Components group(int a,int b,int j)const{
  ComponentSanity(a,b,j);
  auto c=add(sub(ports[b],ports[a]),sub(add(arc(Z[j],W[a][0]),arc(W[b].back(),Z[j+1])),arc(Z[j],Z[j+1])));
  for(int i=a;i<=b;i++)c.c+=pC[i][j];
  return c;
 }
 void ComponentSanity(int a,int b,int j)const{if(a<0||b>=k||a>b||j<0||j>m)throw std::invalid_argument("multigap group boundaries");}
 vector<int> materialize(const Starts&h)const{
  vector<int>v{0};int a=0;
  for(int j=0;j<=m;j++){
   while(a<k&&h[a]==j){for(int x:W[a])v.push_back(x);++a;}
   if(j<m)v.push_back(Z[j+1]);
  }
  if(a!=k)throw std::logic_error("multiword knob infeasible placement");
  return v;
 }
 bool allowed(int a,int b,int j)const{
  return L[b]<=j&&j<=R[a];  // L and R are both nondecreasing.
 }
 // minimum unfinished true cost to place words >=i in slots >=j; same-gap true C is additive.
 vector<vector<i64>> fees()const{
  vector<vector<i64>>p(k+1,vector<i64>(m+2,inf));for(int j=0;j<=m+1;j++)p[k][j]=0;
  for(int i=k-1;i>=0;i--)for(int j=m;j>=0;j--){
   p[i][j]=p[i][j+1];
   if(L[i]<=j&&j<=R[i]&&p[i+1][j]<inf)p[i][j]=std::min(p[i][j],pC[i][j]+p[i+1][j]);
  }return p;
 }
 explicit Field(const Graph&D):d(D){}
};
struct Label{Components v;Starts gap{};};
struct Answer{bool found=false,complete=true;int peak=0;uint64_t seen=0,rejected=0;Label z;Meter truth;vector<int>w;};
template<class Price> inline Answer scalar(const Field&F,Price price,double stop=1e90){
 Answer a;if(F.why)return a;
 struct P{bool ok=false;Label x;};vector<P>old(F.k+1);old[0]={true,{{},{}}};
 for(int j=0;j<=F.m;j++){
  if(now()>=stop){a.complete=false;return a;}
  auto cur=old;
  for(int b=0;b<F.k;b++)for(int z=b;z>=0;z--)if(old[z].ok&&F.allowed(z,b,j)){
   auto w=old[z].x;w.v=add(w.v,F.group(z,b,j));for(int i=z;i<=b;i++)w.gap[i]=j;++a.seen;
   auto&q=cur[b+1];auto key=[&](const Label&t){return std::tuple{price(t.v),-t.v.c,t.v.g,-t.v.r};};
   if(!q.ok||key(w)>key(q.x))q={true,w};
  }
  old.swap(cur);
 }
 if(!old[F.k].ok)throw std::logic_error("nonempty corridor domain lost in scalar chart");
 a.z=old[F.k].x;a.z.v=add(a.z.v,F.base);a.w=F.materialize(a.z.gap);a.found=true;
 if(!(actualRaw(F.d,a.w)==a.z.v))throw std::logic_error("whole corridor scalar true objectives");
 a.truth=F.d.assess(a.w);return a;
}
inline bool dominates(Components a,Components b){return a.c<=b.c&&a.g>=b.g&&a.r<=b.r;}
inline Answer best(const Field&F,int maxLabels=20000,double stop=1e90,i64 trueCeiling=-1){
 Answer a;if(F.why)return a;
 auto tail=F.fees();const i64 B=std::min(F.d.B,trueCeiling<0?F.d.B:trueCeiling)-F.base.c;
 if(tail[0][0]>B)return a;
 vector<vector<Label>>old(F.k+1);old[0].push_back({});
 for(int j=0;j<=F.m;j++){
  if(now()>=stop){a.complete=false;return a;}
  auto cur=old;int states=0;
  for(int k=0;k<=F.k;k++){
   a.rejected+=std::erase_if(cur[k],[&](const Label&a){return tail[k][j+1]>B-a.v.c;});states+=cur[k].size();
  }
  for(int b=0;b<F.k;b++)for(int z=b;z>=0;z--)if(F.allowed(z,b,j)){
   auto charge=F.group(z,b,j);auto&Q=cur[b+1];auto k0=tail[b+1][j+1];
   for(const auto&x:old[z]){
    if(((++a.seen)&1023)==0&&now()>=stop){a.complete=false;return a;}
    if(k0>B-x.v.c-charge.c){++a.rejected;continue;}
    auto w=x;w.v=add(w.v,charge);
    if(std::any_of(Q.begin(),Q.end(),[&](const Label&a){return dominates(a.v,w.v);}))continue;
    int removed=std::erase_if(Q,[&](const Label&a){return dominates(w.v,a.v);});states-=removed;
    if(states>=maxLabels){a.complete=false;return a;}++states;
    for(int i=z;i<=b;i++)w.gap[i]=j;
    Q.push_back(w);
   }
  }
  a.peak=std::max(a.peak,states);old.swap(cur);
 }
 for(auto x:old[F.k]){
  x.v=add(x.v,F.base);double score=(x.v.g?std::log(double(x.v.g)):-1e10)-double(x.v.c)/F.d.B-.000002*x.v.r;
  if(a.found&&score<=a.truth.val)continue;
  auto w=F.materialize(x.gap);auto m=F.d.assess(w);
  if(!m.legal||(trueCeiling>=0&&m.c>trueCeiling)||m.c!=x.v.c||m.g!=x.v.g||m.r!=x.v.r)throw std::logic_error("nonlinear exact corridor metadata failed");
  a.truth=m;a.found=true;a.z=x;a.w=std::move(w);
 }
 return a;
}
}
