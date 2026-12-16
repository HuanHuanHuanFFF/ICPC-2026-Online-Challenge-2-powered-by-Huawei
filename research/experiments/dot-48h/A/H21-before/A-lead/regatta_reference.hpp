#pragma once
// CF2291A / private A research / REGATTA reference draft, 16 Dec 2026.
// UNCOMPILED & UNTESTED.  No main, I/O, external calls, or timed controller.
// Not a submission.  See REGATTA.md and REGATTA-REF.md for limitations.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <deque>
#include <limits>
#include <new>
#include <utility>
#include <vector>

namespace cf_regatta_v0 {
using I = std::int64_t;
using Real = long double;
using Order = std::vector<int>;

struct Instance {
    int n = 0;
    I initial = 0, budget = 0, quality_milli = 0; // sum of all base Q_i, scaled by 1000
    Order O, p, q, left, right;                   // tasks and inclusive slots zero-based
    std::vector<Order> S, R;                     // each entry scaled by 1000
    std::vector<std::pair<int,int>> dag;
};
struct Options {
    bool all_common_rows = false; // false: enforce row dominance only on real DAG arcs (R400)
    int max_forward_edges = 1800000;
    int max_donors = 4;
    I max_flow_scans = 80000000;  // residual edge inspections only; NOT a time guarantee
};
enum class Status {
    bad_input, bad_parent, identical, limited, inconsistent, proposal
};
struct Measurement {
    bool valid = false;
    I cost = 0, quality_milli = 0, risk_milli = 0;
    Real objective = -std::numeric_limits<Real>::infinity(); // log(quality_milli)-...
};
struct Result {
    Status status = Status::bad_input;
    Order best, proposal;
    Measurement best_value, proposal_value;
    int free_pairs = 0, nodes = 0, forward_edges = 0;
    int donor_signatures = 0, donors_used = 0, ignored_donors = 0;
    int p_paid = 0, q_paid = 0, donor_paid = 0, donor_fines = 0;
    I table_cost = 0, flow_scans = 0;
    bool cyclic = false;
    Real unrounded_lower = -std::numeric_limits<Real>::infinity();
};

namespace detail {
inline bool data_ok(const Instance& d) {
    int n = d.n;
    if (n < 1 || n > 500 || d.initial < 1 || d.initial > 200000 ||
        d.budget < 1 || d.budget > 1000000000000000LL ||
        d.quality_milli < 0 || d.quality_milli > 100000LL*n ||
        d.dag.size() > 5000) return false;
    auto good = [n](const auto& a) {return a.size()==std::size_t(n);};
    if (!good(d.O)||!good(d.p)||!good(d.q)||!good(d.left)||!good(d.right)||
        !good(d.S)||!good(d.R)) return false;
    for (int i=0;i<n;++i) {
        if (d.O[i]<0 || d.O[i]>50000 || d.p[i]<1 || d.p[i]>10000 ||
            d.q[i]<1 || d.q[i]>10000 || d.left[i]<0 || d.right[i]>=n ||
            d.right[i]<d.left[i] || !good(d.S[i]) || !good(d.R[i])) return false;
        for (int j=0;j<n;++j)
            if (d.S[i][j]<0 || d.S[i][j]>100000 || d.R[i][j]<0 ||
                d.R[i][j]>1000) return false;
    }
    for (auto [a,b]:d.dag)
        if (a<0 || b<0 || a>=n || b>=n || a==b) return false;
    return true;
}
inline Order ranks(int n, const Order& o) {
    if (o.size()!=std::size_t(n)) return {};
    Order r(n,-1);
    for (int i=0;i<n;++i) {
        int x=o[i];
        if (x<0 || x>=n || r[x]!=-1) return {};
        r[x]=i;
    }
    return r;
}
inline Measurement measure(const Instance& d,const Order& o) {
    Measurement s;
    auto r=ranks(d.n,o);
    if (r.empty()) return s;
    for (auto [a,b]:d.dag) if (r[a]>=r[b]) return s;
    I len=d.initial;
    s.quality_milli=d.quality_milli;
    for (int t=0;t<d.n;++t) {
        int x=o[t];
        if (t<d.left[x] || t>d.right[x]) return s;
        s.cost+=len*d.p[x]+I(d.O[x])*d.q[x];
        len+=d.O[x];
        if (t+1<d.n) {
            s.quality_milli+=d.S[x][o[t+1]];
            s.risk_milli+=d.R[x][o[t+1]];
        }
    }
    if (s.cost>d.budget || !s.quality_milli) return s;
    s.valid=true;
    s.objective=std::log(Real(s.quality_milli))-
        Real(s.cost)/d.budget-0.000002L*s.risk_milli;
    return s;
}
inline Real ell(I milli, int n) {
    // Positive inputs are integer milli-units; only zero needs extension.
    if (milli<0) throw Status::inconsistent;
    return milli?std::log(Real(milli)):-(3.L+0.002L*(n-1));
}

// Source side = Boolean 1. All arcs leaving source or entering sink are finite.
struct Flow {
    struct Edge { int v, next; I cap; };
    static constexpr I hard_cap=I(1)<<60, scale=I(1)<<40;
    static constexpr int source=0, sink=1;
    std::deque<Edge> es;
    Order head, level, ptr;
    Result& stats;
    int limit;
    I finite=0, work;
    Flow(const Options& opt, Result& r):head(2,-1),stats(r),
        limit(std::min(2500000,opt.max_forward_edges)),work(opt.max_flow_scans) {
        if (limit<1 || work<1) throw Status::limited;
    }
    int node() {
        if (head.size()>=300000) throw Status::limited;
        head.push_back(-1);
        return int(head.size())-1;
    }
    void link(int a,int b,I c) {
        if (a==b || c==0) return;
        if (a<0 || b<0 || a>=int(head.size()) || b>=int(head.size()) || c<0)
            throw Status::inconsistent;
        if (es.size()/2>=std::size_t(limit)) throw Status::limited;
        int e=int(es.size());
        es.push_back({b,head[a],c}); head[a]=e;
        es.push_back({a,head[b],0}); head[b]=e+1;
        stats.forward_edges=e/2+1;
    }
    void imply(int a,int b) { link(a,b,hard_cap); }
    void edge(int a,int b,Real c) {
        Real v=c*scale;
        if (!std::isfinite(v) || v<0 || v>=Real(hard_cap/2)) throw Status::limited;
        I w=std::llround(v);
        if (w>=hard_cap/2-finite) throw Status::limited;
        finite+=w;
        link(a,b,w);
    }
    void reward(int node, Real v) {
        if (v>=0) edge(source,node,v); else edge(node,sink,-v);
    }
    void scan() {
        if (work<=0) throw Status::limited;
        --work; ++stats.flow_scans;
    }
    bool bfs() {
        level.assign(head.size(),-1);
        Order queue(1,source); level[source]=0;
        for (std::size_t p=0;p<queue.size();++p) {
            int x=queue[p];
            for (int e=head[x];e!=-1;e=es[e].next) {
                scan();
                int y=es[e].v;
                if (es[e].cap>0 && level[y]<0) {
                    level[y]=level[x]+1;
                    queue.push_back(y);
                }
            }
        }
        return level[sink]>=0;
    }
    // Iterative blocking paths; no graph-depth recursion.
    Order cut() {
        stats.nodes=int(head.size());
        Order path;
        while (bfs()) {
            ptr=head; path.clear();
            int x=source;
            for (;;) {
                if (x==sink) {
                    I f=hard_cap;
                    for (int e:path) {scan(); f=std::min(f,es[e].cap);}
                    if (f<=0 || f>=hard_cap) throw Status::inconsistent;
                    for (int e:path) {es[e].cap-=f; es[e^1].cap+=f;}
                    path.clear(); x=source; continue;
                }
                int& e=ptr[x];
                while (e!=-1) {
                    scan();
                    if (es[e].cap && level[es[e].v]==level[x]+1) break;
                    e=es[e].next;
                }
                if (e!=-1) {path.push_back(e); x=es[e].v; continue;}
                level[x]=-1;
                if (x==source) break;
                x=es[path.back()^1].v; path.pop_back();
            }
        }
        for (auto& x:level) x=(x>=0);
        return level;
    }
};

struct Pair { int a,b,id; I delta; }; // a before b in P
struct Row { int u=-1,v=-1,ap=0,bq=0,cp=0,cq=0,rmax=0; };
struct Bonus { int b,d; Real w; };
struct Joint { int v,u; Real w; };

inline void add_calendar(Flow& g,const Instance& d,
        const Order& P,const Order& Q,const std::vector<Pair>& free) {
    // A required boundary k is the first k tasks, 1<=k<n.
    Order cuts;
    for (int x=0;x<d.n;++x) {
        if (d.left[x]>0) cuts.push_back(d.left[x]);
        if (d.right[x]+1<d.n) cuts.push_back(d.right[x]+1);
    }
    if (cuts.empty()) return;
    std::sort(cuts.begin(),cuts.end());
    cuts.erase(std::unique(cuts.begin(),cuts.end()),cuts.end());
    int w=1; while (w<int(cuts.size())) w*=2;
    Order down(2*w,-1),up(2*w,-1);
    for (int i=0;i<int(cuts.size());++i) down[w+i]=up[w+i]=g.node();
    for (int i=w-1;i;--i) {
        int l=2*i,r=l+1;
        if (down[r]<0) {down[i]=down[l];up[i]=up[l];continue;}
        down[i]=g.node(); up[i]=g.node();
        g.imply(down[i],down[l]); g.imply(down[i],down[r]);
        g.imply(up[l],up[i]); g.imply(up[r],up[i]);
    }
    auto add=[&](int id,int a,int b,bool is_p) {
        int i=w+int(std::upper_bound(cuts.begin(),cuts.end(),a)-cuts.begin());
        int j=w+int(std::upper_bound(cuts.begin(),cuts.end(),b)-cuts.begin());
        auto cover=[&](int k) {
            if (is_p) g.imply(id,down[k]); else g.imply(up[k],id);
        };
        for (;i<j;i/=2,j/=2) {
            if (i&1) cover(i++);
            if (j&1) cover(--j);
        }
    };
    for (const auto& e:free) {
        add(e.id,P[e.a],P[e.b],true);
        add(e.id,Q[e.b],Q[e.a],false);
    }
}

inline void add_budget(Flow& g,const std::vector<Pair>& free,I slack) {
    // Match just the mandatory part. This reference omits the optional preliminary flows.
    std::vector<std::pair<int,I>> supply;
    I need=-slack;
    for (const auto& e:free) {
        if (e.delta>0) need+=e.delta;
        else if (e.delta<0) supply.emplace_back(e.id,-e.delta);
    }
    if (need<=0) return;
    std::size_t j=0;
    for (const auto& e:free) if (e.delta>0) {
        I left=std::min(need,e.delta);
        while (left>0) {
            if (j>=supply.size()) throw Status::inconsistent;
            auto& [id,c]=supply[j];
            I t=std::min(c,left);
            g.imply(e.id,id);
            left-=t; need-=t; c-=t;
            if (!c) ++j;
        }
        if (!need) return;
    }
    throw Status::inconsistent;
}

struct Pivot {
    const Instance& d;
    std::vector<unsigned char> orient;
    std::vector<I> delta;
    explicit Pivot(const Instance& data):d(data),
        orient(d.n*d.n,0),delta(d.n,0) {}
    bool before(int x,int y) const {return orient[x*d.n+y]!=0;}
    void put(int x,int y) {orient[x*d.n+y]=1;}
    I flip(int i,int j) const {
        return I(d.O[j])*d.p[i]-I(d.O[i])*d.p[j];
    }
    void triangle(int a,int b,int c,int mult) {
        bool ab=before(a,b);
        if (before(b,c)!=ab || before(c,a)!=ab) return;
        if (!ab) std::swap(b,c);
        delta[a]+=mult*flip(b,c);
        delta[b]+=mult*flip(c,a);
        delta[c]+=mult*flip(a,b);
    }
    void discard_cross(const Order& singles,const Order& pairs) {
        for (int x:singles) for (int j=1;j<int(pairs.size());++j)
            for (int i=0;i<j;++i) triangle(x,pairs[i],pairs[j],-1);
    }
    void emit(const Order& group,Order& out) {
        if (group.empty()) return;
        int k=group.front();
        for (int v:group) if (delta[v]<delta[k]) k=v;
        if (delta[k]>0) throw Status::inconsistent;
        Order l,r;
        for (int x:group) if (x!=k)
            (before(x,k)?l:r).push_back(x);
        for (int j=1;j<int(group.size());++j) if (group[j]!=k)
            for (int i=0;i<j;++i) if (group[i]!=k)
                triangle(k,group[i],group[j],-1);
        discard_cross(l,r); discard_cross(r,l);
        emit(l,out); out.push_back(k); emit(r,out);
    }
    Order solve(bool& cyclic) {
        Order pos(d.n,-1);
        cyclic=false;
        for (int x=0;x<d.n;++x) {
            int r=0;
            for (int y=0;y<d.n;++y) r+=before(y,x);
            if (pos[r]!=-1) {cyclic=true;break;}
            pos[r]=x;
        }
        if (!cyclic) return pos;
        Order all;
        for (int k=0;k<d.n;++k) {
            all.push_back(k);
            for (int j=1;j<k;++j) for (int i=0;i<j;++i) triangle(i,j,k,1);
        }
        Order ans; ans.reserve(d.n); emit(all,ans); return ans;
    }
};

inline void run(Result& out,const Instance& d,const Order& first,const Order& second,
                const std::vector<Order>& donors,const Options& opt) {
    if (!data_ok(d)) return;
    Measurement fr=measure(d,first),sr=measure(d,second);
    if (!fr.valid || !sr.valid) {out.status=Status::bad_parent; return;}
    bool pick_first=fr.objective>=sr.objective;
    out.best=pick_first?first:second;
    out.best_value=pick_first?fr:sr;
    if (first==second) {out.status=Status::identical; return;}
    int n=d.n;
    const Order P=ranks(n,first),Q=ranks(n,second);
    Flow g(opt,out);
    Order matrix(n*n,-1);
    std::vector<Order> incident(n);
    std::vector<Pair> free;
    for (int i=0;i<n;++i) for (int j=i+1;j<n;++j) {
        int a=first[i],b=first[j];
        if (Q[a]<Q[b]) continue;
        int id=g.node();
        matrix[a*n+b]=matrix[b*n+a]=id;
        incident[a].push_back(id); incident[b].push_back(id);
        I delta=I(d.O[b])*d.p[a]-I(d.O[a])*d.p[b];
        free.push_back({a,b,id,delta});
        g.reward(id,-Real(delta)/d.budget);
    }
    out.free_pairs=int(free.size());
    auto dominance=[&](int a,int b) {
        for (int k=0;k<n;++k) {
            int i=matrix[a*n+k],j=matrix[b*n+k];
            if (i<0 || j<0) continue;
            if (P[k]<P[a]) g.imply(j,i);
            else if (P[k]>P[b]) g.imply(i,j);
            else throw Status::inconsistent;
        }
    };
    if (opt.all_common_rows) {
        for (int i=0;i<n;++i) for (int j=i+1;j<n;++j)
            if (Q[first[i]]<Q[first[j]]) dominance(first[i],first[j]);
    } else {
        for (auto [a,b]:d.dag) dominance(a,b);
    }
    add_calendar(g,d,P,Q,free);
    add_budget(g,free,d.budget-fr.cost);

    std::vector<Row> rows(n);
    I base=d.quality_milli, worst=0, A=0, B=0;
    auto next=[&](int x,const Order& o,const Order& r) {
        int k=r[x]+1;
        return k==n?-1:o[k];
    };
    auto val=[](const std::vector<Order>& w,int x,int y) {
        return y<0?0:w[x][y];
    };
    auto frozen=[&](int x,int y) {
        return incident[x].empty() && (y<0 || incident[y].empty());
    };
    for (int x=0;x<n;++x) {
        int p=next(x,first,P),q=next(x,second,Q);
        if (frozen(x,p) || frozen(x,q)) {
            if (p!=q) throw Status::inconsistent;
            base+=val(d.S,x,p); worst+=val(d.R,x,p); continue;
        }
        Row& r=rows[x];
        r.u=g.node(); r.v=g.node();
        for (int e:incident[x]) {g.imply(e,r.u);g.imply(r.v,e);}
        if (p>=0) for (int e:incident[p]) if (e!=matrix[x*n+p]) g.imply(e,r.u);
        if (q>=0) for (int e:incident[q]) if (e!=matrix[x*n+q]) g.imply(r.v,e);
        r.ap=val(d.S,x,p); r.bq=val(d.S,x,q);
        A+=r.ap; B+=r.bq;
        for (int k=0;k<n;++k) if (k!=x) r.rmax=std::max(r.rmax,d.R[x][k]);
        worst+=r.rmax;
        r.cp=r.rmax-val(d.R,x,p); r.cq=r.rmax-val(d.R,x,q);
    }
    if (base+A!=fr.quality_milli || base+B!=sr.quality_milli)
        throw Status::inconsistent;
    const Real f0=ell(base,n),
        fp=ell(base+A,n)-f0, fq=ell(base+B,n)-f0;
    const Real gamma=std::max(0.L,fp+fq+f0-ell(base+A+B,n));
    std::vector<I> massp(n),massq(n);
    constexpr Real risk_price=0.000002L;
    for (int x=0;x<n;++x) {
        const auto& r=rows[x];
        if (r.u<0) continue;
        g.reward(r.u,-((A?fp*r.ap/A:0)+risk_price*r.cp));
        g.reward(r.v,  (B?fq*r.bq/B:0)+risk_price*r.cq);
        massp[x]=I(r.ap)*B; massq[x]=I(r.bq)*A;
        I diag=std::min(massp[x],massq[x]); // cannot receive both tickets on one row
        massp[x]-=diag; massq[x]-=diag;
    }
    std::vector<Joint> joint;
    int i=0,j=0;
    while (i<n && j<n) {
        if (!massp[i]) {++i;continue;}
        if (!massq[j]) {++j;continue;}
        I t=std::min(massp[i],massq[j]);
        Real w=gamma*Real(t)/(A*B);
        joint.push_back({rows[j].v,rows[i].u,w});
        g.edge(rows[j].v,rows[i].u,w);
        massp[i]-=t; massq[j]-=t;
    }

    // Extra signed row certificates. A donor need not meet the budget: it is never returned
    // as-is. For this version it must be a permutation respecting all common directions.
    const I upper=d.quality_milli+I(100000)*(n-1);
    std::vector<Bonus> bonuses;
    std::vector<std::vector<Order>> seen(n);
    int nd=std::clamp(opt.max_donors,0,8);
    for (const auto& donor:donors) {
        if (out.donors_used>=nd) {++out.ignored_donors; continue;}
        auto pos=ranks(n,donor);
        bool ok=!pos.empty();
        for (int h=0;ok && h<n;++h) for (int k=h+1;k<n;++k)
            if (Q[first[h]]<Q[first[k]] && pos[first[h]]>pos[first[k]]) {
                ok=false; break;
            }
        if (!ok) {++out.ignored_donors;continue;}
        ++out.donors_used;
        for (int x=0;x<n;++x) {
            if (rows[x].u<0) continue;
            int y=next(x,donor,pos);
            I s=val(d.S,x,y);
            int saving=rows[x].rmax-val(d.R,x,y);
            if (!s && !saving) continue;
            Order sig;
            auto take_row=[&](int z,int omit) {
                for (int k=0;k<n;++k) {
                    if (k==omit) continue;
                    int e=matrix[z*n+k];
                    if (e<0) continue;
                    bool reversed=(P[z]<P[k])!=(pos[z]<pos[k]);
                    sig.push_back(reversed?e:-e);
                }
            };
            take_row(x,-1);
            if (y>=0) take_row(y,x); // shared xy has already been included
            std::sort(sig.begin(),sig.end());
            if (sig.empty() || sig.front()>=0 || sig.back()<=0) continue;
            auto& old=seen[x];
            if (std::find(old.begin(),old.end(),sig)!=old.end()) continue;
            old.push_back(sig);
            int b=g.node(),v=g.node();
            for (int sgn:sig)
                if (sgn>0) g.imply(b,sgn); else g.imply(-sgn,v);
            Real w=ell(upper,n)-ell(upper-s,n)+risk_price*saving;
            g.reward(b,w);g.reward(v,-w);
            bonuses.push_back({b,v,w});
            ++out.donor_signatures;
        }
    }
    Order z=g.cut();
    I table=fr.cost;
    Pivot pivot(d);
    for (int p=0;p<n;++p) for (int q=p+1;q<n;++q) {
        int a=first[p],b=first[q],id=matrix[a*n+b];
        if (id>=0 && z[id]) pivot.put(b,a); else pivot.put(a,b);
    }
    for (const auto& e:free) if (z[e.id]) table+=e.delta;
    out.table_cost=table;
    if (table>d.budget || table<=0) throw Status::inconsistent;

    Real lower=f0-risk_price*worst-Real(table)/d.budget;
    for (const auto& r:rows) if (r.u>=0) {
        if (!z[r.u]) {
            lower+=(A?fp*r.ap/A:0)+risk_price*r.cp;
            ++out.p_paid;
        }
        if (z[r.v]) {
            lower+=(B?fq*r.bq/B:0)+risk_price*r.cq;
            ++out.q_paid;
        }
        if (!z[r.u] && z[r.v]) throw Status::inconsistent;
    }
    for (const auto& m:joint) if (z[m.v] && !z[m.u]) lower-=m.w;
    for (const auto& h:bonuses) {
        int b=z[h.b]-z[h.d]; lower+=b*h.w;
        out.donor_paid+=(b>0);out.donor_fines+=(b<0);
    }
    out.unrounded_lower=lower;
    Order proposal=pivot.solve(out.cyclic);
    Measurement value=measure(d,proposal);
    if (!value.valid || value.cost>table || value.objective+1e-9L<lower)
        throw Status::inconsistent;
    out.proposal=std::move(proposal); out.proposal_value=value;
    if (value.objective>out.best_value.objective) {
        out.best=out.proposal; out.best_value=value;
    }
    out.status=Status::proposal;
}
} // namespace detail

// Preconditions: both parents are already feasible with positive quality.
// Caller should keep their own incumbent. No time or production resource guarantee.
inline Result blend(const Instance& in,const Order& P,const Order& Q,
                    const std::vector<Order>& donors={},const Options& opts={}) {
    Result r;
    try {
        detail::run(r,in,P,Q,donors,opts);
    } catch (Status e) {
        r.status=e;
    } catch (const std::bad_alloc&) {
        r.status=Status::limited;
    }
    return r;
}
} // namespace cf_regatta_v0

