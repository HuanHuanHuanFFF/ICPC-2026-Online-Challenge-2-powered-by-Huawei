// A certified relaxation for analysis. Each pair excess is distributed to
// four signed incidences of the path. A Hungarian assignment uses the cheapest
// common order of each third job seen from the two endpoints of every arc.
#define main original
#include "../../solvers/CF2291A-Relay-Search-Astra-V16.cpp"
#undef main
namespace cert {
constexpr ll BIG=4000000000LL;
ll F[2][N][N],B[2][N][N];
bool G[2][N][N],known[N][N];
ll raw[N][N],base,charge[N][N];
double cost[N][N],pay[N][N];
int cnt;
double D;
using wide=__int128_t;
constexpr ll scale=1000000000000LL;
// Integer lower bound on (risk charge - gain/D + assigned excess)/(unit).
// Rounding each dual column to an arbitrary integer is allowed. Derive row
// prices as the minimum remaining reduced cost of all allowed arcs.
ll certify(const AssignmentDual&dual){
    ll v[N],bound=0;
    for(int y=0;y<=n;++y)v[y]=llround(dual.v[y]*scale);
    for(int x=0;x<=n;++x){
        ll u=LLONG_MAX;
        for(int y=0;y<=n;++y)if(cost[x][y]<1e4){
            ll risk=edge[x][y].risk*(scale/500000);
            ll gain=(edge[x][y].gain*scale+best.quality-1)/best.quality;
            ll p=ll(wide(charge[x][y])*scale/(4*budget));
            u=min(u,risk-gain+p-v[y]);
        }
        if(u==LLONG_MAX)abort();
        bound+=u+v[x];
    }
    // ceil at the end: (qsum-D)/D + R0/500000 + (C0-base)/B - dual.
    ll cap=ll(wide(qsum-best.quality)*scale/best.quality)
           +best.risk*(scale/500000)
           +ll((wide(best.cost-base)*scale+budget-1)/budget)-bound;
    if(cap<0)abort();
    return cap;
}
void init() {
    base=fixedCost;
    for(int x=1;x<=n;++x)for(int y=x+1;y<=n;++y){
        ll a=len[x]*price[y],b=len[y]*price[x];
        bool xy=before[y][x]||hi[x]<lo[y];
        bool yx=before[x][y]||hi[y]<lo[x];
        base+=xy?a:yx?b:min(a,b);
        raw[x][y]=xy?0:yx?BIG:max(0LL,a-b);
        raw[y][x]=yx?0:xy?BIG:max(0LL,b-a);
        for(int k=0;k<2;++k) {
            F[k][x][y]=B[k][y][x]=raw[x][y];
            F[k][y][x]=B[k][x][y]=raw[y][x];
        }
    }
    for(int x=1;x<=n;++x)B[0][0][x]=F[1][0][x]=BIG;
    for(int x=0;x<=n;++x)for(int y=0;y<=n;++y)
        cost[x][y]=globalSearch::loss[x][y]>1e20?1e5:edge[x][y].risk*2e-6-edge[x][y].gain/D;
}
ll priceArc(int x,int y,bool grad=false){
    ll z=F[0][x][y]+B[1][y][x];
    for(int t=1;t<=n;++t){
        ll a=F[0][x][t]+F[1][y][t],b=B[0][x][t]+B[1][y][t];
        z+=min(a,b);
        if(grad){
            bool left=a<b || (a==b && raw[x][t]+raw[y][t]<=raw[t][x]+raw[t][y]);
            G[0][x][t]=G[1][y][t]=left;
        }
    }
    if(grad) G[0][x][y]=true,G[1][y][x]=false;
    return z;
}
void update(int it) {
    for(int x=1;x<=n;++x)for(int y=1;y<=n;++y)if(raw[x][y]&&raw[x][y]<BIG){
        ll *p[]={&F[0][x][y],&F[1][x][y],&B[0][y][x],&B[1][y][x]};
        int g[]={G[0][x][y],G[1][x][y],!G[0][y][x],!G[1][y][x]};
        int cnt=accumulate(g,g+4,0);
        if(cnt==0||cnt==4)continue;
        ll step=min({raw[x][y],ll(1.1*budget*edgeScale/n),30000000LL});
        step=max(1LL,ll(step*1.35/sqrt(it+1)));
        for(int i=0;i<4;++i)if(!g[i]){
            ll d=min(*p[i]/cnt,step);
            *p[i]-=cnt*d;
            for(int j=0;j<4;++j)if(g[j])*p[j]+=d;
        }
        if(*p[0]+*p[1]+*p[2]+*p[3]!=4*raw[x][y])abort();
    }
}
void solve(int rounds) {
    D=best.quality;init();
    AssignmentDual dual;
    auto upper=[](double value){
        return 100*exp(log(D)+qsum/D-1.-base/double(budget)-value)/(qsum+1e5*(n-1));
    };
    double bestUpper=1e100;
    ll capInt=LLONG_MAX;
    auto rawAP=minAssignment(n+1,[](int x,int y){return cost[x][y];},&dual);
    double real=100*exp(best.value())/(qsum+1e5*(n-1));
    printf("%.6f\t%.6f",real,upper(rawAP.first));
    for(int it=0;it<rounds;++it) {
        double cap=.7*edgeScale;
        for(int x=0;x<=n;++x)for(int y=0;y<=n;++y){
            if(!known[x][y]&&cost[x][y]<dual.u[x]+dual.v[y]+cap)known[x][y]=true;
            if(known[x][y]){
                charge[x][y]=priceArc(x,y);
                pay[x][y]=charge[x][y]*(.25/budget);
            }
        }
        auto metric=[](int x,int y){return cost[x][y]+pay[x][y];};
        auto result=minAssignment(n+1,metric,&dual);
        for(int y=0;y<=n;++y){
            int x=result.second[y];
            priceArc(x,y,true);
        }
        // Dual feasibility against the conservative lower matrix suffices.
        double bound=0;
        for(int x=0;x<=n;++x) {
            double u=1e50;
            for(int y=0;y<=n;++y)u=min(u,metric(x,y)-dual.v[y]);
            bound+=u+dual.v[x];
        }
        double check=0;
        for(int i=0;i<=n;++i)check+=priceArc(best.a[i],best.a[i+1])*(.25/budget);
        if(check>(best.cost-base)/double(budget)+1.e-10)abort();
        bestUpper=min(bestUpper,upper(bound));
        capInt=min(capInt,certify(dual));
        if(it==0||it+1==rounds)printf("\t%.6f",bestUpper);
        update(it);
    }
    printf("\t%.6f\t%.3f\t%lld\n",bestUpper-real,elapsed(),capInt);
}
}
#ifndef TEST_SPRAWL_CERT
int main(int argc,char**argv){
    readInput();prepare();
    ifstream f(argv[1]);for(int i=1;i<=n;++i)if(!(f>>best.a[i]))return 1;
    best.measure();
    globalSearch::priceArcs();
    cert::solve(atoi(argv[2]));
}
#endif
