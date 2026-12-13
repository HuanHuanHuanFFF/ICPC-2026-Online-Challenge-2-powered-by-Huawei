// Two independent diagnostics. They receive only A, the locked successor map,
// and instance data; they are NOT Q8 candidate transitions.
#pragma once

struct SpliceResult {
    Route best;
    long long tested=0, legal=0, better=0, hit=0;
    double points=0;
};

// Exhaust all routes that preserve the order of every non-hint endpoint in A.
// Each locked connected component is a consecutive chain. Insert the one or
// two chains at every pair of gaps of the residual route, in either order.
static SpliceResult stableSplice(const Instance& x, const int* lock, double tau, bool audit) {
    using Piece = Instance::Real;
    struct Segment {
        int head=0, tail=0, g=0, r=0;
        ll o=0, p=0, c=0;
    };
    auto node=[&](int i) { return Segment{i,i,0,0,x.o[i],x.p[i],0}; };
    auto join=[&](const Segment& a,const Segment& b) {
        if (!a.head) return b;
        if (!b.head) return a;
        return Segment{a.head,b.tail,a.g+b.g+x.gain[a.tail][b.head],
            a.r+b.r+x.risk[a.tail][b.head],a.o+b.o,a.p+b.p,a.c+b.c+a.o*b.p};
    };
    bool lockedHead[N]{};
    for (int i : x.a) if (lock[i]) lockedHead[lock[i]]=true;
    Route rest{0};
    vector<Route> chains;
    int rank[N]{};
    for (int i : x.a) {
        if (lock[i] && !lockedHead[i]) {
            Route block;
            for (int j=i; j; j=lock[j]) block.push_back(j);
            chains.push_back(block);
        } else if (!lock[i] && !lockedHead[i]) {
            rank[i]=int(rest.size()); rest.push_back(i);
        }
    }
    int m=int(rest.size())-1;
    assert(1<=chains.size() && chains.size()<=2 && x.n-m<=4);
    Segment prefix[N];
    int miss[5][N]{};
    for (int k=1; k<=m; ++k) {
        int i=rest[k];
        prefix[k]=join(prefix[k-1],node(i));
        for (int shift=0; shift<=x.n-m; ++shift)
            miss[shift][k]=miss[shift][k-1]+(k+shift<x.l[i] || k+shift>x.h[i]);
    }
    auto slice=[&](int i,int j) { // rest[i+1..j]
        if (i==j) return Segment{};
        return Segment{rest[i+1],rest[j],
            prefix[j].g-prefix[i].g-x.gain[rest[i]][rest[i+1]],
            prefix[j].r-prefix[i].r-x.risk[rest[i]][rest[i+1]],
            prefix[j].o-prefix[i].o,prefix[j].p-prefix[i].p,
            prefix[j].c-prefix[i].c-prefix[i].o*(prefix[j].p-prefix[i].p)};
    };
    const double initial=x.evaluate(x.a).points;
    SpliceResult result;
    int orientations=int(chains.size());
    if (orientations==1) chains.emplace_back();
    for (int side=0; side<orientations; ++side) {
        auto& a=chains[side]; auto& b=chains[1-side];
        int za=int(a.size()), zb=int(b.size());
        int lo[2]={0,0}, hi[2]={m,m}, offset[N]{};
        Segment blocks[2];
        for (int r=0; r<2; ++r) {
            int k=(r?za:0);
            for (int i : (r?b:a)) {
                blocks[r]=join(blocks[r],node(i));
                offset[i]=++k;
                lo[r]=max(lo[r],x.l[i]-k); hi[r]=min(hi[r],x.h[i]-k);
                for (int e : x.in[i]) if (int t=rank[x.dag[e].first]) lo[r]=max(lo[r],t);
                for (int e : x.out[i]) if (int t=rank[x.dag[e].second]) hi[r]=min(hi[r],t-1);
            }
        }
        if (!zb) lo[1]=hi[1]=m;
        bool possible=true;
        for (auto [u,v] : x.dag)
            if (offset[u] && offset[v] && offset[u]>=offset[v]) possible=false;
        if (!possible) continue;
        for (int i=lo[0]; i<=hi[0]; ++i) if (miss[0][i]==0) {
            Segment left=join(prefix[i],blocks[0]);
            for (int j=max(i,lo[1]); j<=hi[1]; ++j) {
                ++result.tested;
                if (miss[za][j]!=miss[za][i] || miss[za+zb][m]!=miss[za+zb][j]) continue;
                Segment s=join(join(join(left,slice(i,j)),blocks[1]),slice(j,m));
                ll c=x.c0+s.c;
                if (c>x.b) continue;
                ++result.legal;
                int g=x.q+s.g;
                double f=x.F(g,s.r,c);
                double points=100.*g/(x.q+100000.*(x.n-1))*exp(-double(c)/x.b-.000002*s.r);
                if (f>=tau-1e-12) ++result.hit;
                if (points>initial+1e-9) ++result.better;
                if (audit || result.best.empty() || points>result.points) {
                    Route r;
                    for (int k=0; k<=m; ++k) {
                        if (i==k) r.insert(r.end(),a.begin(),a.end());
                        if (j==k) r.insert(r.end(),b.begin(),b.end());
                        if (k<m) r.push_back(rest[k+1]);
                    }
                    if (audit) {
                        Piece real=x.evaluate(r);
                        assert(real.cost==c && real.quality==g && real.risks==s.r);
                        int at[N]{};
                        for (int k=1; k<=x.n; ++k) {
                            at[r[k-1]]=k; assert(x.l[r[k-1]]<=k && k<=x.h[r[k-1]]);
                        }
                        for (auto [u,v] : x.dag) assert(at[u]<at[v]);
                        for (int u : r) if (lock[u]) assert(at[lock[u]]==at[u]+1);
                    }
                    if (result.best.empty() || points>result.points) {
                        result.best=move(r); result.points=points;
                    }
                }
            }
        }
    }
    return result;
}

// Feasible compound successor jump: simultaneously rotate three heads so that
// P X Y Q becomes P Y X Q. A single nonidentity two-tail swap splits the tour.
// Enumerate all cuts. Deadlines are tested inside the outer loop.
struct Triple {
    int i=-1,j=0,k=0;
    double delta=0;
    ll cuts=0, legal=0;
};
static Triple bestTriple(const Instance& x, const int* lock, Clock::time_point end) {
    int n=x.n, a[N+1]{}, rank[N]{};
    ll op[N]{}, pp[N]{};
    for (int i=1; i<=n; ++i) {
        int u=x.a[i-1];
        rank[u]=i; a[i]=u;
        op[i]=op[i-1]+x.o[u]; pp[i]=pp[i-1]+x.p[u];
    }
    auto e=x.evaluate(x.a);
    Triple best;
    // For each middle cut j, find, for every start i, the first destination
    // of any DAG arc whose source lies in X=(i,j] and destination is in (j,n].
    // Computing the right-hand limit this way costs O(n*m) over one pass.
    for (int j=1; j<n; ++j) {
        if (Clock::now()>=end) break;
        if (lock[a[j]]) continue;
        int earliest[N]{}, last=n, shiftRight=n;
        earliest[j]=n;
        for (int k=j+1; k<=n; ++k) earliest[k]=min(earliest[k-1],k-x.l[a[k]]);
        for (int i=j-1; i>=0; --i) {
            int u=a[i+1];
            for (int id : x.out[u]) {
                int v=rank[x.dag[id].second];
                if (v>j) last=min(last,v-1);
            }
            shiftRight=min(shiftRight,x.h[u]-(i+1));
            int lim=min(last,j+shiftRight);
            if (lim<=j || earliest[j+1]<j-i) break;
            if (lock[a[i]]) continue;
            ll ox=op[j]-op[i], px=pp[j]-pp[i];
            int g0=x.gain[a[i]][a[j+1]]-x.gain[a[i]][a[i+1]]-x.gain[a[j]][a[j+1]];
            int r0=x.risk[a[i]][a[j+1]]-x.risk[a[i]][a[i+1]]-x.risk[a[j]][a[j+1]];
            for (int k=j+1; k<=lim && earliest[k]>=j-i; ++k) {
                if (lock[a[k]]) continue;
                ++best.cuts;
                ll dc=(op[k]-op[j])*px-ox*(pp[k]-pp[j]);
                if (e.cost+dc>x.b) continue;
                ++best.legal;
                int dg=g0+x.gain[a[k]][u]+x.gain[a[j]][a[k+1]]-x.gain[a[k]][a[k+1]];
                int dr=r0+x.risk[a[k]][u]+x.risk[a[j]][a[k+1]]-x.risk[a[k]][a[k+1]];
                double delta=x.F(e.quality+dg,e.risks+dr,e.cost+dc)-e.f;
                if (delta>best.delta+1e-12) best.i=i,best.j=j,best.k=k,best.delta=delta;
            }
        }
    }
    return best;
}
