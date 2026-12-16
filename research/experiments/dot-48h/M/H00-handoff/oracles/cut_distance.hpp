// Forced-adjacency breakpoint distance. M, 2026-12-16.
// Index jobs by their zero-based position in a topological anchor P.
// Exact for the DAG only. Under extra constraints a finite answer is a LOWER bound.
#ifndef M_CUT_DISTANCE_HPP
#define M_CUT_DISTANCE_HPP
#include <algorithm>
#include <cassert>
#include <functional>
#include <utility>
#include <vector>

namespace mcut {
class Distance {
    struct Arc { int v, nxt, cap; };
    int n, inf;
    std::vector<std::vector<int>> pred;
    std::vector<int> minpred, maxsucc;
    std::vector<int> head, via, q;
    std::vector<Arc> e;
    void add(int u,int v,int cap,int rev=0) {
        e.push_back({v,head[u],cap}); head[u]=int(e.size())-1;
        e.push_back({u,head[v],rev}); head[v]=int(e.size())-1;
    }
    // Integer residual BFS. On success via[x]!=-1 iff x is on source side.
    // On reaching 'limit' we return immediately, without a cut witness.
    int flow(int s,int t,int limit) {
        int z=0;
        while(z<limit) {
            std::fill(via.begin(),via.end(),-1);
            via[s]=-2; q[0]=s;
            for(int a=0,b=1; a<b && via[t]==-1; ++a) {
                for(int h=head[q[a]];h!=-1;h=e[h].nxt) {
                    const Arc &r=e[h];
                    if(r.cap>0 && via[r.v]==-1) {
                        via[r.v]=h;
                        q[b++]=r.v;
                        if(r.v==t) break;
                    }
                }
            }
            if(via[t]==-1) return z;
            int w=limit-z;
            for(int v=t;v!=s;v=e[via[v]^1].v)
                w=std::min(w,e[via[v]].cap);
            for(int v=t;v!=s;v=e[via[v]^1].v) {
                e[via[v]].cap-=w;
                e[via[v]^1].cap+=w;
            }
            z+=w;
        }
        return z;
    }
public:
    explicit Distance(int n_, const std::vector<std::pair<int,int>>& dag)
        :n(n_),inf(n+2),pred(n),minpred(n,n),maxsucc(n,-1),
         head(n+4),via(n+4),q(n+4) {
        assert(n>0);
        for(auto [u,v]: dag) {
            assert(0<=u && u<v && v<n);
            pred[v].push_back(u);
            minpred[v]=std::min(minpred[v],u);
            maxsucc[u]=std::max(maxsucc[u],v);
        }
        for(auto &a:pred) std::sort(a.begin(),a.end(),std::greater<int>());
        e.reserve(2*(dag.size()+5*n+2));
    }

    // Return min(d*,k+1); use k=n-1 or larger for an exact query (n means impossible).
    // A witness, if requested and d*<=k, is in anchor coordinates and DAG-feasible.
    int solve(int i,int j,int k=1000000,std::vector<int>* witness=nullptr) {
        assert(0<=i && i<n && 0<=j && j<n && k>=0);
        k=std::min(k,n-1);
        if(witness) witness->clear();
        if(i==j) return k+1;
        if(j==i+1) {
            if(witness) for(int v=0;v<n;++v) witness->push_back(v);
            return 0;
        }
        const bool back=j<i;
        const int base=back ? (i+1<n)+(j>0) : 2;
        if(base+int(back)>k) return k+1;
        const int l=back?j:i+1, r=back?i:j-1;
        const int s=back?i:n, t=back?j:n+1, L=n+2, R=n+3;
        std::fill(head.begin(),head.end(),-1);
        e.clear();
        // Source side A is the early group. A backward infinite arc enforces closure.
        for(int v=l;v<=r;++v) {
            if(v>l) add(v-1,v,1,1);
            for(int u: pred[v]) {
                if(u<l) break;
                add(v,u,inf);
            }
        }
        if(!back) {
            add(L,t,1); add(s,R,1);
            for(int v=l;v<=r;++v) {
                if(minpred[v]<i) add(v,L,inf);
                if(maxsucc[v]>j) add(R,v,inf);
                // i->v needs v late; v->j needs v early. These can coexist with
                // a paid outer cut; do not infer either from minpred/maxsucc alone.
                for(int u:pred[v]) if(u==i) {add(v,t,inf); break;}
            }
            for(int u:pred[j]) if(u>=l) add(s,u,inf);
        }
        const int ans=base+flow(s,t,k+1-base);
        if(ans>k || !witness) return ans;
        auto before=[&](int v){return via[v]!=-1;};
        auto range=[&](int a,int b,int color=-1) {
            for(int v=a;v<b;++v) if(color<0 || int(before(v))==color)
                witness->push_back(v);
        };
        if(back) {
            range(0,l); range(l,r+1,1); range(l,r+1,0); range(r+1,n);
        } else {
            const int x=before(L)?i:0;
            const int y=before(R)?n:j+1;
            range(0,x); range(l,r+1,1); range(x,i+1);
            range(j,y); range(l,r+1,0); range(y,n);
        }
        return ans;
    }
};
}
#endif
