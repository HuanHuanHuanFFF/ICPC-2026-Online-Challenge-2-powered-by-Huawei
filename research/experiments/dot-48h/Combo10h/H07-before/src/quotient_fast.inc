bool build(Map& q,const Plan&a,const Plan&b,double end){
 int p[N]={},r[N]={},cycle[N],part[N];
 fill(cycle,cycle+N,-2);fill(part,part+N,-1);
 for(int i=1;i<=n;++i){p[a.a[i]]=i;r[b.a[i]]=i;if(a.a[i]==b.a[i])cycle[a.a[i]]=-1;}
 int nr=0;
 for(int i=1;i<=n;++i)if(cycle[a.a[i]]==-2){for(int j=i;cycle[a.a[j]]==-2;j=p[b.a[j]])cycle[a.a[j]]=nr;++nr;}
 if(!nr)return false;raw+=nr;

 // An A/B slot has a single relative-cycle owner. Mixed precedence gives an implication.
 vector<int> edges[N];
 for(int x=1;x<=n;++x)if(cycle[x]>=0)for(int y:V[x].suc)if(cycle[y]>=0&&cycle[x]!=cycle[y]){
    if(r[x]>p[y])edges[cycle[x]].push_back(cycle[y]),++hard;
    if(p[x]>r[y])edges[cycle[y]].push_back(cycle[x]),++hard;
 }
 int order[N]={},low[N],stack[N],top=0,epoch=0,component=0;
 auto dfs=[&](auto&& self,int x)->void{
    order[x]=low[x]=++epoch;stack[top++]=x;
    for(int y:edges[x]){
       if(!order[y]){self(self,y);low[x]=min(low[x],low[y]);}
       else if(part[y]<0)low[x]=min(low[x],order[y]);
    }
    if(low[x]==order[x]){int y;do{y=stack[--top];part[y]=component;}while(y!=x);++component;}
 };
 for(int x=0;x<nr;++x)if(!order[x])dfs(dfs,x);
 if(component>K||cpu()>=end)return false;
 int m=0,rank[N];fill(rank,rank+component,-1);
 for(int i=0;i<nr;++i){if(rank[part[i]]<0)rank[part[i]]=m++;part[i]=rank[part[i]];}
 q.raw=nr;q.m=m;merged+=nr-m;parts+=m;
 for(int x=1;x<=n;++x)q.ids[x]=cycle[x]<0?-1:part[cycle[x]];
 for(int x=0;x<nr;++x)for(int y:edges[x])if(part[x]!=part[y])q.need[part[x]]|=U(1)<<part[y];
 for(int j=0;j<m;++j)for(int i=0;i<m;++i)if(q.need[i]>>j&1)q.need[i]|=q.need[j];
 for(int i=0;i<m;++i)for(U s=q.need[i];s;s&=s-1)q.who[__builtin_ctz(s)]|=U(1)<<i;

 // The exact edge-quality and risk polynomial is especially local: a slot has at most one owner.
 auto value=[](int x,int y)->Triple{const auto e=E[x][y];return {0,e.g,e.e};};
 for(int i=1;i<n;++i){
    const int x=q.ids[a.a[i]],y=q.ids[a.a[i+1]];
    if(x<0&&y<0)continue;
    const auto base=value(a.a[i],a.a[i+1]),full=value(b.a[i],b.a[i+1]);
    if(x==y){q.gain[x]=q.gain[x]+full-base;continue;}
    const auto xa=value(b.a[i],a.a[i+1]),ya=value(a.a[i],b.a[i+1]);
    if(x>=0)q.gain[x]=q.gain[x]+xa-base;
    if(y>=0)q.gain[y]=q.gain[y]+ya-base;
    if(x>=0&&y>=0){const auto z=full+base-xa-ya;q.mix[x][y]=q.mix[x][y]+z;q.mix[y][x]=q.mix[y][x]+z;}
 }

 // C-Cbase = sum prefixO(pos)*p(pos). A sweep computes its exact constant/unary/pair
 // factorization. SuffixP accounts for changing prefixO against all unchanged base rates.
 ll suffixP=0,prefixO=0,delta[K]={};U active=0;
 for(int i=1;i<=n;++i)suffixP+=V[a.a[i]].p;
 for(int i=1;i<=n;++i){
    if(!(i&31)&&cpu()>=end)return false;
    const int u=a.a[i],v=b.a[i],k=q.ids[u];
    suffixP-=V[u].p;
    if(k>=0){
       const ll dp=V[v].p-V[u].p,od=V[v].o-V[u].o;
       q.gain[k].cost+=(prefixO+delta[k])*dp+od*suffixP;
       if(dp)for(U s=active&~(U(1)<<k);s;s&=s-1){
          const int j=__builtin_ctz(s);const ll d=delta[j]*dp;q.mix[j][k].cost+=d;q.mix[k][j].cost+=d;
       }
       delta[k]+=od;if(delta[k])active|=U(1)<<k;else active&=~(U(1)<<k);
    }
    prefixO+=V[u].o;
 }
 if(active)return false; // Every component is a union of full slot cycles.
 for(int i=m;i--;){
    q.lower[i]=q.lower[i+1]+neg(q.gain[i]);
    for(int j=i+1;j<m;++j)q.lower[i]=q.lower[i]+neg(q.mix[i][j]);
 }
 for(int x=0;x<m;++x)for(int j=m;j--;)q.loCross[x][j]=q.loCross[x][j+1]+neg(q.mix[x][j]);
 return cpu()<end;
}
