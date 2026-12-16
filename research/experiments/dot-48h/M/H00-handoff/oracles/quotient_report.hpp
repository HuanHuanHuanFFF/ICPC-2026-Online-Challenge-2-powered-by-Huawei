#ifndef M_QUOTIENT_REPORT_HPP
#define M_QUOTIENT_REPORT_HPP
#include "quotient_radius.hpp"
#include <ctime>
namespace mquot {
inline int report(const Instance& g,int k,U64 cap,bool enhance,bool audit,bool fixed) {
    require(k>=0 && k<g.n && k<=K,"quotient radius outside range");
    auto t=std::clock();
    Solver solver(g,enhance,enhance,enhance,audit);
    std::printf("M1 n=%d k=%d B=%lld U=%d engine=W4 enhance=%d fixed=%d audit=%d cap=%llu prep_ms=%.3f\n",
        g.n,k,(long long)g.B,g.upperH(),int(enhance),int(fixed),int(audit),(unsigned long long)cap,
        1000.*(std::clock()-t)/CLOCKS_PER_SEC);
    Layer best;
    for(int d=0;d<=k;++d) {
        t=std::clock();Layer r=solver.solve(d,cap,fixed);
        if(!r.order.empty() && (best.order.empty() || mscore::compare(r.best,best.best,g.B)>0))best=r;
        std::printf("L d=%d status=%s patterns=%llu nodes=%llu prefixes=%llu empty=%llu structural=%llu legal=%llu "
          "layerH=%d layerC=%lld layerR=%d radiusH=%d radiusC=%lld radiusR=%d wonAt=%d cpu_ms=%.3f depth=",
          d,r.complete?"complete":"unknown",(unsigned long long)r.patterns,(unsigned long long)r.nodes,
          (unsigned long long)r.prefixes,(unsigned long long)r.empty,(unsigned long long)r.structural,
          (unsigned long long)r.legal,r.best.h,(long long)r.best.cost,r.best.risk,best.best.h,(long long)best.best.cost,
          best.best.risk,best.d,1000.*(std::clock()-t)/CLOCKS_PER_SEC);
        if(!d)std::printf("0");
        for(int i=1;i<=d;++i)std::printf("%s%llu",i==1?"":",",(unsigned long long)r.depth[i]);
        if(r.counted){
            static constexpr U64 count[]={1,1,3,11,53};
            U64 total=count[d]*Plan::choose(g.n-1,d);
            require(r.covered<=total && (!r.complete || r.covered==total),"bad coverage");
            std::printf(" universe=%llu covered=%llu pruned=%llu pending=%llu",
              (unsigned long long)total,(unsigned long long)r.covered,
              (unsigned long long)(r.covered-r.structural),(unsigned long long)(total-r.covered));
        }
        std::printf("\nX %d",d);for(int v:best.order)std::printf(" %d",g.id[v]);
        std::puts("");std::fflush(stdout);
        if(!r.complete)return 3;
    }
    return 0;
}
}
#endif
