#pragma once
// CF2291A / A / H21. UNCOMPILED, UNTESTED PAPER DRAFT.
// Optional alternative to detail::add_calendar only. Never included by the
// tested reference or the production source. No main, I/O or run control.
#include "regatta_reference.hpp"

namespace cf_regatta_v0::detail {

// P,Q are zero-based rank maps, not lists. Preserve original list order
// when computing free; never call with a partial matrix. As in add_calendar,
// d, P,Q and the preallocated flow variables are already validated by caller.
inline void add_causeway(Flow& g, const Instance& d, const Order& P,
                         const Order& Q, const std::vector<Pair>& free) {
    const int n=d.n;
    Order boundary(n+1);
    for (int x=0;x<n;++x) {
        if (d.left[x]>0) boundary[d.left[x]]=1;
        if (d.right[x]+1<n) boundary[d.right[x]+1]=1;
    }
    if (std::find(boundary.begin(),boundary.end(),1)==boundary.end()) return;
    Order id(n*n,-1);
    for (const auto& e:free) id[e.a*n+e.b]=id[e.b*n+e.a]=e.id;
    Order p(n),q(n),prev(n+1),hs(n+1),ht(n+1),ns(n),nt(n);
    Order pending; pending.reserve(n);
    // Four views of the one rule: on taking q's orientation (b -> a)
    // across two different exclusive colors, every common prefix task
    // must beat a. Reversing time gives the common-suffix rule.
    for (int view=0;view<4;++view) {
        const bool flip=(view&1)!=0, back=(view&2)!=0;
        auto map_rank=[&](int r){ return back?n-1-r:r; };
        for (int x=0;x<n;++x) {
            p[x]=map_rank(flip?Q[x]:P[x]);
            q[x]=map_rank(flip?P[x]:Q[x]);
        }
        prev[0]=0;
        for (int k=1;k<n;++k)
            prev[k]=boundary[back?n-k:k]?k:prev[k-1];
        auto imply=[&](int i,int j) {
            // The entire view including each fresh connector is negated
            // on swapping axes. Hence all implications are reversed.
            if (flip) g.imply(j,i); else g.imply(i,j);
        };
        for (int a=0;a<n;++a) {
            if (p[a]>=q[a] || prev[q[a]]<=p[a]) continue;
            std::fill(hs.begin(),hs.end(),-1);
            std::fill(ht.begin(),ht.end(),-1);
            for (int x=0;x<n;++x) {
                if (p[x]<=p[a] || q[x]>=q[a]) continue;
                if (id[a*n+x]<0) throw Status::inconsistent;
                int r=prev[std::min(q[a],p[x])];
                if (r>std::max(p[a],q[x])) { ns[x]=hs[r]; hs[r]=x; }
                int t=std::max(p[x],q[x])+1;
                if (t<=q[a]) { nt[x]=ht[t]; ht[t]=x; }
            }
            pending.clear();
            for (int k=1;k<=q[a];++k) {
                for (int x=ht[k];x!=-1;x=nt[x]) pending.push_back(id[a*n+x]);
                int b=hs[k];
                if (b<0 || pending.empty()) continue;
                if (ns[b]==-1) {
                    for (int t:pending) imply(id[a*n+b],t);
                } else if (pending.size()==1) {
                    for (int x=b;x!=-1;x=ns[x]) imply(id[a*n+x],pending[0]);
                } else {
                    int center=g.node();
                    for (int x=b;x!=-1;x=ns[x]) imply(id[a*n+x],center);
                    for (int t:pending) imply(center,t);
                }
                // Each source in this layer is itself a target strictly
                // after k and no later than the next nonempty source layer.
                // Therefore all earlier pending requirements are inherited.
                pending.clear();
            }
        }
    }
}
} // namespace cf_regatta_v0::detail

