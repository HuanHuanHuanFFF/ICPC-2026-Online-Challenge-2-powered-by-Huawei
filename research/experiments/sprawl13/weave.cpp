// Implicit directed alternating cycles: visit cuts in increasing order and
// close from the last cut to the first. The resulting route is precisely
// stable binary partition, with both pieces allowed to have many runs.
#define main original
#include "../../solvers/CF2291A-Relay-Search-Astra-V16.cpp"
#undef main
namespace weave {
using Z=__int128_t;
constexpr Z neg=-(Z(1)<<115);
Z g[N][N],f[2][N][N],mul;
ll inv[N][N];
int steps[N],W,last,first;
ll cheap[N][N];
int nextReq[N],prevReq[N],ban[N];
Route initial;
#ifdef SLANTED
constexpr int bins=64;
ll cone[bins+1][N];
int prior[N];
// Decompose a nonnegative sum (l,p) into the two adjacent rays
// (5k,K-k), (5k+5,K-k-1). min(0,c) is superadditive, so the two
// tabulated sums give a lower bound for all optional B choices.
ll coarse(int i,ll l,ll p,int a) {
    ll T=l+5*p;
    if(!T)return 0;
    int k=int(bins*l/T);
    ll d=bins*l-k*T;
    auto line=[&](int j){return cone[j][last-1]-cone[j][min(i+1,last-1)];};
    ll z=(line(k)*(T-d)+line(k+1)*d)/(5*bins);
    int y=initial.a[last];
    z+=p*len[y]-l*price[y];
    if(a&&i+1<last){
        int x=initial.a[i+1];z+=p*len[x]-l*price[x];
    }
    return z;
}
#endif
long long calls=0,trials=0,positive=0,real=0,valid=0,more=0;
int longest=0,widest=0;
bool stop;
void publish(int depth,ll dc,Z score){
    ++positive;
    Route w=initial;
    int t=first;
    for(int b:{2,1})for(int j=b;j<=depth;j+=2)
        for(int i=steps[j-1]+1;i<=steps[j];++i)w.a[++t]=initial.a[i];
    w.measure();
    if(w.cost-initial.cost!=dc)abort();
    if(score!=Z(w.quality-initial.quality)*500000*budget-Z(w.risk-initial.risk)*initial.quality*budget-Z(dc)*mul)abort();
    if(w.cost>budget||!rescue13::valid(w))return;
    ++valid;
    if(w.value()>initial.value()){
        ++real;more+=depth>=4;
        longest=max(longest,depth+1);
        widest=max(widest,last-first);
        record(w);
    }
}
// Lower bound: last must be B. Each undecided interior item x assigned
// to A crosses last, while if assigned to B it crosses all paid A items
// plus (optimistically) every favourable prior undecided item.
ll lower(int i,ll l,ll p,int a) {
    int y=initial.a[last];
    ll z=p*len[y]-l*price[y];
    for(int t=i+1;t<last;++t) {
        int x=initial.a[t];
#ifdef SMART
        ll c=p*len[x]-l*price[x];
        if(t==i+1){if(a)z+=c;}
        else if(before[y][x])z+=c; // a predecessor of last must also be B
        else if(!ban[t])z+=min(0LL,c);
#else
        z+=min(price[x]*len[y]-len[x]*price[y],p*len[x]-l*price[x]+inv[i][t]);
#endif
    }
    return z;
}
void go(int i,int d,ll l,ll p,ll dc,Z score){
    if(stop)return;
    int a=d&1;
    if((++calls&65535)==0 && elapsed()>timeLimit){stop=true;return;}
    if(i==last){if(score>0&&!a)publish(d,dc,score);return;}
#ifdef SLANTED
    if(score+f[a][i][last]<=Z(coarse(i,l,p,a))*mul)return;
#endif
    if(score+f[a][i][last]<=Z(lower(i,l,p,a))*mul)return;
    int taken=i;
    for(int j=i+1;j<=last-!a;++j) {
#ifdef SMART
        if(a){if(ban[j])break;}
        else{
            if(j>=nextReq[i])break;
            for(int x:succ[initial.a[j]])++ban[pos[x]];
            taken=j;
            if(ban[j+1])continue;
        }
#endif
        ++trials;
        ll dl=sumLen[j]-sumLen[i],dp=sumPrice[j]-sumPrice[i];
        ll q=a?(p*dl-l*dp):0;
        Z v=score+g[i][j]-Z(q)*mul;
        steps[d+1]=j;
        go(j,d+1,l+(a?0:dl),p+(a?0:dp),dc+q,v);
    }
#ifdef SMART
    for(int j=i+1;j<=taken;++j)for(int x:succ[initial.a[j]])--ban[pos[x]];
#endif
}
void run(int w) {
    W=w;
    initial=cur=best;
    mul=Z(initial.quality)*500000;
    refresh(1,n);
    auto &a=initial.a;
#ifdef SLANTED
    for(int k=0;k<=bins;++k)for(int i=1;i<=n;++i)
        cone[k][i]=cone[k][i-1]+min(0LL,(bins-k)*len[a[i]]-5*k*price[a[i]]);
#endif
    for(int j=1;j<=n;++j)for(int x:pred[a[j]])prevReq[j]=max(prevReq[j],pos[x]);
    for(int i=0;i<=n;++i){
        auto e=edge[a[i]][a[i+1]];
        for(int j=max(0,i-w);j<=min(n,i+w);++j){
            auto b=edge[a[i]][a[j+1]];
            g[i][j]=Z(b.gain-e.gain)*500000*budget-Z(b.risk-e.risk)*initial.quality*budget;
        }
        for(int j=i-2;j>=max(0,i-w);--j){
            int x=a[j+1],y=a[i];
            inv[j][i]=inv[j+1][i]+min(0LL,price[x]*len[y]-len[x]*price[y]);
        }
    }
    for(last=2;last<=n;++last){
#ifdef SLANTED
        for(int j=1;j<last;++j)
            prior[j]=before[a[last-1]][a[j]]?j:prior[j-1];
#endif
        f[0][last][last]=0;f[1][last][last]=neg;
        nextReq[last]=last;
        for(int i=last-1;i>=max(0,last-w);--i){
            nextReq[i]=before[a[last]][a[i+1]]?i+1:nextReq[i+1];
            Z u=neg,v=neg;
            for(int j=i+1;j<=last;++j){
#ifdef SMART
                // A=(i,j] is followed by B at j+1 and at last. For other
                // future B choices take all beneficial crossings and no bad
                // ones, combined over this entire A block. Prefix table
                // cheap[i][j] advances as last increments.
                ll l=sumLen[j]-sumLen[i],p=sumPrice[j]-sumPrice[i];
                auto cross=[&](int k){return p*len[a[k]]-l*price[a[k]];};
                if(j+2<last
#ifdef SLANTED
                   && prior[j]<=i
#endif
                  )cheap[i][j]+=min(0LL,cross(last-1));
                if(j<nextReq[i]&&prevReq[j+1]<=i) {
                    ll extra=cheap[i][j]+cross(last)+(j+1<last?cross(j+1):0);
#ifdef SLANTED
                    // One distinct mandatory B before the terminal one.
                    int pred=prevReq[last];
                    if(pred>j+1)extra+=max(0LL,cross(pred));
#endif
                    u=max(u,g[i][j]+f[1][j][last]-Z(extra)*mul);
                }
#else
                u=max(u,g[i][j]+f[1][j][last]);
#endif
                v=max(v,g[i][j]+f[0][j][last]);
            }
            f[0][i][last]=u;f[1][i][last]=v;
        }
        for(first=last-2;first>=max(0,last-w);--first){
            steps[0]=first;
            go(first,0,0,0,0,g[last][first]);
            if(stop)return;
        }
    }
}
}
#ifndef TEST_SPRAWL_WEAVE
int main(int argc,char**argv){
    readInput();prepare();
    ifstream in(argv[1]);
    for(int i=1;i<=n;++i)if(!(in>>best.a[i]))return 2;
    best.measure();bestValue=best.value();
    timeLimit=elapsed()+atof(argv[3]);
    weave::run(atoi(argv[2]));
    using namespace weave;
    double gain=100*(exp(best.value())-exp(initial.value()))/(qsum+1e5*(n-1));
    printf("%d\t%d\t%lld\t%lld\t%lld\t%lld\t%lld\t%lld\t%d\t%d\t%.9f\t%.5f\n",!stop,last-1,calls,trials,positive,valid,weave::real,more,longest,widest,gain,elapsed());
}
#endif
