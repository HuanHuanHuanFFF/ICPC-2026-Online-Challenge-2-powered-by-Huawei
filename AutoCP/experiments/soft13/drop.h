// CF2291A: ruin a set of (potentially nonadjacent) runs, leaving an
// incomplete subsequence. Reinsert them jointly in any order by DP.
#pragma once
namespace soft::drop {
constexpr int K=7, S=1<<K;
struct Job {
    int first,last,l,r,amount,need,low,high;
    ll o,p;
};
struct State {
    double v[K+1];
    unsigned char from[K+1];
};
State table[N][S];
Job block[K];
int owner[N],line[N],bn,k;
ll pref[N],sum[S];
int cnt[S],at[N],ends[N];
double arc[K][K],to[K],from[K],unit;
double w(int x,int y) { return edge[x][y].gain*unit-edge[x][y].risk*2e-6; }
int minCut[K],maxCut[K];
// Jobs must be consecutive runs in the starting order; endpoints of
// holes are *not* pinned. The backbone can interleave jobs arbitrarily.
void solve(int l,int r) {
    auto &a=best.a;
    int full=(1<<k)-1;
    unit=1./max(1,best.quality);
    for(int i=0;i<k;i++) {
        Job &b=block[i];
        b.low=1;b.high=n;b.need=0;
        b.o=b.p=0;
        b.amount=b.last-b.first+1;
        for(int j=b.first;j<=b.last;j++) {
            int x=a[j];
            b.o+=len[x];b.p+=price[x];
            b.low=max(b.low,lo[x]-(j-b.first));
            b.high=min(b.high,hi[x]-(j-b.first));
        }
        for(int j=0;j<k;j++)arc[i][j]=w(a[b.last],a[block[j].first]);
    }
    line[0]=a[l-1];bn=0;
    for(int i=l;i<=r;i++) if(owner[a[i]]<0) {
        int x=a[i];
        at[x]=++bn;line[bn]=x;
        pref[bn]=pref[bn-1]+len[x];
    }
    line[bn+1]=a[r+1];
    for(int t=0;t<k;t++) {
        Job &b=block[t];minCut[t]=0;maxCut[t]=bn;
        for(int j=b.first;j<=b.last;j++) {
            int x=a[j];
            for(int y:pred[x]) {
                if(pos[y]<l)continue;
                if(owner[y]<0)minCut[t]=max(minCut[t],at[y]);
                else if(owner[y]!=t)b.need|=1<<owner[y];
            }
            for(int y:succ[x])if(pos[y]<=r && owner[y]<0)maxCut[t]=min(maxCut[t],at[y]-1);
        }
    }
    for(int m=1;m<=full;m++) {
        const Job &b=block[__builtin_ctz(m)];
        sum[m]=sum[m&(m-1)]+b.o;cnt[m]=cnt[m&(m-1)]+b.amount;
    }
    for(int m=0;m<=full;m++)table[0][m].v[k]=-INF;
    table[0][0].v[k]=0;
    double invB=1./budget;
    for(int i=0;i<=bn;i++) {
        int x=line[i],y=line[i+1];
        for(int t=0;t<k;t++) {
            to[t]=w(x,a[block[t].first]);from[t]=w(a[block[t].last],y);
        }
        double straight=w(x,y);
        for(int m=0;m<=full;m++) {
            State &s=table[i][m];
            int p=l+i+cnt[m];
            ll prefix=pref[i]+sum[m];
            // s.v[t] with last removed run t is supplied by a unique
            // smaller mask. s.v[k] means the backbone was consumed last.
            for(int bits=full^m;bits;bits&=bits-1) {
                int t=__builtin_ctz(bits); const Job &b=block[t];
                State &d=table[i][m|(1<<t)];
                if((b.need&~m)||i<minCut[t]||i>maxCut[t]||p<b.low||p>b.high){
                    d.v[t]=-INF;continue;
                }
                double z=s.v[k]+to[t];int parent=k;
                for(int v=m;v;v&=v-1) {
                    int u=__builtin_ctz(v);double cost=s.v[u]+arc[u][t];
                    if(cost>z)z=cost,parent=u;
                }
                d.v[t]=z-prefix*b.p*invB;d.from[t]=(unsigned char)parent;
            }
            State &d=table[i+1][m];
            if(i<bn && (p<lo[y]||p>hi[y])){d.v[k]=-INF;continue;}
            double z=s.v[k]+straight;int parent=k;
            for(int v=m;v;v&=v-1){
                int u=__builtin_ctz(v);double cost=s.v[u]+from[u];
                if(cost>z)z=cost,parent=u;
            }
            d.v[k]=z-prefix*price[y]*invB;d.from[k]=(unsigned char)parent;
        }
    }
    if(table[bn+1][full].v[k]<=-INF/2)return;
    Route s=best;
    int write=r;
    for(int t=table[bn+1][full].from[k],m=full,i=bn;write>=l;) {
        int u=table[i][m].from[t];
        if(t==k) s.a[write--]=line[i--];
        else {
            for(int j=block[t].last;j>=block[t].first;j--)s.a[write--]=a[j];
            m^=1<<t;
        }
        t=u;
    }
    if(s.a==best.a)return;
    s.measure();
#ifdef AUDIT
    int h[N]{};
    for(int i=1;i<=n;i++){
        int x=s.a[i];
        assert(!h[x] && lo[x]<=i && i<=hi[x]);
        h[x]=i;
        for(int y:pred[x])assert(h[y]);
    }
#endif
    if(s.cost>budget || s.value()<=bestValue)return;
    stats.hits++;stats.wins++;
    stats.profit+=points(s)-points(best);
    record(s);
    for(int i=l;i<=r;i++)pos[a[i]]=i;
}
void run(double until) {
    for(int i=1;i<=n;i++)pos[best.a[i]]=i;
    while(elapsed()<until) {
        int width=min(n,22+rnd(72)),l=1+rnd(n-width+1),r=l+width-1;
        const auto &a=best.a;
        for(int i=l;i<=r;i++)owner[a[i]]=-1;
        int target=3+rnd(4);
        k=0;
        auto add=[&](int i,int j){
            if(i<l||j>r||i>j||k>=target)return false;
            for(int p=i;p<=j;p++)if(owner[a[p]]!=-1)return false;
            for(int p=i;p<=j;p++)owner[a[p]]=k;
            block[k].first=i;block[k++].last=j;
            return true;
        };
        auto loss=[&](int i){return globalSearch::loss[a[i]][a[i+1]];};
        int size=rnd(3)==0?1:rnd(2)?4:9;
        for(int tries=0;k<target && tries<24;tries++) {
            int i=l+rnd(width),j=min(r,i+rnd(size));
            double top=loss(i-1)+loss(j);
            for(int p=0;p<6;p++) {
                int u=l+rnd(width),v=min(r,u+rnd(size));
                double h=loss(u-1)+loss(v);
                if(owner[a[u]]<0 && h>top)i=u,j=v,top=h;
            }
            if(!add(i,j))continue;
            if(rnd(2)) {
                int t=l+rnd(width);
                double high=-INF;
                for(int p=l;p<=r;p++) {
                    if(owner[a[p]]>=0)continue;
                    double z=-globalSearch::loss[a[j]][a[p]]+.45*loss(p-1)+.12*edgeScale*globalSearch::gumbel[rnd(16384)];
                    if(z>high)high=z,t=p;
                }
                add(t,min(r,t+rnd(size)));
            }
        }
        if(k<2)continue;
        stats.zones++;
        solve(l,r);
    }
}
}
