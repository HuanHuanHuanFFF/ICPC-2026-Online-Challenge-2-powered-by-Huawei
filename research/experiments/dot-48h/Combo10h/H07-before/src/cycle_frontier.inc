namespace CycleFrontier {
using CycleQuotient::Triple;
using Bit=bitset<N>;
using Arc=pair<int,Triple>;
int calls,groups,widths,states,added,dropped,complete,wins,abortWidth,hardCuts,peaks;double gained,paid;
struct Graph{int m=0,from[N],last[N];vector<Arc> row[N]; vector<int> deny[N];Triple unary[N];ll later[N+1]={};};
bool form(Graph& g,const Plan&a,const Plan&b,double end){
 int at[N]={},bt[N]={},rawId[N],cc[N];fill(rawId,rawId+N,-2);fill(cc,cc+N,-1);
 for(int i=1;i<=n;++i){at[a.a[i]]=i;bt[b.a[i]]=i;if(a.a[i]==b.a[i])rawId[a.a[i]]=-1;}
 int raw=0;
 for(int p=1;p<=n;++p)if(rawId[a.a[p]]==-2){for(int j=p;rawId[a.a[j]]==-2;j=at[b.a[j]])rawId[a.a[j]]=raw;++raw;}
 if(!raw)return false;
 vector<int> graph[N];
 for(int x=1;x<=n;++x)if(rawId[x]>=0)for(int y:V[x].suc)if(rawId[y]>=0&&rawId[x]!=rawId[y]){
    if(bt[x]>at[y])graph[rawId[x]].push_back(rawId[y]);
    if(at[x]>bt[y])graph[rawId[y]].push_back(rawId[x]);
 }
 int seen[N]={},low[N],stack[N],len=0,next=0,count=0;
 auto dfs=[&](auto&&self,int x)->void{
    low[x]=seen[x]=++next;stack[len++]=x;
    for(int y:graph[x])if(!seen[y])self(self,y),low[x]=min(low[x],low[y]);else if(cc[y]<0)low[x]=min(low[x],seen[y]);
    if(low[x]==seen[x]){int q;do{q=stack[--len];cc[q]=count;}while(x!=q);++count;}
 };
 for(int i=0;i<raw;++i)if(!seen[i])dfs(dfs,i);
 int rank[N],m=0;fill(rank,rank+count,-1);
 for(int i=0;i<raw;++i){if(rank[cc[i]]<0)rank[cc[i]]=m++;cc[i]=rank[cc[i]];}
 g.m=m;groups=max(groups,m);
 for(int x=1;x<=n;++x)g.from[x]=rawId[x]<0?-1:cc[rawId[x]];
 vector<Triple> tr(m*m);
 vector<unsigned char> forbidden(m*m);
 auto ix=[m](int x,int y){if(x<y)swap(x,y);return x*m+y;};
 for(int i=0;i<m;++i)g.last[i]=i;
 for(int x=0;x<raw;++x)for(int y:graph[x])if(cc[x]!=cc[y])forbidden[ix(cc[x],cc[y])]|=cc[x]<cc[y]?4:2;
 auto v=[](int i,int j)->Triple{return {0,E[i][j].g,E[i][j].e};};
 for(int i=1;i<n;++i){
    int x=g.from[a.a[i]],y=g.from[a.a[i+1]];
    if(x<0&&y<0)continue;
    Triple t=v(a.a[i],a.a[i+1]),w=v(b.a[i],b.a[i+1]);
    if(x==y){g.unary[x]=g.unary[x]+w-t;continue;}
    Triple c=v(b.a[i],a.a[i+1]),d=v(a.a[i],b.a[i+1]);
    if(x>=0)g.unary[x]=g.unary[x]+c-t;
    if(y>=0)g.unary[y]=g.unary[y]+d-t;
    if(x>=0&&y>=0)tr[ix(x,y)]=tr[ix(x,y)]+w+t-c-d;
 }
 ll suffix=0,base=0,delta[N]={};Bit active;
 for(int i=1;i<=n;++i)suffix+=V[a.a[i]].p;
 for(int i=1;i<=n;++i){
    if(!(i&31)&&cpu()>=end)return false;
    int x=a.a[i],y=b.a[i],o=g.from[x];suffix-=V[x].p;
    if(o>=0){
       const ll dp=V[y].p-V[x].p,dO=V[y].o-V[x].o;
       g.unary[o].cost+=(base+delta[o])*dp+dO*suffix;
       if(dp)for(size_t j=active._Find_first();j<size_t(m);j=active._Find_next(j))if(int(j)!=o)tr[ix(o,j)].cost+=delta[j]*dp;
       delta[o]+=dO;active.set(o,delta[o]!=0);
    }
    base+=V[x].o;
 }
 if(active.any())return false;
 Triple cert{a.c,a.g,a.e};g.later[m]=0;
 for(int i=m;i--;){
    g.later[i]=g.later[i+1]+min(0LL,g.unary[i].cost);
    cert=cert+g.unary[i];
    for(int j=0;j<i;++j){
       const Triple t=tr[ix(i,j)];const auto f=forbidden[ix(i,j)];
       if(!f&&!CycleQuotient::useful(t))continue;
       g.last[j]=max(g.last[j],i);g.row[i].emplace_back(j,t);g.deny[i].push_back(f);cert=cert+t;
       g.later[i]+=min(0LL,t.cost);
    }
 }
 return cert.cost==b.c&&cert.g==b.g&&cert.r==b.e&&cpu()<end;
}
struct Label{Triple t;int parent;};
bool pareto(Triple a,Triple b){return a.cost<=b.cost&&a.r<=b.r&&a.g>=b.g;}
bool run(Plan&out,const Plan&a,const Plan&b,double end,int cap=-1){
 const double start=cpu();if(start+.003>=end||a.c>B||b.c>B)return false;
 ++calls;Graph g{};
 if(!form(g,a,b,min(end-.001,start+.024)))return false;
 const int m=g.m;
 vector<int> before,trail;
 vector<vector<Label>> roster(1),next;
 roster[0].push_back({{a.c,a.g,a.e},-1});
 const int initialDrop=dropped;int moves=0;
 for(int i=0;i<m;++i){
    if(cpu()+.0006>=end)return false;
    int rank[N],to[N],w=before.size();fill(rank,rank+m,-1);fill(to,to+m,-1);
    for(int k=0;k<w;++k)rank[before[k]]=k;
    vector<int> after;
    for(int k:before)if(g.last[k]>i){to[k]=after.size();after.push_back(k);}
    if(g.last[i]>i){to[i]=after.size();after.push_back(i);}
    const int z=after.size();widths=max({widths,w,z});if(w>10||z>10){++abortWidth;return false;}
    next.clear();next.resize(1<<z);const int ceiling=cap>=0?cap:max(8,(160>>max(0,z-1)));
    for(int pos=0;pos<(1<<w);++pos)if(!roster[pos].empty()){
       if((++states&31)==0&&cpu()+.00025>=end)return false;
       int index=0;for(int j=0;j<w;++j)if((pos>>j&1)&&to[before[j]]>=0)index|=1<<to[before[j]];
       const int newOne=to[i]>=0?1<<to[i]:0;
       bool bad0=false,bad1=false;Triple delta=g.unary[i];
       for(size_t j=0;j<g.row[i].size();++j){
          int s=g.row[i][j].first;if(rank[s]<0)return false;
          if(pos>>rank[s]&1){bad0|=g.deny[i][j]&4;delta=delta+g.row[i][j].second;}
          else bad1|=g.deny[i][j]&2;
       }
       for(const auto& label:roster[pos])for(int b=0;b<2;++b){
          if(!(++moves&127)&&cpu()+.00015>=end)return false;if((b?bad1:bad0))continue;Triple t=b?label.t+delta:label.t;
          if(t.cost+g.later[i+1]>B){++hardCuts;continue;}
          auto& lst=next[index|(b?newOne:0)];
          bool dominated=false;for(const auto& x:lst)if(pareto(x.t,t)){dominated=true;break;}
          if(dominated)continue;
          erase_if(lst,[&](const auto& x){return pareto(t,x.t);});
          if(ceiling&&int(lst.size())>=ceiling){
              auto weak=[&](const Triple& h){return double(h.g)/max(1,a.g)-h.cost*invB-.000002*h.r;};
              int k=0;for(int j=1;j<int(lst.size());++j)if(weak(lst[j].t)<weak(lst[k].t))k=j;
              ++dropped;if(weak(t)<=weak(lst[k].t))continue;
              lst[k]=lst.back();lst.pop_back();
          }
          if(trail.size()>=2500000)return false;
          lst.push_back({t,int(trail.size())});trail.push_back(2*(label.parent+1)+b);++added;peaks=max(peaks,int(lst.size()));
       }
    }
    roster.swap(next);before.swap(after);
 }
 if(roster.size()!=1)return false;
 complete+=initialDrop==dropped;paid+=cpu()-start;
 double goal=max(a.value(),b.value()),value=goal;const Label* chosen=nullptr;
 for(const auto& x:roster[0])if(x.t.cost<=B){double s=CycleQuotient::measure(x.t);if(s>value+1.e-13)chosen=&x,value=s;}
 if(!chosen)return false;
 Bit mask;for(int i=m,j=chosen->parent;i--;){if(j<0)return false;int r=trail[j];mask.set(i,r&1);j=(r>>1)-1;}
 out=a;for(int i=1;i<=n;++i){const int k=g.from[a.a[i]];if(k>=0&&mask[k])out.a[i]=b.a[i];}
 out.assess();if(out.c!=chosen->t.cost||out.g!=chosen->t.g||out.e!=chosen->t.r||out.c>B)return false;
 Bit seen;for(int i=1;i<=n;++i){int x=out.a[i];if(x<1||x>n||seen[x]||V[x].l>i||V[x].r<i||(anc[x]&~seen).any())return false;seen.set(x);}
 gained=max(gained,value-goal);++wins;return true;
}
}
