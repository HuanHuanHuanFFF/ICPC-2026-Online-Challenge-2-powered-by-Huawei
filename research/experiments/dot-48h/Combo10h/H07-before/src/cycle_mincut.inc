namespace CycleMincut {
using V128=__int128_t;
using CycleQuotient::Triple;
using Bit=bitset<N>;
struct Net{
 struct E{int to,rev;V128 c;};
 vector<E> edge[N];int cut[N],at[N],sz,src,dst,runs=0;bool complete=true;
 explicit Net(int n):sz(n+2),src(n),dst(n+1){}
 void add(int u,int v,V128 c){
    if(!c)return;
    edge[u].push_back({v,(int)edge[v].size(),c});
    edge[v].push_back({u,(int)edge[u].size()-1,0});
 }
 bool bfs(){
    int q[N]={};fill(cut,cut+sz,-1);cut[src]=0;int l=0,r=1;q[0]=src;
    while(l<r){int i=q[l++];for(const auto &a:edge[i])if(a.c&&cut[a.to]<0)cut[a.to]=cut[i]+1,q[r++]=a.to;}
    return cut[dst]>=0;
 }
 V128 dfs(int x,V128 lim){
    if(x==dst)return lim;
    for(int& j=at[x];j<int(edge[x].size());++j){
      auto& a=edge[x][j];
      if(!a.c||cut[a.to]!=cut[x]+1)continue;
      V128 u=dfs(a.to,min(lim,a.c));
      if(u){a.c-=u;edge[a.to][a.rev].c+=u;return u;}
    }
    return 0;
 }
 bool run(double end){
    constexpr V128 inf=V128(1)<<116;
    while(bfs()){
       if(cpu()>=end)return false;
       fill(at,at+sz,0);
       while(dfs(src,inf))if(!(++runs&31)&&cpu()>=end)return false;
    }
    return cpu()<end;
 }
};
int calls,built,clean,bad,rounds,over,up,flowSteps,hook,maxCells;
double paid,top;
V128 value(Triple x,int k,int d,int G,bool gonly){
 if(gonly)return x.g;
 return V128(x.g)*B*500000*d-V128(x.cost)*k*G*500000-V128(x.r)*B*G*d;
}
bool one(Plan&out,const Plan&a,const Plan&b,const CycleFrontier::Graph&g,int k,int d,int G,double end,bool gonly){
 const int m=g.m;
 if(!m||cpu()+.0007>=end)return false;++rounds;
 Bit implication[N];vector<pair<int,int>> signs[N];
 vector<pair<int,int>> force;
 struct Pair{int i,j;V128 w;};
 vector<Pair> pair;
 V128 u[N]={};
 auto link=[&](int x,int y,int p){signs[x].emplace_back(y,p);signs[y].emplace_back(x,p);};
 for(int i=0;i<m;++i){
   u[i]=value(g.unary[i],k,d,G,gonly);
   for(size_t j=0;j<g.row[i].size();++j){
      const int y=g.row[i][j].first, h=g.deny[i][j];
      if(h&4)force.emplace_back(y,i),implication[y].set(i),link(y,i,0);
      if(h&2)force.emplace_back(i,y),implication[i].set(y),link(i,y,0);
   }
 }
 for(int h=0;h<m;++h){if(!(h&31)&&cpu()>=end)return false;for(int i=0;i<m;++i)if(implication[i][h])implication[i]|=implication[h];}
 for(int i=0;i<m;++i)for(const auto& q:g.row[i]){
   int j=q.first;V128 w=value(q.second,k,d,G,gonly);
   if(!w)continue;
   if(implication[i][j]){u[i]+=w;continue;}
   if(implication[j][i]){u[j]+=w;continue;}
   link(i,j,w<0);pair.push_back({i,j,w});
 }
 int side[N];fill(side,side+m,-1);
 for(int i=0;i<m;++i)if(side[i]<0){
    int queue[N]={i},f=0,r=1;side[i]=0;
    while(f<r){
       int x=queue[f++];
       for(auto [y,t]:signs[x]){
          const int motive=side[x]^t;
          if(side[y]<0)side[y]=motive,queue[r++]=y;
          else if(side[y]!=motive){++bad;return false;}
       }
    }
 }
 maxCells=max(maxCells,m);Net net(m);V128 terminal[N]={};++clean;
 for(int i=0;i<m;++i)terminal[i]=-2*u[i]*(1-2*side[i]);
 for(const auto& e:pair){
    const int s=1-2*side[e.i],t=1-2*side[e.j];const auto w=e.w*s*t;
    if(w<0)return false;
    terminal[e.i]-=w+2*e.w*s*side[e.j];terminal[e.j]-=w+2*e.w*t*side[e.i];
    net.add(e.i,e.j,w);net.add(e.j,e.i,w);
 }
 const V128 inf=V128(1)<<116;
 for(auto [x,y]:force){if(side[x]!=side[y])return false;if(side[x])swap(x,y);net.add(x,y,inf);}
 for(int i=0;i<m;++i)if(terminal[i]>0)net.add(i,net.dst,terminal[i]);else net.add(net.src,i,-terminal[i]);
 if(!net.run(end))return false;
 flowSteps+=net.runs;
 out=a;
 for(int i=1;i<=n;++i){
   int h=g.from[a.a[i]];if(h<0)continue;
   if((net.cut[h]>=0)^side[h])out.a[i]=b.a[i];
 }
 out.assess();Bit seen;
 for(int p=1;p<=n;++p){
    const int x=out.a[p];if(x<1||x>n||seen[x]||V[x].l>p||V[x].r<p||(anc[x]&~seen).any())return false;seen.set(x);
 }
 return true;
}
bool run(Plan&out,const Plan&a,const Plan&b,double end){
 const double start=cpu();if(start+.003>=end)return false;++calls;
 CycleFrontier::Graph g{};
 if(!CycleFrontier::form(g,a,b,min(end-.001,start+.014)))return false;++built;
 const int G=max(1,max(a.g,b.g));const int K0[6]={1,1,3,2,0,4},D0[6]={1,2,2,1,1,1};
 double best=max(a.value(),b.value()),goal=best;
 for(int j=0;j<6&&cpu()+.001<end;++j){
    Plan q;
    if(!one(q,a,b,g,K0[j],D0[j],G,min(end,cpu()+.005),false))continue;
    if(q.c>B){++over;continue;}
    if(q.value()>best+1.e-13){out=q;best=q.value();++up;}
 }
 paid+=cpu()-start;
 if(best>goal+1.e-13){++hook;top=max(top,best-goal);return true;}
 return false;
}
}
