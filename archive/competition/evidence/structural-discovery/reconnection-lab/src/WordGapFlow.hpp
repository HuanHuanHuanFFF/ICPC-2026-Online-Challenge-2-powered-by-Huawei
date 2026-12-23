#pragma once
#include "RootlessWordBudget.hpp"
#include "IntervalWarmPins.hpp"
namespace word_gap_flow {
using I=long long;
using pin_recruit::inf;
struct Domain {
 std::vector<int> L,R,gL,gR;
 std::vector<std::bitset<501>> off;
};
struct Relax {
 bool ok=false,complete=true;
 I fee=inf;
 int edges=0,aug=0;
 long long work=0;
 std::vector<int> where,volume,start,amount;
};
struct Geometry {
 int bad=0,gap=-1,x=0,y=0,bound=-1;
 std::vector<int> roster,word;
};
struct Opt {
 bool ok=false,complete=true;
 I fee=inf;
 int nodes=0,closed=0,branchD=0,branchDate=0,branchHall=0,flows=0;
 long long augment=0;
 Relax root,points;
 Geometry plan;
 ownedprobe::Value real;
};
struct Model {
 const rootless_word::Model&M;
 const ownedprobe::Input&g;
 int n=0,k=0,m=0;
 I constant=0;
 bool ok=false,exactFee=false;
 std::vector<std::vector<int>> W;
 std::vector<int> own,offset,position,prefix,head,ext;
 std::vector<std::vector<I>> price;
 Domain bounds;
 explicit Model(const rootless_word::Model& M,std::vector<std::vector<int>> w):
  M(M),g(M.g),n(g.n),k(w.size()),W(std::move(w)),own(n+1,-1),offset(n+1),position(n+1),prefix(k+1),head(k+1){
  if(!M.ok||k<1||k>n)return;
  bounds.L.resize(k);bounds.R.resize(k);bounds.gL.resize(n+1);bounds.gR.resize(n+1);
  bounds.off.resize(n+1);
  for(int j=0;j<k;++j){
   if(W[j].empty())return;
   prefix[j+1]=prefix[j]+W[j].size();
   for(int i=0;i<int(W[j].size());++i){
    int x=W[j][i];if(x<1||x>n||own[x]>=0)return;own[x]=j;offset[x]=i;position[x]=prefix[j]+i;
   }
  }
  for(int x=1;x<=n;++x)if(own[x]<0)ext.push_back(x);
  m=ext.size();
  for(int j=0;j<k;++j){
   int l=0,r=m;
   for(int x:W[j])l=std::max(l,M.L[x]-1-position[x]),r=std::min(r,M.R[x]-1-position[x]);
   if(l>r)return;bounds.L[j]=l;bounds.R[j]=r;
  }
  for(int x:ext){
   bounds.gR[x]=k;
   for(int y=1;y<=n;++y)if(own[y]>=0){
    if(M.before[x].test(y))bounds.gL[x]=std::max(bounds.gL[x],own[y]+1);
    if(M.before[y].test(x))bounds.gR[x]=std::min(bounds.gR[x],own[y]);
   }
   if(bounds.gL[x]>bounds.gR[x])return;
  }
  for(int i=1;i<=n;++i)if(own[i]>=0)for(int j=1;j<=n;++j)
   if(own[j]>=0&&M.before[j].test(i)&&position[i]>=position[j])return;
  constant=g.Cbase;I mass=0;
  std::vector<I> O(k+1),P(k+1);
  for(int j=0;j<k;++j){
   for(int x:W[j]){constant+=mass*g.P[x];mass+=g.O[x];P[j+1]+=g.P[x];}
   O[j+1]=mass;P[j+1]+=P[j];
  }
  exactFee=true;
  for(int j=0;j<m;++j)for(int i=0;i<j;++i){
   int x=ext[i],y=ext[j];
   I a=M.cost(x,y),b=M.cost(y,x);
   bool left=M.before[y].test(x),right=M.before[x].test(y);assert(!left||!right);
   constant+=left?a:right?b:std::min(a,b);
   if(!left&&!right&&a!=b)exactFee=false;
  }
  price.assign(n+1,std::vector<I>(k+1));
  for(int x:ext)for(int j=0;j<=k;++j)price[x][j]=O[j]*g.P[x]+g.O[x]*(P[k]-P[j]);
  ok=true;
 }
 bool normalize(Domain&d)const{
  for(int j=1;j<k;++j)d.L[j]=std::max(d.L[j],d.L[j-1]);
  for(int j=k-1;j-->0;)d.R[j]=std::min(d.R[j],d.R[j+1]);
  for(int j=0;j<k;++j)if(d.L[j]>d.R[j])return false;
  for(int x:ext){
   while(d.gL[x]<=d.gR[x]&&d.off[x].test(d.gL[x]))++d.gL[x];
   while(d.gL[x]<=d.gR[x]&&d.off[x].test(d.gR[x]))--d.gR[x];
   if(d.gL[x]>d.gR[x])return false;
  }
  // A partial original precedence propagation is always necessary:
  // predecessor gap <= successor gap (doesn't force actual positions).
  for(int x:M.top)if(own[x]<0)for(int y:M.next[x])if(own[y]<0)d.gL[y]=std::max(d.gL[y],d.gL[x]);
  for(auto it=M.top.rbegin();it!=M.top.rend();++it)if(own[*it]<0)for(int y:M.next[*it])if(own[y]<0)d.gR[*it]=std::min(d.gR[*it],d.gR[y]);
  for(int x:ext)if(d.gL[x]>d.gR[x])return false;
  return true;
 }
 template<class Stop>
 Relax solveFlow(Domain d,Stop stop)const{
  Relax z;if(!ok||!normalize(d))return z;
  using interval_warm::Flow;
  int s=1,i0=2,p=i0+m,t=p+k+1,TT=t+1;
  Flow F(TT+1);
  std::vector<int>B(TT+1),edge(k);
  B[s]=m;B[t]=-m;
  std::vector<std::vector<std::pair<int,int>>> data(m);
  for(int j=0;j<m;++j){
   if(stop()){z.complete=false;return z;}
   int x=ext[j];F.edge(s,i0+j,1,0);
   for(int i=d.gL[x];i<=d.gR[x];++i)if(!d.off[x].test(i)){
    int e=F.edge(i0+j,p+i,1,price[x][i]);++z.edges;data[j].emplace_back(e,i);
   }
   if(data[j].empty())return z;
  }
  for(int j=0;j<k;++j){
   edge[j]=F.edge(p+j,p+j+1,d.R[j]-d.L[j],0);
   B[p+j]-=d.L[j];B[p+j+1]+=d.L[j];
  }
  F.edge(p+k,t,m,0);int need=0;
  for(int j=1;j<TT;++j){
   if(B[j]>0)need+=B[j],F.edge(0,j,B[j],0);
   if(B[j]<0)F.edge(j,TT,-B[j],0);
  }
  std::vector<interval_warm::I> phi(TT+1);
  I value=constant;
  for(int j=0;j<need;++j){
   if(stop()){z.complete=false;return z;}
   auto[a,b]=F.augment(0,TT,phi,stop);++z.aug;z.work=F.work;
   if(a<0){z.complete=false;return z;}if(!a)return z;value+=b;
  }
  z.where.assign(n+1,-1);z.volume.assign(k+1,0);z.start.resize(k);z.amount.resize(k);
  I checked=constant;
  for(int j=0;j<m;++j)for(auto[e,i]:data[j])if(F.sent(i0+j,e)){
   int x=ext[j];assert(z.where[x]<0);z.where[x]=i;++z.volume[i];checked+=price[x][i];
  }
  for(int x:ext)assert(z.where[x]>=0);
  int l=0;
  for(int j=0;j<k;++j){
   z.amount[j]=F.sent(p+j,edge[j])+d.L[j];
   l+=z.volume[j];assert(z.amount[j]==l);z.start[j]=prefix[j]+l+1;
  }
  assert(l+z.volume[k]==m&&checked==value);
  z.fee=value;z.ok=true;return z;
 }
 Geometry geometry(const Relax&z)const{
  Geometry q;assert(z.ok);q.word.assign(n,0);
  std::vector<std::vector<int>> R(k+1);
  std::vector<int> L(n+1),H(n+1);
  for(int j=0;j<k;++j)for(int i=0;i<int(W[j].size());++i)q.word[z.start[j]+i-1]=W[j][i];
  for(int x:ext){int j=z.where[x];R[j].push_back(x);}
  for(auto[x,y]:g.arcs)if(own[x]<0&&own[y]<0&&z.where[x]>z.where[y]){
   q.bad=1;q.x=x;q.y=y;return q;
  }
  for(int j=0;j<=k;++j){
   int a=j?z.start[j-1]+int(W[j-1].size()):1,b=j<k?z.start[j]-1:n;
   assert(b-a+1==int(R[j].size()));
   for(int x:R[j]){
    L[x]=std::max(a,M.L[x]);H[x]=std::min(b,M.R[x]);
    if(L[x]>H[x]){q.bad=2;q.x=x;q.gap=j;q.bound=L[x]>b?0:1;return q;}
   }
  }
  for(int x:M.top)if(own[x]<0)for(int y:M.next[x])if(own[y]<0&&z.where[x]==z.where[y])L[y]=std::max(L[y],L[x]+1);
  for(auto it=M.top.rbegin();it!=M.top.rend();++it)if(own[*it]<0)
   for(int y:M.next[*it])if(own[y]<0&&z.where[*it]==z.where[y])H[*it]=std::min(H[*it],H[y]-1);
  for(int j=0;j<=k;++j){
   int a=j?z.start[j-1]+int(W[j-1].size()):1,b=j<k?z.start[j]-1:n;
   for(int x:R[j])if(L[x]>H[x]){q.bad=3;q.gap=j;q.roster=std::move(R[j]);return q;}
   sort(R[j].begin(),R[j].end(),[&](int x,int y){return std::pair{L[x],H[x]}<std::pair{L[y],H[y]};});
   std::priority_queue<std::pair<int,int>,std::vector<std::pair<int,int>>,std::greater<std::pair<int,int>>> ready;
   int i=0;
   for(int t=a;t<=b;++t){
    while(i<int(R[j].size())&&L[R[j][i]]<=t){int x=R[j][i++];ready.emplace(H[x],x);}
    if(ready.empty()||ready.top().first<t){q.bad=3;q.gap=j;q.roster=std::move(R[j]);return q;}
    auto[d,x]=ready.top();ready.pop();q.word[t-1]=x;
   }
   assert(ready.empty()&&i==int(R[j].size()));
  }
  return q;
 }
 template<class Stop>
 Opt solve(int cap,Stop stop)const{
  Opt R;if(!ok)return R;
  auto dfs=[&](auto&self,Domain d)->void{
   if(stop()||R.nodes>=cap){R.complete=false;return;}++R.nodes;
   auto z=solveFlow(d,stop);++R.flows;R.augment+=z.aug;
   if(R.nodes==1)R.root=z;
   if(!z.complete){R.complete=false;return;}
   if(!z.ok||z.fee>=R.fee||z.fee>g.B){++R.closed;return;}
   auto q=geometry(z);
   if(!q.bad){
    auto v=ownedprobe::full(g,q.word);assert((v.reason==0||v.reason==4)&&v.c>=z.fee);
    if(exactFee)assert(v.c==z.fee&&!v.reason);
    R.ok=true;R.fee=z.fee;R.real=v;R.points=std::move(z);R.plan=std::move(q);return;
   }
   if(q.bad==1){
    ++R.branchD;int x=q.x,y=q.y,h=(z.where[x]+z.where[y])/2;
    auto a=d;a.gR[x]=std::min(a.gR[x],h);self(self,std::move(a));
    if(R.complete){d.gL[y]=std::max(d.gL[y],h+1);self(self,std::move(d));}
   }else if(q.bad==2){
    ++R.branchDate;int j=q.gap,x=q.x;
    auto a=d;a.off[x].set(j);self(self,std::move(a));
    if(!R.complete)return;
    d.gL[x]=d.gR[x]=j;
    if(q.bound==0){ // actual gap ends too early; only enlarge its leading cumulative volume
     if(j<k){d.L[j]=std::max(d.L[j],M.L[x]-prefix[j]);self(self,std::move(d));}
    }else if(j>0){
     d.R[j-1]=std::min(d.R[j-1],M.R[x]-prefix[j]-1);self(self,std::move(d));
    }
   }else{
    int j=q.gap;++R.branchHall;
    for(int i:{j-1,j})if(i>=0&&i<k){
     int x=z.amount[i];
     if(d.L[i]<x){auto a=d;a.R[i]=x-1;self(self,std::move(a));if(!R.complete)return;}
     if(d.R[i]>x){auto a=d;a.L[i]=x+1;self(self,std::move(a));if(!R.complete)return;}
     d.L[i]=d.R[i]=x;
    }
    for(int x:q.roster){
     auto a=d;a.off[x].set(j);self(self,std::move(a));if(!R.complete)return;
     d.gL[x]=d.gR[x]=j;
    }
   }
  };
  dfs(dfs,bounds);return R;
 }
};
}
