#pragma once
// Paste after V5's `namespace relink`. No change to its RNG or data layout.
// A slot is a subpath of length d. At least one fixed vertex between slots
// makes BOTH seam edges linear in the slot assignment. Costs are NOT linear.
namespace slot13 {

struct Stats {
    int passes=0, active=0, live=0, span=0, components=0, match=0, wins=0;
    int arcs=0, moves=0, cycles=0, maxCycle=0, far=0, wholeOver=0, subset=0;
    ll maxCross=0, maxError2=0;
};
enum Pick { Blind, Live, Structured };
struct Options {
    Pick pick=Structured;
    int maxRounds=4096;
    bool blocks=true, subsets=true;
    unsigned rng=0xa3d61c91u;
};
struct Unit {
    int at, left, right;
    ll out, pin, prefix, suffix;
    bool accepts(int t) const {return left<=t && t<=right;}
};
struct Change {
    int g=0, r=0;
    ll c=0;
    void add(Change v, int sign=1) {
        g+=sign*v.g; r+=sign*v.r; c+=sign*v.c;
    }
};
struct Solver {
    Options opt;
    Stats st;
    Route src;
    int d, pos[N];
    ll lpre[N], ppre[N];
    vector<Unit> slots;
    vector<int> from;
    double lambda=1;
    unsigned roll() {
        auto &x=opt.rng;
        x^=x<<13; x^=x>>17; x^=x<<5;
        return x;
    }
    // Exact new ports for block u placed in slot v. Internal edges never change.
    Edge ports(const Unit &u,const Unit &v) const {
        auto &a=src.a;
        Edge e=edge[a[v.at-1]][a[u.at]], f=edge[a[u.at+d-1]][a[v.at+d]];
        return {e.gain+f.gain,e.risk+f.risk};
    }
    // Twice the derivative of the skew-symmetric pair-cost expression.
    // Row/column potentials cancel. Exact on transpositions, not on cycles.
    ll linear2(const Unit &u,const Unit &v) const {
        return (u.pin-v.pin)*(2*v.prefix+v.out) +
               (u.out-v.out)*(2*v.suffix+v.pin);
    }
    bool select(int round) {
        src=best;
        d=opt.blocks ? (round%6==1 ? 2 : round%6==4 ? 3 : 1) : 1;
        if(n<2*d+1) return false;
        auto &a=src.a;
        lpre[0]=ppre[0]=0;
        for(int t=1;t<=n;++t) {
            int x=a[t];
            pos[x]=t;
            lpre[t]=lpre[t-1]+len[x]; ppre[t]=ppre[t-1]+price[x];
        }
        // Members of a moving block need no external precedence bound on each other.
        int last=n-d+1;
        vector<Unit> pool(last+1);
        int avail[N]{}, start[N]{};
        for(int t=1;t<=last;++t) {
            auto &b=pool[t];
            b={t,1,last,lpre[t+d-1]-lpre[t-1],ppre[t+d-1]-ppre[t-1],
               lpre[t-1],ppre[n]-ppre[t+d-1]};
            for(int j=0;j<d;++j) {
                int x=a[t+j];
                b.left=max(b.left,lo[x]-j); b.right=min(b.right,hi[x]-j);
                for(int y:pred[x]) if(pos[y]<t) b.left=max(b.left,pos[y]+1-j);
                for(int y:succ[x]) if(pos[y]>=t+d) b.right=min(b.right,pos[y]-1-j);
            }
            bool ok=t-b.left>d || b.right-t>d;
            avail[t]=avail[t-1]+ok;
            if(ok) {++start[b.left];--start[b.right+1];}
        }
        if(!round) st.active=avail[last];
        if(avail[last]<2) return false;
        // Weighted independent set of intervals [t,t+d] including the trailing gap.
        // Filter out slots with no alternative destination or incoming block first.
        int f[N]{},take[N]{},inside=0;
        for(int t=1;t<=last;++t) {
            inside+=start[t];
            auto &b=pool[t];
            bool live=avail[t]!=avail[t-1];
            int other=avail[b.right]-avail[b.left-1]-live;
            bool keep=opt.pick==Blind || (live && (opt.pick==Live || (inside>=2 && other>0)));
            int weight=1+int(roll()%4096);
            if(opt.pick==Structured) weight+=round ? 600 : 4096;
            int score=f[max(0,t-d-1)]+weight;
            f[t]=f[t-1];
            if(keep && score>f[t]) { f[t]=score; take[t]=1; }
        }
        slots.clear();
        int id[N]{};
        for(int t=last;t>0;) {
            if(!take[t]) {--t; continue;}
            if(avail[t]!=avail[t-1]) slots.push_back(pool[t]);
            t-=d+1;
        }
        reverse(slots.begin(),slots.end());
        if(slots.size()<2) return false;
        for(int i=0;i<(int)slots.size();++i)
            for(int j=0;j<d;++j) id[a[slots[i].at+j]]=i+1;
        // Split every edge joining two moving units at an old feasible cut.
        // All choices of cycles, including rejecting just one, remain feasible.
        for(auto &u:slots) for(int j=0;j<d;++j) {
            int x=a[u.at+j];
            for(int y:succ[x]) if(id[y] && id[y]!=id[x]) {
                auto &v=slots[id[y]-1];
                int cut=pos[x]+int(roll()%unsigned(pos[y]-pos[x]));
                u.right=min(u.right,cut-j);
                v.left=max(v.left,cut+1-(pos[y]-v.at));
            }
        }
        return true;
    }
    // Dense primal-dual assignment within one SCC. Maintain a packed list of
    // unscanned columns; prefer an unmatched column on ties (common for anchors).
    void assign(const vector<int> &ids) {
        int m=(int)ids.size();
        ++st.components;
        st.span=max(st.span,slots[ids.back()].at-slots[ids.front()].at);
        vector<double> w(m*m,1e30);
        double inv=1./max(1,src.quality);
        for(int j=0;j<m;++j) {
            auto &v=slots[ids[j]];
            auto old=ports(v,v);
            for(int i=0;i<m;++i) {
                auto &u=slots[ids[i]];
                if(!u.accepts(v.at)) continue;
                st.arcs+=(i!=j);
                auto e=ports(u,v);
                w[i*m+j]=(old.gain-e.gain)*inv+2e-6*(e.risk-old.risk)
                         +lambda*linear2(u,v)*(.5/budget);
            }
        }
        double u[N]{},v[N]{},dist[N];
        int mate[N],parent[N],freeCol[N],visited[N];
        fill_n(mate,m+1,-1);
        for(int r=0;r<m;++r) {
            iota(freeCol,freeCol+m,0);
            fill_n(dist,m,1e31);
            int c=m,k=m;
            mate[c]=r;
            do {
                visited[m-k]=c;
                int x=mate[c],idx=0;
                const double *row=&w[x*m];
                double step=1e32;
                for(int p=0;p<k;++p) {
                    int j=freeCol[p];
                    double z=row[j]-u[x]-v[j];
                    if(z<dist[j]) { dist[j]=z; parent[j]=c; }
                    if(dist[j]<step || (dist[j]==step && mate[j]<0))
                        step=dist[j], idx=p;
                }
                for(int p=0;p<=m-k;++p) {
                    int j=visited[p]; u[mate[j]]+=step; v[j]-=step;
                }
                for(int p=0;p<k;++p) dist[freeCol[p]]-=step;
                c=freeCol[idx]; freeCol[idx]=freeCol[--k];
            } while(mate[c]>=0);
            while(c!=m) { mate[c]=mate[parent[c]]; c=parent[c]; }
        }
        for(int j=0;j<m;++j) from[ids[j]]=ids[mate[j]];
    }
    // A legal perfect assignment consists of directed cycles; inter-SCC arcs
    // cannot appear. This also removes implicit anchors (nontrivial windows).
    void match() {
        int k=(int)slots.size(),tin[N]{},low[N],stack[N],top=0,tick=0,total=0;
        bool on[N]{};
        from.resize(k); iota(from.begin(),from.end(),0);
        auto visit=[&](auto &&self,int i)->void {
            stack[top++]=i; on[i]=true; low[i]=tin[i]=++tick;
            for(int j=0;j<k;++j) if(slots[i].accepts(slots[j].at)) {
                if(!tin[j]) self(self,j),low[i]=min(low[i],low[j]);
                else if(on[j]) low[i]=min(low[i],tin[j]);
            }
            if(low[i]!=tin[i]) return;
            vector<int> ids;
            do {
                int j=stack[--top];
                ids.push_back(j); on[j]=false;
            } while(ids.back()!=i);
            if(ids.size()>1) {
                sort(ids.begin(),ids.end()); total+=(int)ids.size();
                assign(ids);
            }
        };
        for(int i=0;i<k;++i) if(!tin[i]) visit(visit,i);
        st.live=max(st.live,total);
        ++st.match;
    }
    // Simultaneous relocation: first derivatives alone can even predict
    // the wrong side of the budget. Split all second-order terms by cycle.
    void evaluate() {
        int k=(int)slots.size(),id[N]{},c=0;
        for(int i=0;i<k;++i) if(from[i]!=i && !id[i]) {
            ++c; int size=0;
            for(int j=i;!id[j];j=from[j]) id[j]=c, ++size;
            st.maxCycle=max(st.maxCycle,size);
        }
        if(!c) { lambda=1+(lambda-1)*.5; return; }
        st.cycles+=c;
        vector<Change> own(c+1);
        vector<ll> cross((c+1)*(c+1));
        auto pairCost=[&](int i,int j)->ll& {return cross[i*(c+1)+j];};
        ll dl[N]{},predicted=0;
        Change all;
        for(int j=0;j<k;++j) if(int t=id[j]) {
            auto &v=slots[j], &u=slots[from[j]];
            Edge x=ports(u,v), y=ports(v,v);
            dl[j]=u.out-v.out;
            ll dp=u.pin-v.pin;
            predicted+=linear2(u,v);
            own[t].add({x.gain-y.gain,x.risk-y.risk,dp*v.prefix+dl[j]*v.suffix});
            for(int i=0;i<j;++i) if(int h=id[i]) {
                ll dc=dl[i]*dp;
                if(h==t) own[t].c+=dc;
                else pairCost(h,t)+=dc,pairCost(t,h)+=dc;
            }
        }
        for(int i=1;i<=c;++i) {
            all.add(own[i]);
            for(int j=1;j<i;++j) {
                all.c+=pairCost(i,j);
                st.maxCross=max(st.maxCross,abs(pairCost(i,j)));
            }
        }
        st.maxError2=max(st.maxError2,abs(predicted-2*all.c));
        bool over=src.cost+all.c>budget;
        st.wholeOver+=over;
        lambda=over ? min(256.,lambda*1.6) : max(1.,lambda*.82);
        auto value=[&](Change z) {
            if(src.cost+z.c>budget || src.quality+z.g<=0) return -1e99;
            return log(double(src.quality+z.g))-2e-6*(src.risk+z.r)
                   -(src.cost+z.c)/double(budget);
        };
        double top=src.value();
        vector<char> chosen(c+1,1), keep;
        Change result;
        auto test=[&](Change z) {
            double score=value(z);
            if(score>top+1e-14) { top=score; keep=chosen; result=z; }
        };
        test(all);
        if(opt.subsets && c>=2) {
            if(c<=10) {
                // Exact search on the set of up to 10 cycles (not on permutations).
                auto walk=[&](auto &&self,int i,Change z)->void {
                    if(i>c) {test(z); return;}
                    chosen[i]=0; self(self,i+1,z);
                    chosen[i]=1; z.add(own[i]);
                    for(int j=1;j<i;++j) if(chosen[j]) z.c+=pairCost(i,j);
                    self(self,i+1,z);
                };
                walk(walk,1,Change{});
            } else {
                // Remove least useful cycles one by one, and also grow from empty.
                for(int dir:{-1,1}) {
                    fill(chosen.begin(),chosen.end(),dir<0);
                    Change cur=dir<0 ? all : Change{};
                    vector<Change> inc=own;
                    if(dir<0) for(int i=1;i<=c;++i)
                        for(int j=1;j<=c;++j) inc[i].c+=pairCost(i,j);
                    for(int step=1;step<c;++step) {
                        int take=0; double mx=-1e100;
                        for(int j=1;j<=c;++j) if(bool(chosen[j])==(dir<0)) {
                            auto z=inc[j]; double cost=z.c/double(budget);
                            double w=dir*(z.g/double(max(1,src.quality+cur.g))-2e-6*z.r-cost);
                            if(src.cost+cur.c+dir*z.c>budget) w-=1+max(0.,dir*cost);
                            if(w>mx) mx=w,take=j;
                        }
                        chosen[take]^=1; cur.add(inc[take],dir); test(cur);
                        for(int j=1;j<=c;++j) inc[j].c+=dir*pairCost(j,take);
                    }
                }
            }
        }
        if(keep.empty()) return;
        Route r=src;
        for(int j=0;j<k;++j) if(id[j] && keep[id[j]]) {
            int t=slots[j].at,b=slots[from[j]].at;
            copy_n(src.a.begin()+b,d,r.a.begin()+t);
            ++st.moves; st.far=max(st.far,abs(t-b));
        }
        r.measure();
        if(r.cost!=src.cost+result.c || r.quality!=src.quality+result.g || r.risk!=src.risk+result.r)
            throw logic_error("slot13 cost/seam mismatch");
        if(r.cost<=budget && r.value()>src.value()) {
            record(r); ++st.wins;
            st.subset+=bool(count(keep.begin()+1,keep.end(),0));
        }
    }
    Stats run(double until) {
        if(best.cost>budget) return st;
        for(int it=0;it<opt.maxRounds && elapsed()<until;++it) {
            ++st.passes;
            if(!select(it)) continue;
            match();
            evaluate();
        }
        return st;
    }
};
inline Stats run(double until, Options opt={}) {
    Solver s;
    s.opt=opt;
    return s.run(until);
}
} // namespace slot13
