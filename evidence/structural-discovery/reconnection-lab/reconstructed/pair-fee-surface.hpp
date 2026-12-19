#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

namespace cfrec {
using Money = std::int64_t;
inline constexpr Money NoBid = std::numeric_limits<Money>::max() / 4;
using Costs3 = std::array<Money,3>;

// q>=p. A name's 3-bit mask lists allowed fixed phase buckets.
// Bucket prices may be signed; NoBid denotes no assignment.
inline std::vector<std::vector<Money>>
pair_fee_surface(const std::vector<Costs3>& cost, const std::vector<unsigned>& mask) {
    const int n = static_cast<int>(cost.size());
    std::vector<std::vector<Money>> F(n+1, std::vector<Money>(n+1, NoBid));
    if (mask.size()!=cost.size()) return F;
    std::vector<int> d(n), must, opt;
    for (int x=0;x<n;++x) {
        if (!(mask[x]&7u)) return F;
        d[x] = mask[x]&4u ? 2 : mask[x]&2u ? 1 : 0;
        if (!d[x]) must.push_back(x);
        else if (mask[x]&1u) opt.push_back(x);
    }
    std::sort(opt.begin(), opt.end(), [&](int x, int y) {
        return std::pair{d[x]==2, cost[x][0]-cost[x][d[x]]}
             < std::pair{d[y]==2, cost[y][0]-cost[y][d[y]]};
    });
    using E = std::pair<Money,int>;
    using Heap = std::priority_queue<E,std::vector<E>,std::greater<E>>;
    for (int p=static_cast<int>(must.size());p<=static_cast<int>(must.size()+opt.size());++p) {
        auto at=d;
        for (int i=0;i<p-static_cast<int>(must.size());++i) at[opt[i]]=0;
        std::array<std::array<Heap,3>,3> heap;
        auto add = [&](int x, int i) {
            for (int j=0;j<3;++j) if (j!=i && (mask[x]>>j&1u))
                heap[i][j].emplace(cost[x][j]-cost[x][i],x);
        };
        auto low = [&](int i,int j) -> E {
            auto& h=heap[i][j];
            while (!h.empty() && at[h.top().second]!=i) h.pop();
            return h.empty() ? E{NoBid,-1} : h.top();
        };
        Money cur=0; int q=0;
        for (int x=0;x<n;++x) {cur+=cost[x][at[x]];q+=at[x]<2;add(x,at[x]);}
        for (;q<=n;++q) {
            F[p][q]=cur;
            if (q==n) break;
            auto [de,x]=low(2,1);
            auto [az,u]=low(2,0); auto [bz,v]=low(0,1);
            const Money indirect=(u<0 || v<0) ? NoBid : az+bz;
            if (x<0 && indirect==NoBid) break;
            if (de<=indirect) {cur+=de;at[x]=1;add(x,1);}
            else {cur+=indirect;at[u]=0;at[v]=1;add(u,0);add(v,1);}
        }
    }
    return F;
}
}
