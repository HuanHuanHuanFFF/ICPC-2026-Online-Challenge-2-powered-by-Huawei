#pragma once
#include "DAGMongeSlot.hpp"
#include "ProbeInstance.hpp"
namespace threshold_fee {
using pin_recruit::I;
using pin_recruit::inf;
struct Atom{int x,y;I w;}; // Smith wants x before y, weight lost for y before x.
struct Charge{int x,y,h;I w;};
inline int phase_rank(int j,int h,int k,bool last){
 if(h<0)return j+1;
 if(j==h)return last?k+1:0;
 return (j-h+k)%k;
}
inline bool residual_at(int x,int y,int h,int k){
 assert(x!=y);
 return phase_rank(x,h,k,false)>phase_rank(y,h,k,true);
}
struct Plane{
 bool complete=true,ok=false;I base=0,weighted=0,mass=0;
 std::vector<std::vector<I>> u;
 std::vector<Charge> charge;
};
struct Core{
 bool ok=false,complete=true,overDomain=false;
 I lower=0,actual=0,excess=0;
 std::vector<std::pair<int,int>> cells;
};
class Context{
 const ownedprobe::Input&g;
 std::vector<int>A,T,W,index,tIndex;
 std::vector<std::vector<I>> baseline;
 std::vector<Atom> pairs;
 int n=0,k=0;
 I constant=0;
public:
 Context(const ownedprobe::Input&g,std::span<const int>A,std::span<const int>T,bool originalDAG,int centerO=0,int centerP=0)
 :g(g),A(A.begin(),A.end()),T(T.begin(),T.end()),W(T.size()),index(g.n+1,-1),tIndex(g.n+1,-1),
 baseline(T.size(),std::vector<I>(T.size())),n(g.n),k(T.size()),constant(g.Cbase){
  assert(int(A.size())==n);
  std::vector<std::bitset<501>> before(n+1);
  std::vector<std::vector<int>> dag(n+1);
  if(originalDAG){
   for(auto[x,y]:g.arcs)dag[x].push_back(y);
   for(int x:this->A)for(int y:dag[x])before[y]|=before[x],before[y].set(x);
  }
  for(int j=0;j<k;++j){
   int t=this->T[j];assert(t>=1&&t<=n&&(!j||this->T[j-1]<t));
   tIndex[t]=j;W[j]=this->A[t-1];index[W[j]]=j;
  }
  std::vector<I> O(n+1),P(n+2);
  for(int t=1;t<=n;++t){
   int x=this->A[t-1];O[t]=O[t-1];
   if(tIndex[t]<0){constant+=O[t]*g.P[x];O[t]+=g.O[x];}
  }
  for(int t=n;t>=1;--t)P[t]=P[t+1]+(tIndex[t]<0?g.P[this->A[t-1]]:0);
  constant+=I(centerO)*centerP*k*(k-1)/2;
  for(int i=0;i<k;++i)for(int j=0;j<k;++j){
   int x=W[i],t=this->T[j];baseline[i][j]=g.P[x]*O[t-1]+g.O[x]*P[t+1]
     +I(centerP)*(g.O[x]-centerO)*(k-j-1)+I(centerO)*(g.P[x]-centerP)*j;
  }
  for(int j=0;j<k;++j)for(int i=0;i<j;++i){
   int a=W[i],b=W[j];
   I x=I(g.O[a]-centerO)*(g.P[b]-centerP),y=I(g.O[b]-centerO)*(g.P[a]-centerP);
   if(before[b].test(a)||g.hi[a]<=g.lo[b]){constant+=x;continue;}
   if(before[a].test(b)||g.hi[b]<=g.lo[a]){constant+=y;continue;}
   constant+=std::min(x,y);
   if(x<y)pairs.push_back({i,j,y-x});
   if(x>y)pairs.push_back({j,i,x-y});
  }
 }
 int size()const{return k;}
 I lowerWithoutAnyAtoms()const{return constant;}
 const std::vector<int>& times()const{return T;}
 const std::vector<int>& rows()const{return W;}
 int row(int x)const{return index[x];}
 int col(int t)const{return tIndex[t];}
 template<class Stop>
 Plane make(std::span<const std::vector<int>> samples,std::span<const int> weight,Stop stop,std::span<const int> tight={})const{
  Plane R;R.base=constant;R.u=baseline;assert(samples.size()==weight.size());
  std::vector<int> old(k);
  if(!tight.empty()){
   assert(int(tight.size())==n);
   for(int j=0;j<k;++j){int x=index[tight[T[j]-1]];assert(x>=0);old[x]=j;}
  }
  std::vector<std::vector<I>> CDF(k,std::vector<I>(k+2));
  for(int s=0;s<int(samples.size());++s){
   if(stop()){R.complete=false;return R;}
   const auto& v=samples[s];assert(int(v.size())==n&&weight[s]>0);
   R.mass+=weight[s];std::vector<char> got(k);
   for(int t=1;t<=n;++t){
    int j=tIndex[t];if(j<0){assert(v[t-1]==A[t-1]);continue;}
    int i=index[v[t-1]];assert(i>=0&&!got[i]++);CDF[i][j+1]+=weight[s];
   }
  }
  for(int i=0;i<k;++i)for(int j=1;j<=k+1;++j){CDF[i][j]+=CDF[i][j-1];if(j<=k)R.weighted+=baseline[i][j-1]*(CDF[i][j]-CDF[i][j-1]);}
  R.weighted+=constant*R.mass;
  std::vector<std::vector<I>> diff(k,std::vector<I>(k+1));
  int stamp=0;
  for(auto[x,y,w]:pairs){
   if(((++stamp)&127)==0&&stop()){R.complete=false;return R;}
   int need=!tight.empty()&&old[x]>old[y];
   I best=need?-inf:0;int t=-1,pref=-2;
   // h is an actual active slot (0-based among T). Thresholds k and
   // before all slots both give the zero support if all active scores tie.
   for(int j=0;j<k;++j){
    if(!tight.empty()&&((old[x]>=j)-(old[y]>j)!=need))continue;
    I z=CDF[y][j+1]-CDF[x][j];
    int contact=(x>=j)-(y>j);
    if(z>best||(z==best&&z>0&&contact>pref))best=z,t=j,pref=contact;
   }
   R.charge.push_back({W[x],W[y],t,w});
   if(t<0)continue;
   assert(best>0||need);
   diff[x][t]+=w;diff[y][t+1]-=w;R.weighted+=w*best;
  }
  for(int i=0;i<k;++i)for(int j=0;j<k;++j){if(j)diff[i][j]+=diff[i][j-1];R.u[i][j]+=diff[i][j];}
  R.ok=true;return R;
 }
 template<class Stop>
 Plane contact(const std::vector<int>&w,Stop stop)const{
  const int one=1;return make(std::span<const std::vector<int>>(&w,1),std::span<const int>(&one,1),stop);
 }
 I eval(const Plane&p,std::span<const int>w)const{
  I z=p.base;assert(p.ok&&int(w.size())==n);
  for(int j=0;j<k;++j){int i=index[w[T[j]-1]];assert(i>=0);z+=p.u[i][j];}
  return z;
 }
 struct Hungarian{
  bool ok=false,complete=true;
  I value=inf;
  std::vector<I> row,col;
  std::vector<int> chosen;
 };
 template<class Allow,class Stop>
 Hungarian match(const Plane&H,Allow allowed,Stop stop)const{
  Hungarian r;int n=k;
  std::vector<I>a(n+1),b(n+1);std::vector<int>p(n+1),from(n+1);
  for(int i=1;i<=n;++i){
   if(stop()){r.complete=false;return r;}
   p[0]=i;int j=0;std::vector<I> D(n+1,inf);std::vector<char>S(n+1);
   do{
    S[j]=true;int u=p[j],h=0;I z=inf;
    for(int v=1;v<=n;++v)if(!S[v]){
     if(allowed(W[u-1],T[v-1])){
      I q=H.u[u-1][v-1]-a[u]-b[v];
      if(q<D[v])D[v]=q,from[v]=j;
     }
     if(D[v]<z)z=D[v],h=v;
    }
    if(!h)return r;
    for(int v=0;v<=n;++v){if(S[v])a[p[v]]+=z,b[v]-=z;else if(D[v]!=inf)D[v]-=z;}
    j=h;
   }while(p[j]);
   do{int h=from[j];p[j]=p[h];j=h;}while(j);
  }
  r.ok=true;r.value=-b[0];r.row.assign(a.begin()+1,a.end());r.col.assign(b.begin()+1,b.end());
  r.chosen.resize(n);
  for(int j=1;j<=n;++j)r.chosen[p[j]-1]=j-1;
  return r;
 }
 template<class Allow,class Stop>
 Core core(const Plane&P,std::span<const int>w,I B,Allow allowed,Stop stop)const{
  Core R;if(!P.ok){R.complete=P.complete;return R;}
  R.actual=eval(P,w);
  if(R.actual<=B)return R;
  auto q=match(P,allowed,stop);
  if(!q.complete){R.complete=false;return R;}if(!q.ok)return R;
  R.lower=P.base+q.value;R.excess=R.actual-B;
  if(R.lower>B){R.overDomain=R.ok=true;return R;}
  std::vector<std::tuple<I,int,int>> ranked;
  I checked=R.lower;
  for(int j=0;j<k;++j){
   int t=T[j],x=w[t-1],i=index[x];assert(allowed(x,t)&&i>=0);
   I r=P.u[i][j]-q.row[i]-q.col[j];assert(r>=0);checked+=r;
   if(r)ranked.emplace_back(r,x,t);
  }
  assert(checked==R.actual);
  std::sort(ranked.begin(),ranked.end(),std::greater<>());
  I z=R.lower;
  for(auto[r,x,t]:ranked){
   z+=r;R.cells.emplace_back(x,t);
   if(z>B){R.ok=true;break;}
  }
  assert(R.ok);return R;
 }
};
}
