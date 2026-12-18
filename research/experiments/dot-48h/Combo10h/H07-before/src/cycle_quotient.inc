namespace CycleQuotient {
constexpr int K=21;
using U=uint32_t;
using Bits=bitset<N>;
struct Triple{ll cost;int g,r;};
inline Triple operator+(Triple a,Triple b){return {a.cost+b.cost,a.g+b.g,a.r+b.r};}
inline Triple operator-(Triple a,Triple b){return {a.cost-b.cost,a.g-b.g,a.r-b.r};}
inline bool useful(Triple a){return a.cost||a.g||a.r;}
struct Map{
 int raw,m,ids[N];U need[K],who[K];Triple gain[K],mix[K][K];
 Triple lower[K+1],loCross[K][K+1];
};
int runs,raw,merged,parts,hard,profiles,full,deadC,deadValue,wins,leaves,reached,shapes;
double paid,proof;
inline double measure(Triple a){return (a.g==0&&n>1?-60.:log(double(max(a.g,1))))-a.cost*invB-.000002*a.r;}
inline Triple neg(Triple a){return {min(0LL,a.cost),max(0,a.g),min(0,a.r)};}
bool build(Map& q,const Plan&a,const Plan&b,double end){
 int p[N]={},r[N]={},own[N];fill(own,own+N,-2);
 for(int i=1;i<=n;++i){p[a.a[i]]=i;r[b.a[i]]=i;if(a.a[i]==b.a[i])own[a.a[i]]=-1;}
 const int n0=n;int nr=0;
 for(int i=1;i<=n0;++i)if(own[a.a[i]]==-2){
    for(int j=i;own[a.a[j]]==-2;j=p[b.a[j]])own[a.a[j]]=nr;
    ++nr;
 }
 if(nr==0)return false;raw+=nr;
 Bits reach[N];int id[N];fill(id,id+N,-1);
 for(int i=0;i<nr;++i)reach[i].set(i);
 for(int x=1;x<=n0;++x)if(own[x]>=0)for(int y:V[x].suc)if(own[y]>=0&&own[x]!=own[y]){
    if(r[x]>p[y])reach[own[x]].set(own[y]),++hard;
    if(p[x]>r[y])reach[own[y]].set(own[x]),++hard;
 }
 for(int i=0;i<nr;++i){
    if(!(i&7)&&cpu()>=end)return false;
    for(int j=0;j<nr;++j)if(reach[j][i])reach[j]|=reach[i];
 }
 int m=0,rep[K]={};
 for(int i=0;i<nr;++i)if(id[i]<0){
    if(m==K)return false;rep[m]=i;
    for(int j=0;j<nr;++j)if(reach[i][j]&&reach[j][i])id[j]=m;
    ++m;
 }
 if(m==0)return false;q.raw=nr;q.m=m;merged+=nr-m;parts+=m;
 for(int x=1;x<=n0;++x)q.ids[x]=own[x]<0?-1:id[own[x]];
 for(int x=0;x<m;++x)for(int y=0;y<m;++y)if(y!=x&&reach[rep[x]][rep[y]])q.need[x]|=U(1)<<y,q.who[y]|=U(1)<<x;
 auto add=[&](int x,int y,Triple a,Triple b,Triple c,Triple d){
    if(x<0&&y<0)return;
    if(x==y){q.gain[x]=q.gain[x]+(d-a);return;}
    if(x>=0)q.gain[x]=q.gain[x]+(c-a);
    if(y>=0)q.gain[y]=q.gain[y]+(b-a);
    if(x<0||y<0)return;
    const auto z=d+a-b-c;if(!useful(z))return;
    q.mix[x][y]=q.mix[x][y]+z;q.mix[y][x]=q.mix[y][x]+z;
 };
 auto scorePair=[](int x,int y)->Triple{auto e=E[x][y];return {0,e.g,e.e};};
 for(int i=1;i<n0;++i)if(q.ids[a.a[i]]>=0||q.ids[a.a[i+1]]>=0)
    add(q.ids[a.a[i]],q.ids[a.a[i+1]],scorePair(a.a[i],a.a[i+1]),scorePair(a.a[i],b.a[i+1]),
        scorePair(b.a[i],a.a[i+1]),scorePair(b.a[i],b.a[i+1]));
 for(int x=1;x<=n0;++x){
    if(!(x&7)&&cpu()>=end)return false;
    for(int y=x+1;y<=n0;++y)if(q.ids[x]>=0||q.ids[y]>=0){
       if((p[x]<p[y])==(p[x]<r[y])&&(p[x]<p[y])==(r[x]<p[y])&&(p[x]<p[y])==(r[x]<r[y]))continue;
       const ll lo=ll(V[x].o)*V[y].p,hi=ll(V[y].o)*V[x].p;
       add(q.ids[x],q.ids[y],{p[x]<p[y]?lo:hi,0,0},{p[x]<r[y]?lo:hi,0,0},
           {r[x]<p[y]?lo:hi,0,0},{r[x]<r[y]?lo:hi,0,0});
    }
 }
 for(int i=m;i--;){
    q.lower[i]=q.lower[i+1]+neg(q.gain[i]);
    for(int j=i+1;j<m;++j)q.lower[i]=q.lower[i]+neg(q.mix[i][j]);
 }
 for(int x=0;x<m;++x)for(int j=m;j--;){
    q.loCross[x][j]=q.loCross[x][j+1]+neg(q.mix[x][j]);
 }
 return cpu()<end;
}
bool run(Plan&out,const Plan&a,const Plan&b,double end,bool onlyOld=false){
 const double start=cpu();if(start+.004>=end||n<3||a.c>B||b.c>B)return false;++runs;
 Map d{};if(!build(d,a,b,min(end-.0004,start+.065)))return false;++shapes;
 Triple selected{};U answer=0,step=0;double best=onlyOld?a.value():max(a.value(),b.value());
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
        if(h){if(!(d.need[k]&out))rec(rec,k+1,in|bit,out,f+change);}
        else if(!(d.who[k]&in))rec(rec,k+1,in,out|bit,f);
        if(!done)break;
    }
 };
 dfs(dfs,0,0,0,base);full+=done;profiles+=step;paid+=cpu()-start;
 if(!found)return false;out=a;
 for(int p=1;p<=n;++p){int id=d.ids[a.a[p]];if(id>=0&&(answer>>id&1))out.a[p]=b.a[p];}
 out.assess();if(out.c>B||out.c!=selected.cost||out.g!=selected.g||out.e!=selected.r)return false;
 Bits seen;for(int p=1;p<=n;++p){const int x=out.a[p];if(x<1||x>n||seen[x]||V[x].l>p||V[x].r<p||(anc[x]&~seen).any())return false;seen.set(x);}
 proof=best-(onlyOld?a.value():max(a.value(),b.value()));return true;
}
}
