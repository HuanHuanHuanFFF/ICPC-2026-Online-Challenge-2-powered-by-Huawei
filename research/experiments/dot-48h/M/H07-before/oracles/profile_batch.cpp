// Deterministic DAG-only stress. No scoring, no measurement of any production solver.
#include "batch_distance.hpp"
#include <cstdio>
#include <cstdlib>
#include <ctime>

static unsigned state=0x78498102u;
static unsigned take() {
    state^=state<<13; state^=state>>17; state^=state<<5; return state;
}
int main(int argc,char**argv) {
    constexpr int n=500;
    if(argc!=2)return 2;
    int kind=std::atoi(argv[1]);
    std::vector<std::pair<int,int>> dag;
    const char* name="";
    if(kind==0) {
        name="spray";
        static bool seen[n][n];
        while(dag.size()<1200) {
            int u=int(take()%n),v=int(take()%n);
            if(u>v)std::swap(u,v);
            if(u!=v && !seen[u][v]) {seen[u][v]=true;dag.emplace_back(u,v);}
        }
    } else if(kind==1) {
        name="zip12";
        for(int i=12;i<n;++i)dag.emplace_back(i-12,i);
    } else if(kind==2)name="wide";
    else return 2;
    int low[n+1]={},high[n+1]={};
    unsigned long long trace=1469598103934665603ULL;
    int ok=0,exact=0,mx=0,far=0;
    std::clock_t t0=std::clock();
    mcut::Batch solver(n,dag);
    std::clock_t t1=std::clock();
    for(int i=0;i<n;++i)for(int j=0;j<n;++j) {
        if(i==j || j==i+1)continue;
        auto b=solver.bounds(i,j);
        if(b.lo>b.hi || b.hi>n || b.lo<1 || (b.lo<=4 && b.lo!=b.hi))return 3;
        ++low[b.lo];++high[b.hi];
        trace=(trace^(b.lo*(n+1)+b.hi))*1099511628211ULL;
        if(b.lo==n)continue;
        ++ok;exact+=b.lo==b.hi;
        mx=std::max(mx,b.lo);far=std::max(far,b.hi-b.lo);
    }
    std::clock_t t2=std::clock();
    std::printf("%s n=%d m=%zu nonoriginal=%d impossible=%d dag_possible=%d exact_among_possible=%d max_lb=%d max_width=%d trace=%016llx\n",
        name,n,dag.size(),(n-1)*(n-1),low[n],ok,exact,mx,far,trace);
    for(int k=1;k<n;++k){low[k]+=low[k-1];high[k]+=high[k-1];}
    for(int k: {1,2,3,4,5,6,8,12,16,24,32,64,128,499}) {
        std::printf("k=%d possible_bounds=[%d,%d] extra_rejected=%d\n",k,high[k],low[k],ok-low[k]);
    }
    std::printf("build_ms=%.3f scan_ms=%.3f cpu_ms=%.3f\n",1000.*(t1-t0)/CLOCKS_PER_SEC,
        1000.*(t2-t1)/CLOCKS_PER_SEC,1000.*(t2-t0)/CLOCKS_PER_SEC);
}
