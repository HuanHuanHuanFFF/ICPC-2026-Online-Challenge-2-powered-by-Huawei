#pragma once
// Optional V5 adapter. Paste below slot13.hpp; call tail(timeLimit) instead
// of the final relink::search(timeLimit). The gate is a heuristic, never
// used to discard assignments inside a selected subproblem.
namespace slot13 {
struct Space {
    int movable=0, distant=0, span=0;
    bool sparse() const {
        return 3*movable<=2*n && distant>=2;
    }
};
inline Space probe(const Route &r) {
    int where[N], left[N], right[N], count[N]{};
    for(int t=1;t<=n;++t) where[r.a[t]]=t;
    for(int t=1;t<=n;++t) {
        int x=r.a[t]; left[t]=lo[x]; right[t]=hi[x];
        for(int y:pred[x]) left[t]=max(left[t],where[y]+1);
        for(int y:succ[x]) right[t]=min(right[t],where[y]-1);
        count[t]=count[t-1]+(t-left[t]>=2 || right[t]-t>=2);
    }
    Space f;
    int first=0, radius=max(2,int(sqrt(n)*2));
    for(int t=1;t<=n;++t) if(count[t]!=count[t-1]) {
        int l=left[t],h=right[t];
        if(count[h]-count[l-1]<=1) continue;
        ++f.movable;
        if(!first) first=t;
        f.span=t-first;
        if((t-l>=radius && count[t-radius]!=count[l-1]) ||
           (h-t>=radius && count[h]!=count[t+radius-1])) ++f.distant;
    }
    return f;
}
inline void tail(double until) {
    relink::search(until-.045);
    if(elapsed()<until && best.cost<=budget && probe(best).sparse())
        run(until);
    else relink::search(until);
}
} // namespace slot13
