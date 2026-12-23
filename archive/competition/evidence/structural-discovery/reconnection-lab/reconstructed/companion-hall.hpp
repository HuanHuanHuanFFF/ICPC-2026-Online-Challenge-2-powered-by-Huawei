#pragma once
#include <algorithm>
#include <array>
#include <span>
#include <utility>
#include <vector>

namespace cfrec {
struct HallClock {
    using Interval = std::pair<int,int>;
    int n=0;
    bool ok=false;
    std::vector<int> lo,hi;
    std::vector<std::vector<int>> slack;
    std::vector<Interval> tight;
    std::vector<std::array<Interval,2>> companion;
    std::vector<int> ncomp;

    // This is an already fixed clock. Free real slots are compressed in order.
    // l/r are each outside name's interval in the compressed free-slot ranks.
    explicit HallClock(std::span<const int> l,std::span<const int> r)
            : n(static_cast<int>(l.size())),lo(l.begin(),l.end()),hi(r.begin(),r.end()),
              slack(n,std::vector<int>(n)),tight(n),companion(n),ncomp(n) {
        if (l.size()!=r.size()) return;
        std::vector H(n+1,std::vector<int>(n+1));
        for (int x=0;x<n;++x) {
            if (l[x]<0 || l[x]>r[x] || r[x]>=n) return;
            ++H[l[x]][r[x]+1];
        }
        for (int u=n-1;u>=0;--u) for (int v=1;v<=n;++v)
            H[u][v]+=H[u+1][v]+H[u][v-1]-H[u+1][v-1];
        std::vector nex0(n,std::vector<int>(n+1,n)),nex1=nex0;
        for (int u=0;u<n;++u) for (int v=n-1;v>=u;--v) {
            const int w=v-u+1-H[u][v+1];
            if (w<0) return;
            slack[u][v]=w;
            nex0[u][v]=w==0 ? v : nex0[u][v+1];
            nex1[u][v]=w<=1 ? v : nex1[u][v+1];
        }
        for (int p=0;p<n;++p) {
            int a=-1,b=n,best=n;
            for (int u=p;u>=0;--u) {
                int v=nex0[u][p];
                if (v<n) {a=std::max(a,u);b=std::min(b,v);}
                v=nex1[u][p+1];
                if (p+1<n && v<best) {
                    best=v;
                    if (slack[u][v]==1) {
                        if (ncomp[p]>=2) return; // impossible on a Hall-feasible board
                        companion[p][ncomp[p]++]={u,v};
                    }
                }
            }
            tight[p]={a,b};
        }
        ok=true;
    }

    bool inside(int x, Interval I) const {return I.first<=lo[x] && hi[x]<=I.second;}

    bool single(int p,int x) const {
        return ok && 0<=p && p<n && 0<=x && x<n
             && lo[x]<=p && p<=hi[x] && inside(x,tight[p]);
    }

    // Caller must check that the two ranks are physically consecutive if
    // requesting an actual seam, and that any anchored DAG changes are quiet.
    bool adjacent(int p,int x,int y) const {
        if (x==y || !single(p,x) || !single(p+1,y)) return false;
        for (int j=0;j<ncomp[p];++j)
            if (!inside(x,companion[p][j]) && !inside(y,companion[p][j])) return false;
        return true;
    }
};
}
