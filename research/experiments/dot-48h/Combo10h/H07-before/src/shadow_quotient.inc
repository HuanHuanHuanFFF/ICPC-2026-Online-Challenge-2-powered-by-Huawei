namespace ShadowQuotient {
constexpr int K=21;
using U=uint32_t;
using Bits=bitset<N>;
struct Triple{ll cost;int g,r;};
inline Triple operator+(Triple a,Triple b){return {a.cost+b.cost,a.g+b.g,a.r+b.r};}
inline Triple operator-(Triple a,Triple b){return {a.cost-b.cost,a.g-b.g,a.r-b.r};}
inline bool useful(Triple a){return a.cost||a.g||a.r;}
struct Map{
 int raw,m,ids[N];U need[K],who[K],conflict[K],ban;Triple gain[K],mix[K][K];
 Triple lower[K+1],loCross[K][K+1];
};
int runs,raw,merged,parts,hard,profiles,full,deadC,deadValue,wins,leaves,reached,shapes;
double paid,proof;
inline double measure(Triple a){return (a.g==0&&n>1?-60.:log(double(max(a.g,1))))-a.cost*invB-.000002*a.r;}
inline Triple neg(Triple a){return {min(0LL,a.cost),max(0,a.g),min(0,a.r)};}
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
 for(int x=1;x<=n;++x){
    int k=q.ids[x];if(k>=0&&(r[x]<V[x].l||r[x]>V[x].r))q.ban|=U(1)<<k;
    for(int y:V[x].suc){
       int l=q.ids[y];
       if(k>=0&&l<0&&r[x]>p[y])q.ban|=U(1)<<k;
       if(l>=0&&k<0&&p[x]>r[y])q.ban|=U(1)<<l;
       if(k>=0&&l>=0&&r[x]>r[y]){
          if(k==l)q.ban|=U(1)<<k;
          else q.conflict[k]|=U(1)<<l,q.conflict[l]|=U(1)<<k;
       }
    }
 }

 for(int j=0;j<m;++j)for(int i=0;i<m;++i)if(q.need[i]>>j&1)q.need[i]|=q.need[j];
 for(int i=0;i<m;++i)if((q.need[i]&q.ban)||(q.need[i]&q.conflict[i]))q.ban|=U(1)<<i;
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
bool run(Plan&out,const Plan&a,const Plan&b,double end,bool onlyOld=false){
 const double start=cpu();if(start+.004>=end||n<3||a.c>B)return false;++runs;
 Map d{};if(!build(d,a,b,min(end-.0004,start+.065)))return false;++shapes;
 Triple selected{};U answer=0,step=0;double best=a.value();
 const Triple base{a.c,a.g,a.e};const int m=d.m;bool done=true,found=false;

 // Verify the factorization on the all-new parent before using even one masked hybrid.
 Triple verify=base;for(int i=0;i<m;++i){verify=verify+d.gain[i];for(int j=i+1;j<m;++j)verify=verify+d.mix[i][j];}
 if(verify.cost!=b.c||verify.g!=b.g||verify.r!=b.e)return false;
 auto dfs=[&](auto&& rec,int k,U in,U out,Triple f)->void{
    if((++step&63)==0&&cpu()+.0002>=end){done=false;return;}
    if(!done)return;
    if(k==m){
       ++leaves;if(f.cost>B){++deadC;return;}
       double z=measure(f);if(z>best+1.e-13){best=z;selected=f;answer=in;found=true;++wins;}
       return;
    }
    Triple reward=f+d.lower[k],change=d.gain[k];
    for(U s=in;s;s&=s-1){const int i=__builtin_ctz(s);reward=reward+d.loCross[i][k];change=change+d.mix[i][k];}
    if(reward.cost>B){++deadC;return;}
    reward.cost=max(Cbase,reward.cost);reward.r=max(0,reward.r);
    if(measure(reward)<best-2.e-11){++deadValue;return;}
    const U bit=U(1)<<k;int order=(change.g-max(1,a.g)*(change.cost*invB+.000002*change.r)>0);
    for(int j=0;j<2;++j){
        const int h=order^j;
        if(h){if(!(d.ban&bit)&&!(d.conflict[k]&in)&&!(d.need[k]&out))rec(rec,k+1,in|bit,out,f+change);}
        else if(!(d.who[k]&in))rec(rec,k+1,in,out|bit,f);
        if(!done)break;
    }
 };
 dfs(dfs,0,0,0,base);full+=done;profiles+=step;paid+=cpu()-start;
 if(!found)return false;out=a;
 for(int p=1;p<=n;++p){int id=d.ids[a.a[p]];if(id>=0&&(answer>>id&1))out.a[p]=b.a[p];}
 out.assess();if(out.c>B||out.c!=selected.cost||out.g!=selected.g||out.e!=selected.r)return false;
 Bits seen;for(int p=1;p<=n;++p){const int x=out.a[p];if(x<1||x>n||seen[x]||V[x].l>p||V[x].r<p||(anc[x]&~seen).any())return false;seen.set(x);}
 proof=best-(a.value());return true;
}
}
