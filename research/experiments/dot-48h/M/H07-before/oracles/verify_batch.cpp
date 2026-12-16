// T2 vs T1. Mode tiny uses all forward DAGs through n=6 and all ordered pairs.
// Larger deterministic samples include bit-word boundaries and a forced alternator.
#include "batch_distance.hpp"
#include "cut_distance.hpp"
#include <cstdio>
#include <cstdlib>
#include <string_view>
using namespace mcut;
using Edge=std::pair<int,int>;
using Graph=std::vector<Edge>;
using Count=unsigned long long;
struct Stats {
    Count graphs=0, pairs=0, finite=0, hits=0, exact=0, lo=0, hi=0, refined=0;
    Count trace=1469598103934665603ULL;
    void print(const char* key) const {
        std::printf("%s graphs=%llu pairs=%llu finite=%llu within4=%llu equal_bounds=%llu lower_exact=%llu upper_exact=%llu tight_if_refine=%llu trace=%016llx\n",
            key,graphs,pairs,finite,hits,exact,lo,hi,refined,trace);
    }
};
static unsigned rng=0x670925ADu;
static unsigned next_u() {
    rng^=rng<<13; rng^=rng>>17; rng^=rng<<5; return rng;
}
static void check(int n,const Graph& dag,Stats& z,int sample) {
    ++z.graphs;
    Distance t(n,dag); Batch b(n,dag);
    auto one=[&](int i,int j) {
        int d=t.solve(i,j);
        auto u=b.bounds(i,j),v=b.bounds(i,j,true);
        auto cap=[=](int a){return a==n?5:std::min(a,5);};
        auto good=[&](auto p){
            return p.lo<=d && d<=p.hi && p.hi<=n && (p.lo==n)==(d==n)
                && (p.hi==n)==(d==n) && cap(p.lo)==cap(d) && cap(p.hi)==cap(d);
        };
        if(!good(u)||!good(v)||v.lo<u.lo||v.hi>u.hi) {
            std::printf("FAIL n=%d i=%d j=%d d=%d bracket=[%d,%d] refined=[%d,%d]\n",n,i,j,d,u.lo,u.hi,v.lo,v.hi);
            for(auto [x,y]:dag)std::printf(" %d:%d",x,y);
            std::puts(""); std::exit(1);
        }
        if(i==j)return;
        ++z.pairs; z.finite+=d<n; z.hits+=(d<n && d<=4);
        z.exact+=u.lo==u.hi; z.lo+=u.lo==d; z.hi+=u.hi==d;
        z.refined+=v.lo==v.hi;
        z.trace=(z.trace^Count((d*501+u.lo)*501+u.hi))*1099511628211ULL;
    };
    if(sample==0) {
        for(int i=0;i<n;++i) for(int j=0;j<n;++j) one(i,j);
    } else {
        one(0,n-1); one(n-1,0); one(n-2,1);
        for(int a=0;a<sample;++a) {
            int i=int(next_u()%n), j=int(next_u()%n);
            if(a%8==0)i=n-1;
            if(a%8==1)j=0;
            one(i,j);
        }
    }
}
int main(int argc,char**argv){
    if(argc!=2)return 2;
    std::string_view mode=argv[1];Stats z;
    if(mode=="tiny") {
        for(int n=1;n<=6;++n) {
            int m=n*(n-1)/2;
            for(int g=0;g<(1<<m);++g) {
                Graph dag; int h=0;
                for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)
                    if(g&(1<<h++))dag.emplace_back(i,j);
                check(n,dag,z,0);
            }
        }
    } else if(mode=="medium") {
        for(int a=0;a<200;++a) {
            int n=7+a%22;
            Graph dag;
            int rate=15+int(next_u()%550);
            for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)
                if(int(next_u()%1000)<rate)dag.emplace_back(i,j);
            check(n,dag,z,0);
        }
    } else if(mode=="words") {
        for(int n: {61,63,64,65,127,128,129,191,192,193,255,256,257,319,320,321,383,384,385,447,448,449,499,500}) {
            Graph dag;
            for(int i=1;i<n-1;++i) {
                if(i%2)dag.emplace_back(i,n-1);else dag.emplace_back(0,i);
            }
            check(n,dag,z,4);
            dag.clear();
            for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)
                if(next_u()%unsigned(n)<7u)dag.emplace_back(i,j);
            check(n,dag,z,48);
            dag.clear();
            for(int i=12;i<n;++i)dag.emplace_back(i-12,i);
            check(n,dag,z,48);
        }
    } else return 2;
    z.print(argv[1]); std::puts("PASS");
}
