// Offline exact module for a promised subclass, with independent standard input.
// Exit 2 means not applicable. Exit 3 means that the search stopped early.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <ctime>
#include <vector>
#include <utility>
using namespace std;
using I=long long;
const int N=502;
int n,rate[N],out0[N],lo[N],hi[N],G[N][N],slot[N][2],part[N],pos[N][2],bit[N],opt[N],groups;
int seen[N],degree0[N],links[N][2];
I target,base,quality,champ=-1,leaves,nodes;
bool stop;
vector<pair<int,int>> arc[N];
bool setup(){
    int L,m,q;
    if(scanf("%d%d%lld",&n,&L,&target)!=3)return false;
    for(int x=1;x<=n;x++){
        double v;if(scanf("%lf%d%d%d",&v,&out0[x],&rate[x],&q)!=4||rate[x]!=rate[1])return false;
        base+=I(L)*rate[x]+I(out0[x])*q;
        quality+=llround(1000*v);
    }
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++){
        double v;if(scanf("%lf",&v)!=1)return false;G[i][j]=int(llround(v*1000));
    }
    int common=-1;
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++){
        double v;if(scanf("%lf",&v)!=1)return false;
        if(i!=j){
            int w=int(llround(1000*v));
            if(common<0)common=w;
            if(w!=common)return false;
        }
    }
    if(scanf("%d",&m)!=1)return false;
    vector<pair<int,int>> edges(m);
    for(auto &p:edges)if(scanf("%d%d",&p.first,&p.second)!=2)return false;
    I b=1;
    for(int i=1;i<=n;i++){
        if(scanf("%d%d",&lo[i],&hi[i])!=2)return false;
        int den=lo[i]+hi[i]-lo[1]-hi[1];
        if(den)b=(out0[1]-out0[i])/den;
        for(int j:{lo[i],hi[i]}){
            if(degree0[j]==2)return false;
            links[j][degree0[j]++]=i;
        }
    }
    if(b<=0)return false;
    I a=out0[1]+b*(lo[1]+hi[1]),limit=base;
    for(int i=1;i<=n;i++){
        if(out0[i]!=a-b*(lo[i]+hi[i])||degree0[i]!=2)return false;
        limit+=rate[1]*(I(n)*out0[i]-a*i+b*(I(i)*i+lo[i]*hi[i]));
    }
    if(limit!=target)return false;
    for(int t=1;t<=n;t++)if(!seen[t]){
        int x=t,k=lo[t],g=lo[t]==hi[t]?0:++groups;
        do{
            if(seen[x])return false;
            seen[x]=1;part[x]=g;pos[x][0]=k;pos[x][1]=lo[x]+hi[x]-k;
            slot[k][0]=x;x=links[k][0]+links[k][1]-x;slot[k][1]=x;
            k=lo[x]+hi[x]-k;
        }while(x!=t);
    }
    for(auto e:edges)arc[max(part[e.first],part[e.second])].push_back(e);
    return true;
}
void solve(int k){
    if(stop)return;
    if((++nodes&511)==0&&clock()>3.75*CLOCKS_PER_SEC){stop=true;return;}
    for(auto [x,y]:arc[k])if(pos[x][bit[part[x]]]>=pos[y][bit[part[y]]])return;
    if(k<groups){for(int b=0;b<=1;b++)bit[k+1]=b,solve(k+1);return;}
    ++leaves;
    int last=0,p[N];I sum=quality;
    for(int i=1;i<=n;i++){
        p[i]=slot[i][bit[part[slot[i][0]]]];
        sum+=G[last][p[i]];last=p[i];
    }
    if(sum>champ)champ=sum,copy_n(p+1,n,opt+1);
}
int main(){
    if(!setup())return 2;
    solve(0);
    fprintf(stderr,"%d %lld %lld %lld %.6f\n",groups,leaves,nodes,champ,clock()/double(CLOCKS_PER_SEC));
    if(champ<0)return 3;
    for(int i=1;i<=n;i++)printf("%d%c",opt[i],i<n?' ':'\n');
    return stop?3:0;
}
