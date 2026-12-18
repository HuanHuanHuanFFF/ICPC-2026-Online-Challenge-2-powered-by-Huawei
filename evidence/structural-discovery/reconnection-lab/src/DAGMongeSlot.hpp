#pragma once
#include "PinFees.hpp"
#include <deque>
namespace dag_monge {
using pin_recruit::I;using pin_recruit::inf;using pin_recruit::Mask;
using G=pin_recruit::Geometry;
struct Assignment{
 bool complete=true,ok=false;
 I objective=inf;std::vector<int> column;
};
template<class Stop>
Assignment hungarian(const std::vector<std::vector<I>>& U,Stop stop){
 int n=U.size();Assignment r;
 std::vector<I> a(n+1),b(n+1);std::vector<int> p(n+1),from(n+1);
 for(int i=1;i<=n;++i){
  if(stop()){r.complete=false;return r;}p[0]=i;int j=0;std::vector<I>d(n+1,inf);std::vector<char> S(n+1);
  do{
   S[j]=true;int u=p[j],h=0;I z=inf;
   for(int k=1;k<=n;++k)if(!S[k]){
    I x=U[u-1][k-1];if(x!=inf&&x-a[u]-b[k]<d[k])d[k]=x-a[u]-b[k],from[k]=j;
    if(d[k]<z)z=d[k],h=k;
   }
   if(!h)return r;
   for(int k=0;k<=n;++k){if(S[k])a[p[k]]+=z,b[k]-=z;else if(d[k]!=inf)d[k]-=z;}
   j=h;
  }while(p[j]);
  do{int h=from[j];p[j]=p[h];j=h;}while(j);
 }
 r.column.resize(n);for(int j=1;j<=n;++j)r.column[p[j]-1]=j-1;
 r.ok=true;r.objective=-b[0];return r;
}
struct Raw{
 bool ok=false,complete=true;
 int crossings=0,swaps=0,changedSlopes=0,adjacentProofs=0,rounds=0,added=0;
 I corrected=0,unary=0,uncorrectedShift=0,maxSlope=0;
 std::vector<int> column;std::vector<I> slope;
};
template<class Stop>
Raw solve(const std::vector<std::vector<I>>& U,std::span<const int> L,std::span<const int> R,
 std::span<const std::pair<int,int>> need,std::span<const int> goodOrder,bool fix,Stop stop){
 int n=U.size();assert(int(L.size())==n&&int(R.size())==n&&int(goodOrder.size())==n);
 auto A=U;Raw z;z.slope.resize(n);
 std::vector<std::vector<int>> incidence(n);
 std::vector<std::vector<std::pair<int,I>>> arcs(n);
 for(int i=0;i<n;++i){
  assert(int(A[i].size())==n);
  if(L[i]<0||R[i]>=n||L[i]>R[i])return z;
  for(int j=0;j<n;++j){if(j<L[i]||R[i]<j)A[i][j]=inf;else assert(U[i][j]<=1000000000&&U[i][j]>=-1000000000);}
 }
 for(int j=0;j<(int)need.size();++j){
  auto[x,y]=need[j];assert(L[x]<=L[y]&&R[x]<=R[y]);incidence[x].push_back(j);incidence[y].push_back(j);
  if(fix&&L[y]<R[x]){
   I b=-inf;
   for(int k=L[y];k<R[x];++k)b=std::max(b,U[y][k+1]-U[y][k]-U[x][k+1]+U[x][k]);
   arcs[x].push_back({y,b});++z.adjacentProofs;
  }
 }
 if(fix)for(auto i=goodOrder.rbegin();i!=goodOrder.rend();++i){
  int x=*i;for(auto [y,d]:arcs[x])z.slope[x]=std::max(z.slope[x],z.slope[y]+d);
  if(z.slope[x]){
   ++z.changedSlopes;z.maxSlope=std::max(z.maxSlope,z.slope[x]);
   for(int j=L[x];j<=R[x];++j)A[x][j]+=z.slope[x]*j;
  }
 }
 auto q=hungarian(A,stop);z.complete=q.complete;if(!q.ok)return z;
 z.column=std::move(q.column);z.corrected=q.objective;
 std::vector<char> queued(need.size());std::deque<int> hit;
 auto enter=[&](int j){
  if(!queued[j]){auto[x,y]=need[j];if(z.column[x]>z.column[y])hit.push_back(j),queued[j]=true;}
 };
 for(int j=0;j<(int)need.size();++j)enter(j);
 z.crossings=hit.size();I before=0;for(int j=0;j<n;++j)before+=U[j][z.column[j]];
 while(!hit.empty()){
  if((z.swaps&31)==0&&stop()){z.complete=false;return z;}
  int h=hit.front();hit.pop_front();queued[h]=false;auto[x,y]=need[h];
  int a=z.column[x],b=z.column[y];if(a<b)continue;
  assert(L[x]<=b&&b<=R[x]&&L[y]<=a&&a<=R[y]);
  if(fix)assert(A[x][a]+A[y][b]==A[x][b]+A[y][a]);
  std::swap(z.column[x],z.column[y]);++z.swaps;
  for(int j:incidence[x])enter(j);for(int j:incidence[y])enter(j);
 }
 for(int x=0;x<n;++x)z.unary+=U[x][z.column[x]];
 z.uncorrectedShift=z.unary-before;z.ok=true;return z;
}

// Lazy stronger-than-tie coordinate cuts: each learned observed inverted pair
// cannot recur in any subsequent corrected optimum. The genuine raw optimum
// returns unchanged when it already satisfies original precedence.
template<class Stop>
Raw lazy(const std::vector<std::vector<I>>& U,std::span<const int> L,std::span<const int> R,
 std::span<const std::pair<int,int>> need,std::span<const int> top,int maxRounds,Stop stop){
 int n=U.size();Raw z;z.slope.resize(n);
 std::vector<std::vector<int>> req(n);
 std::vector<I> rho(need.size(),-inf);
 for(int j=0;j<(int)need.size();++j){
  auto [x,y]=need[j];assert(L[x]<=L[y]&&R[x]<=R[y]);req[x].push_back(j);
 }
 for(int j=0;j<maxRounds;++j){
  if(stop()){z.complete=false;return z;}
  std::fill(z.slope.begin(),z.slope.end(),0);
  for(auto i=top.rbegin();i!=top.rend();++i)
   for(int t:req[*i])if(rho[t]!=-inf)z.slope[*i]=std::max(z.slope[*i],z.slope[need[t].second]+rho[t]);
  std::vector<std::vector<I>> A(n,std::vector<I>(n,inf));
  for(int x=0;x<n;++x){
   if(L[x]<0||R[x]>=n||L[x]>R[x])return z;
   for(int y=L[x];y<=R[x];++y)A[x][y]=U[x][y]+I(y)*z.slope[x];
  }
  auto b=hungarian(A,stop);z.complete=b.complete;++z.rounds;
  if(!b.ok)return z;
  z.corrected=b.objective;z.column=std::move(b.column);
  int bad=0;
  for(int i=0;i<(int)need.size();++i){
   auto [x,y]=need[i];int r=z.column[x],l=z.column[y];
   if(r<l)continue;++bad;
   assert(L[y]<=l&&r<=R[x]);
   I delta=U[x][l]+U[y][r]-U[x][r]-U[y][l],gap=r-l;
   I cut=delta/gap-(delta<0&&delta%gap!=0)+1;
   assert(cut>z.slope[x]-z.slope[y]&&cut>rho[i]);
   rho[i]=cut;++z.added;
  }
  if(j==0)z.crossings=bad;
  if(!bad){
   z.ok=true;for(int i=0;i<n;++i){
    z.changedSlopes+=z.slope[i]!=0;z.maxSlope=std::max(z.maxSlope,z.slope[i]);z.unary+=U[i][z.column[i]];
   }
   return z;
  }
 }
 z.complete=false;return z;
}
struct Outcome{
 bool ok=false,complete=true,budget=false;
 Raw assignment;I C=0;int free=0,G=0,R=0;double score=0.;std::vector<int> word;
};
template<class Edge,class Stop>
Outcome price(const pin_fee::Engine& engine,const Mask& m,std::span<const int> prior,
 int Q,int liveG,I B,int mode,int drag,Edge edge,Stop stop){
 Outcome z;auto& X=engine.g;auto& J=X.jobs;int n=X.n;auto d=engine.dates(m);
 if(!d.ok)return z;
 std::vector<int> pin(n+2),idx(n+1,-1),source(n+1),who,slot;std::vector<I> O(n+1),P(n+2);
 assert(prior.size()==size_t(n));
 for(int j=0;j<n;++j){source[prior[j]]=j+1;int x=j+1;
  if(d.L[x]==d.R[x]){
   int t=d.L[x];if(t<1||t>n||pin[t])return z;pin[t]=x;
  }else{idx[x]=who.size();who.push_back(x);}
 }
 for(int j=1;j<=n;++j){int x=pin[j];O[j]=O[j-1]+(x?J[x].O:0);if(!x)slot.push_back(j);}
 for(int j=n;j>=1;--j){int x=pin[j];P[j]=P[j+1]+(x?J[x].P:0);}
 int k=slot.size();assert(int(who.size())==k);z.free=k;
 std::vector<int> L(k),R(k),top;std::vector<std::pair<int,int>> D;
 for(int x:X.topo)if(idx[x]>=0)top.push_back(idx[x]);
 for(auto[x,y]:X.arcs)if(idx[x]>=0&&idx[y]>=0)D.push_back({idx[x],idx[y]});
 std::vector<std::vector<I>> U(k,std::vector<I>(k));
 for(int i=0;i<k;++i){
  int x=who[i];L[i]=std::lower_bound(slot.begin(),slot.end(),d.L[x])-slot.begin();
  R[i]=int(std::upper_bound(slot.begin(),slot.end(),d.R[x])-slot.begin())-1;
  if(L[i]>R[i])return z;
  for(int j=L[i];j<=R[i];++j){
   int t=slot[j];if(mode==2){int z=t-source[x];U[i][j]=z*z;continue;}
   I c=J[x].P*O[t-1]+J[x].O*P[t+1];int g=0,r=0;
   if(pin[t-1]){auto[a,b]=edge(pin[t-1],x);g+=a;r+=b;}
   if(pin[t+1]){auto[a,b]=edge(x,pin[t+1]);g+=a;r+=b;}
   __int128 cost=(__int128)c*liveG/B+(__int128)r*liveG/500000-g;
   cost+=I(drag)*std::abs(t-source[x]);U[i][j]=std::clamp<__int128>(cost,-1000000000,1000000000);
  }
 }
 z.assignment=mode==4?lazy(U,L,R,D,top,3,stop):solve(U,L,R,D,top,mode==1,stop);z.complete=z.assignment.complete;if(!z.assignment.ok)return z;
 for(int j=0;j<k;++j)pin[slot[z.assignment.column[j]]]=who[j];
 std::vector<int> ord(n+1);I o=0;z.C=engine.base;z.G=Q;
 for(int j=1;j<=n;++j){
  int x=pin[j];if(x<1||x>n||ord[x]||J[x].lo>j||j>J[x].hi){z.complete=false;return z;}
  ord[x]=j;z.C+=o*J[x].P;o+=J[x].O;
  if(j>1){auto[g,r]=edge(pin[j-1],x);z.G+=g;z.R+=r;}
 }
 for(auto [x,y]:X.arcs)if(ord[x]>=ord[y]){z.complete=false;return z;}
 double den=Q+100000.*(n-1);z.score=(den?100.*z.G/den:100.)*std::exp(-double(z.C)/B-.000002*z.R);
 z.ok=true;z.budget=z.C<=B;z.word.assign(pin.begin()+1,pin.begin()+n+1);return z;
}
}
