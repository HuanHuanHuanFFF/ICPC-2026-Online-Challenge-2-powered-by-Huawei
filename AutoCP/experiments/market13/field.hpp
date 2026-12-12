// This file is inserted into namespace defect, after tab[].
int marketMode;
extern bool reachPorts;
namespace market {
float pairFee[N][N], slot[N][N];
int where[N];
// x is moved to the gap after k in s. Every ancestor to the right of
// that gap, or descendant to its left, has to travel as well. Take
// a first-order field over that forced ideal; clip the very long tail.
void field(const Route &s,bool forced) {
    ll o[N]{},p[N]{};
    for(int k=1;k<=n;++k) {
        int x=s.a[k]; where[x]=k;
        o[k]=o[k-1]+len[x]; p[k]=p[k-1]+price[x];
    }
    static float own[N][N];
    for(int x=1;x<=n;++x)for(int k=0;k<=n;++k) {
        int t=where[x];
        int d=max(0,max(k-t,t-k-1));
        own[x][k]=float(((o[k]-o[t])*price[x]-(p[k]-p[t])*len[x])*unitCost+1.1*d/n);
    }
    for(int x=1;x<=n;++x)for(int r:{-1,1}) {
        int cnt=0,ids[N];
        int t=where[x], k=t-(r==-1);
        for(;k>=0 && k<=n;k+=r) {
            if(k+1<lo[x]||k>hi[x]) {
                slot[x][k]=9;
                continue;
            }
            int y=s.a[k+(r<0)];
            if(forced && (r>0?after[x][y]:before[x][y]))ids[cnt++]=y;
            float z=own[x][k];
            for(int q=0;q<min(cnt,24);++q)z+=own[ids[q]][k];
            z+=.35f*cnt;
            slot[x][k]=clamp(z,-1.f,8.f);
        }
    }
    int stride=6;
    for(int x=1;x<=n;++x) {
        pairFee[0][x]=.5f*slot[x][0];
        pairFee[x][0]=.5f*slot[x][n];
        for(int y:goodNext[x]) {
            int p=where[x], q=where[y]-1;
            float t=min(slot[x][p]+slot[y][p],slot[x][q]+slot[y][q]);
            int l=max({lo[x]-1,lo[y]-1,1}),r=min({hi[x],hi[y],n-1});
            for(int k=l;k<=r;k+=stride)
                t=min(t,slot[x][k]+slot[y][k]);
            pairFee[x][y]=.5f*t;
        }
    }
}
// Log entropy regularized assignment, solved by scaling its Gibbs kernel.
// Unconverged prices still provide a dual-feasible tangent after row repair.
double left[N],right[N];
static double h[N][N];
void prices(const Route &s) {
    int mode=marketMode%10;
    bool use=mode>=2;
    if(use) field(s,mode>=3);
    double tau=.122;
    double u[N],v[N],du[N],dv[N],old=0;
    fill_n(v,n+1,1.);
    for(int x=0;x<=n;++x) {
        double t=-1e30;
        for(int y=0;y<=n;++y) {
            h[x][y]=0;
            if(globalSearch::loss[x][y]>1e20)continue;
            t=max(t,double(tab[x][y].value-(use?pairFee[x][y]:0)));
        }
        du[x]=t;
        for(int y=0;y<=n;++y) if(globalSearch::loss[x][y]<1e20) {
            double z=tab[x][y].value-(use?pairFee[x][y]:0);
            h[x][y]=exp(max(-55.,(z-t)/tau));
        }
    }
    for(int j=0;j<14;++j) {
        fill_n(dv,n+1,0.);
        for(int x=0;x<=n;++x) {
            double t=0;
            for(int y=0;y<=n;++y)t+=h[x][y]*v[y];
            u[x]=1/t;
            for(int y=0;y<=n;++y)dv[y]+=u[x]*h[x][y];
        }
        for(int y=0;y<=n;++y)v[y]=1/dv[y];
    }
    for(int x=0;x<=n;++x) {
        left[x]=du[x]-tau*log(u[x]);
        right[x]=-tau*log(v[x]);
    }
    // Match the baseline level of credit at the anchor, to isolate ranking.
    for(int k=0;k<=n;++k){
        int x=s.a[k], y=s.a[k+1];
        old+=tab[x][y].credit-(left[x]+right[y]-tab[x][y].value);
    }
    old=clamp(old/(n+1),-.4,.55);
    for(int x=0;x<=n;++x)for(int y=0;y<=n;++y) {
        if(globalSearch::loss[x][y]>1e20)continue;
        auto &a=tab[x][y];
        double t=left[x]+right[y]-a.value+old;
        if(mode==4)t+=.35*clamp(pairFee[x][y],-.7f,.7f);
        if(mode!=5)a.credit=max(0.,.15*a.credit+.85*t);
    }
    if(marketMode>=10 && reachPorts) {
        for(int x=1;x<=n;++x) {
            auto rank=[](int i,int j){
                return tab[i][j].credit+.60f*pairFee[i][j]-.13f*tab[i][j].value;
            };
            auto &a=goodNext[x],&b=goodPrev[x];
            partial_sort(a.begin(),a.begin()+min(24,(int)a.size()),a.end(),
                [&](int i,int j){return rank(x,i)<rank(x,j);});
            partial_sort(b.begin(),b.begin()+min(24,(int)b.size()),b.end(),
                [&](int i,int j){return rank(i,x)<rank(j,x);});
        }
    }
}
}
