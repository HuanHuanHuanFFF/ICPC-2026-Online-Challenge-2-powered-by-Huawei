// Ready-to-call route selector. Required headers: base, river, portals.
#pragma once
#include "portals.hpp"
#include "river.hpp"

namespace blankf13 {
// Precondition: z is initialized (including the zero dummy arcs); a[1..n]
// is feasible and a[0]=a[n+1]=0. The caller sets an absolute steady deadline.
inline Stats refine(const Problem &z,int *a,Time until,bool trace=false){
    if(z.n<3||Clock::now()>=until) return {};
    int lo[N],hi[N],outdeg[N]{},edges=0;
    bool disjoint=true;
    for(int t=1;t<=z.n;++t){
        int j=a[t];
        lo[t]=z.l[j];hi[t]=z.h[j];
        int indeg=0;
        for(int b=1;b<t;++b) if(z.pre[j][a[b]]){
            ++edges;
            ++indeg;
            ++outdeg[b];
            if(indeg>1||outdeg[b]>1) disjoint=false;
            lo[t]=max(lo[t],b+1);
            hi[b]=min(hi[b],t-1);
        }
    }
    int free=0;
    for(int t=1;t<=z.n;++t) free+=hi[t]-lo[t];
    if(disjoint&&4*edges>=3*z.n){
        if(trace) fprintf(stderr,"selector banded, mean-slack %.1f\n",double(free)/z.n);
        return river(z,a,until,{31,896,260,4.f,12.f,trace});
    }
    // Estimate the spread of credible alternatives in the units used in
    // the tangent loss. This is a diagnostic, not a bound on the optimum.
    double spread=0,den=z.eval(a).d*.001;
    auto quality=[&](int i,int j){return z.s[i][j]*.001-2e-6*den*z.r[i][j];};
    for(int t=1;t<z.n;++t){
        int i=a[t];
        double best=quality(i,a[t+1]);
        for(int j=1;j<=z.n;++j) if(j!=i) best=max(best,quality(i,j));
        spread+=best-quality(i,a[t+1]);
    }
    spread/=z.n-1;
    bool mild=free<5*Portals::H*z.n/2||spread<8.;
    if(trace) fprintf(stderr,"selector sparse, mean-slack %.1f mean-spread %.2f mild %d\n",double(free)/z.n,spread,int(mild));
    return portals(z,a,until,{10,512,1025,mild?5.5f:9.f,mild?14.f:24.f,trace});
}
}
