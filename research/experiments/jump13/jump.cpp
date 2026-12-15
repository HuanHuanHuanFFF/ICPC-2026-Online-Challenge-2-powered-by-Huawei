// CF2291A / Q8 recovery experiment. This executable has no donor-file argument.
// From the repository root: python -B research/experiments/jump13/study.py build
#include <algorithm>
#include <array>
#include <bitset>
#include <cassert>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>
using namespace std;
using ll = long long;
using Clock = chrono::steady_clock;
using Route = vector<int>;
static constexpr int N = 501;
static constexpr int D = 0, T = N, Z = 2*N, G = 3*N, CAP = G+5000, GOAL = CAP+1;
static constexpr double EPS = 1e-8, INF = 1e100;
static ll pos(ll x) { return max(0LL, x); }
static double hinge(double x) { return max(0., x); }
static uint64_t mix(uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

struct Instance {
    int n, m, sumO = 0, q = 0; // q, gain, risk in thousandths
    ll b, c0 = 0, pairLB = 0;
    int o[N]{}, p[N]{}, l[N]{}, h[N]{}, gain[N][N]{}, risk[N][N]{};
    int ell[N][N]{};
    vector<pair<int,int>> dag;
    vector<int> in[N], out[N];
    Route a;
    void read(const string& input, const string& af) {
        ifstream file(input,ios::binary|ios::ate), g(af);
        assert(file && g);
        string data(size_t(file.tellg()),'\0');
        file.seekg(0); file.read(data.data(),streamsize(data.size()));
        istringstream f;
        // The two large matrices contain nonnegative fixed-point tokens.
        // Avoid per-token locale conversion (not part of the search budget).
        const char* cur=data.c_str();
        auto integer=[&]() -> ll {
            while (*cur && *cur<=' ') ++cur;
            ll x=0;
            while ('0'<=*cur && *cur<='9') x=x*10+(*cur++-'0');
            return x;
        };
        auto real=[&]() -> int {
            int x=int(integer())*1000;
            if (*cur=='.') {
                ++cur;
                for (int u=100; '0'<=*cur && *cur<='9'; u/=10) x+=(*cur++-'0')*u;
            }
            return x;
        };
        int initial;
        n=int(integer()); initial=int(integer()); b=integer();
        assert(n > 1 && n < N);
        for (int i=1; i<=n; ++i) {
            q += real();
            int fee;
            o[i]=int(integer()); p[i]=int(integer()); fee=int(integer());
            sumO += o[i];
            c0 += 1LL * initial * p[i] + 1LL * o[i] * fee;
        }
        for (auto mat : {gain, risk})
            for (int i=1; i<=n; ++i) for (int j=1; j<=n; ++j) mat[i][j] = real();
        f.str(cur);
        f >> m;
        assert(0 <= m && m <= 5000);
        for (int e=0; e<m; ++e) {
            int i, j;
            f >> i >> j;
            dag.emplace_back(i,j);
            in[j].push_back(e); out[i].push_back(e);
        }
        for (int i=1; i<=n; ++i) f >> l[i] >> h[i];
        a.resize(n);
        for (int& x : a) g >> x;
        assert(f && g);
    }
    void bounds() {
        // A is legal and hence a topological order.
        array<bitset<N>,N> pred{};
        for (int j : a) for (int e : in[j]) {
            int i = dag[e].first;
            pred[j] |= pred[i];
            pred[j].set(i);
        }
        pairLB = c0;
        for (int i=1; i<=n; ++i) {
            vector<int> freeO;
            int low = 1, high = n, base = 0;
            for (int j=1; j<=n; ++j) if (j != i) {
                if (pred[i][j]) base += o[j], ++low;
                else if (pred[j][i]) --high;
                else freeO.push_back(o[j]);
                if (i < j) {
                    ll ij = 1LL * o[i] * p[j], ji = 1LL * o[j] * p[i];
                    pairLB += pred[j][i] ? ij : pred[i][j] ? ji : min(ij,ji);
                }
            }
            l[i] = max(l[i],low); h[i] = min(h[i],high);
            assert(l[i] <= h[i]);
            sort(freeO.begin(),freeO.end());
            ell[i][low] = base;
            for (int k=low+1; k<=high; ++k) ell[i][k] = ell[i][k-1]+freeO[k-low-1];
        }
    }
    struct Real { int quality, risks; ll cost; double f, points; };
    double F(int quality, int risks, ll cost) const {
        // Only at a zero-quality infeasible state, use finite log floor.
        return log(max(1e-15,quality*.001)) - .000002*risks - double(cost)/b;
    }
    Real evaluate(const Route& r) const {
        int pre = 0, acc = 0, g = q, riskSum = 0;
        ll cost = c0;
        for (int i : r) {
            cost += 1LL*p[i]*acc; acc += o[i];
            g += gain[pre][i]; riskSum += risk[pre][i];
            pre = i;
        }
        return {g, riskSum, cost, F(g,riskSum,cost),
            100.*g/(q+100000.*(n-1))*exp(-double(cost)/b-.000002*riskSum)};
    }
};

#include "repair.hpp"

struct Move {
    enum Kind { NONE, SINGLE, SWAP, TIME, LOAD } kind = NONE;
    int i = -1, j = -1; // tail / other head or tail; seed / signed shift
    vector<int> group;
};
struct Change { double phi = 0, drop = 0; };
struct Choice {
    Move best, forced;
    double bestDelta = -EPS, ratio = INF, forcedDelta = 0, drop = 0;
    void offer(Change c, Move::Kind k, int i, int j, const vector<int>* group=nullptr) {
        auto setMove = [&](Move& x) {
            x.kind=k; x.i=i; x.j=j;
            if (group) x.group = *group; else x.group.clear();
        };
        if (c.phi < bestDelta) {
            bestDelta = c.phi;
            setMove(best);
        }
        if (c.drop > 1e-12 && c.phi >= -EPS && c.phi/c.drop < ratio) {
            ratio=c.phi/c.drop; forcedDelta=c.phi; drop=c.drop;
            setMove(forced);
        }
    }
};
struct Stats {
    ll attempts=0, moves=0, events=0, scans=0, singles=0, swaps=0, times=0, loads=0;
    ll groups=0, groupSize=0, groupTests=0, restarts=0, repeat=0, transitions=0;
    ll covers=0, paths=0, windowOK=0, dagOK=0, legalVisits=0, better=0, met=0;
    ll candidates=0, headTries=0, swapTries=0, records=0, recordCandidates=0;
    ll goalEvents=0, degEvents=0, zEvents=0, posEvents=0, budgetEvents=0;
    double best=0, worst=INF, atHit=-1, atLegal=-1, fakeMs=0, fakeBudgetMs=0;
    double setupMs=0, elapsed=0, bestRelax=0;
    ll spliceChecks=0, spliceValid=0, spliceBetter=0, spliceMet=0, triplePasses=0, tripleLegal=0;
    double spliceBest=0, spliceMs=0;
    int minStructural=INT32_MAX, initStructural=0;
};

struct Jump : Instance {
    Clock::time_point started;
    double elapsed() const { return chrono::duration<double,milli>(Clock::now()-started).count(); }
    string mode;
    bool guard, groups, events, audit, exact;
    double tau, scale, wallLimit, gap, logPart, basePoints, meanO;
    int stepLimit = 0, selected = GOAL;
    mt19937 rng;
    int randInt(int r) { return (uint64_t(rng())*unsigned(r))>>32; }
    int fixed[N]{}, s[N]{}, t[N]{}, z[N]{}, pin[N]{}, degErrors=0;
    vector<int> incoming[N], bad;
    double w[GOAL+1]{}, v[GOAL+1]{};
    int idx[GOAL+1]{};
    ll raw = 0, costHat = 0;
    int quality = 0, totalRisk = 0;
    uint64_t stateHash = 0;
    unordered_set<uint64_t> hashes;  // diagnostic only, never deduplicates legal orders
    set<Route> routes;
    Route winner;
    Stats st;
    bool has(const string& key) const { return mode.find(key)!=string::npos; }
    int structure() const { return int(bad.size())-(idx[GOAL]>=0)-(idx[CAP]>=0); }
    int deg(int i) const { return int(incoming[i].size()); }
    ll term(int i, int ti, int zi) const { return 1LL*p[i]*max(zi,ell[i][ti]); }
    void update(int r, double val) {
        v[r] = val;
        if (val>0 && idx[r]<0) {
            if (r<T) ++degErrors;
            idx[r] = int(bad.size());
            bad.push_back(r);
        } else if (val<=0 && idx[r]>=0) {
            if (r<T) --degErrors;
            idx[bad.back()] = idx[r]; bad[idx[r]] = bad.back();
            idx[r]=-1;
            bad.pop_back();
        }
    }
    int arcT(int i,int j) const {
        if (exact) return abs(t[i]+1-(j?t[j]:n+1));
        return j ? max(0,t[i]+1-t[j]) : 0;
    }
    int arcZ(int i,int j) const {
        if (exact) return abs(z[i]+o[i]-(j?z[j]:sumO));
        return j ? max(0,z[i]+o[i]-z[j]) : 0;
    }
    void updateArc(int i) {
        update(T+i,arcT(i,s[i]));
        update(Z+i,arcZ(i,s[i]));
    }
    void updateDag(int e) { auto [i,j]=dag[e]; update(G+e,max(0,t[i]+1-t[j])); }
    void updateGlobal() {
        costHat = max(pairLB,raw);
        logPart = F(quality,totalRisk,0);
        gap = scale*(tau-(logPart-double(costHat)/b));
        update(GOAL,hinge(gap));
        update(CAP,scale*pos(costHat-b)/b);
    }
    void link(int i, int j) {
        s[i]=j; pin[i]=deg(j); incoming[j].push_back(i);
        quality += gain[i][j]; totalRisk += risk[i][j]; stateHash ^= mix(i*N+j);
    }
    void relink(int i, int j) {
        int old = s[i], last = incoming[old].back();
        pin[last]=pin[i]; incoming[old][pin[i]]=last; incoming[old].pop_back();
        quality -= gain[i][old]; totalRisk -= risk[i][old]; stateHash ^= mix(i*N+old);
        link(i,j);
        update(D+old,abs(deg(old)-1));
        update(D+j,abs(deg(j)-1));
        updateArc(i);
    }
    void reset() {
        bad.clear(); degErrors=0;
        fill(begin(idx),end(idx),-1); fill(begin(v),end(v),0.);
        fill(begin(w),end(w),3.);
        w[CAP]=3; w[GOAL]=1;
        int acc = 0, pre = 0, k = 0;
        quality=q; totalRisk=0; raw=c0; stateHash=0;
        for (int i=0; i<=n; ++i) incoming[i].clear();
        for (int i : a) {
            t[i]=++k; z[i]=acc; acc+=o[i]; pre=i;
            raw += term(i,t[i],z[i]);
        }
        assert(pre && raw==evaluate(a).cost);
        ll suffix = 0;
        for (int u=n; u>=0; --u) {
            int i = u ? a[u-1] : 0;
            int j = u==n ? 0 : a[u];
            w[D+i] = has("hard") ? 10000. : 20.; w[T+i] = 1.5;
            w[Z+i] = has("suffix") ? max(1./meanO,scale*suffix/b) : 1./meanO;
            suffix += p[i];
            link(i,fixed[i] ? fixed[i] : j);
            updateArc(i);
        }
        for (int i=0; i<=n; ++i) update(D+i,abs(deg(i)-1));
        for (int e=0; e<m; ++e) updateDag(e);
        updateGlobal();
        hashes.insert(stateHash);
    }

    // All moves carry the exact weighted delta and the reduction of the chosen row.
    void touch(Change& c, int r, double nv) const {
        double d=nv-v[r];
        c.phi+=w[r]*d;
        if (r==selected) c.drop-=d;
    }
    void edgeCost(Change& c,int dg,int dr) const {
        if (w[GOAL]>100) {
            // Huge event prices can amplify the round-off difference between
            // log1p increments and log recomputation on commit.
            touch(c,GOAL,hinge(scale*(tau-F(quality+dg,totalRisk+dr,costHat))));
            return;
        }
        double dgF = quality>0 && quality+dg>0 ?
            -log1p(double(dg)/quality) : log(max(1e-15,.001*quality)/max(1e-15,.001*(quality+dg)));
        touch(c,GOAL,hinge(gap+scale*(dgF+.000002*dr)));
    }
    void costChange(Change& c,ll dc) const {
        ll next = max(pairLB,raw+dc);
        if (next==costHat) return;
        touch(c,CAP,scale*pos(next-b)/b);
        touch(c,GOAL,hinge(scale*(tau-(logPart-double(next)/b))));
    }
    void replaceArc(Change& c, int i, int j) const {
        touch(c,T+i,arcT(i,j)); touch(c,Z+i,arcZ(i,j));
    }
    void single(Choice& best,int i,int j) {
        const int a0=s[i];
        if (fixed[i] || j==i || j==a0) return;
        ++st.candidates; ++st.headTries;
        Change c;
        touch(c,D+a0,abs(deg(a0)-2));
        touch(c,D+j,deg(j));
        replaceArc(c,i,j);
        edgeCost(c,gain[i][j]-gain[i][a0],risk[i][j]-risk[i][a0]);
        best.offer(c,Move::SINGLE,i,j);
    }
    void swapHeads(Choice& best,int i,int k) {
        int j=s[k], a0=s[i];
        if (fixed[i] || fixed[k] || j==i || a0==k || j==a0) return;
        ++st.candidates; ++st.swapTries;
        Change c;
        replaceArc(c,i,j); replaceArc(c,k,a0);
        edgeCost(c,gain[i][j]+gain[k][a0]-gain[i][a0]-gain[k][j],
                 risk[i][j]+risk[k][a0]-risk[i][a0]-risk[k][j]);
        best.offer(c,Move::SWAP,i,k);
    }
    void scan(Choice& best,int i) {
        if (fixed[i]) return;
        ++st.scans;
        for (int j=0; j<=n; ++j) single(best,i,j);
        for (int k=0; k<=n; ++k) swapHeads(best,i,k);
    }

    // For both a singleton and a tight cluster collect exactly the moving cut.
    struct Cut { int row, residual, sign; };
    struct Line {
        vector<int> nodes;
        vector<Cut> cut;
        int low=-100000000, high=100000000;
    };
    Line makeLine(int root, bool load, int dir) const {
        Line line;
        bitset<N> inside;
        const int *x=load?z:t;
        auto add = [&](int i) {
            if (!inside[i]) { inside[i]=true; line.nodes.push_back(i); }
        };
        add(root);
        for (size_t k=0; k<line.nodes.size(); ++k) {
            int i=line.nodes[k], j=s[i];
            if (!i) { line.low=line.high=0; return line; }
            line.low=max(line.low,(load?0:l[i])-x[i]);
            line.high=min(line.high,(load?sumO-o[i]:h[i])-x[i]);
            if (dir>0) {
                if (j && x[i]+(load?o[i]:1)==x[j]) add(j);
                if (!load) for (int e : out[i])
                    if (t[i]+1==t[dag[e].second]) add(dag[e].second);
            } else if (dir<0) {
                for (int u : incoming[i]) if (x[u]+(load?o[u]:1)==x[i]) add(u);
                if (!load) for (int e : in[i])
                    if (t[dag[e].first]+1==t[i]) add(dag[e].first);
            }
        }
        if (dir>0) line.low=0;
        if (dir<0) line.high=0;
        if (line.low==line.high) return line;
        int offset=load ? Z : T;
        for (int i : line.nodes) {
            int j=s[i];
            if (j && !inside[j]) line.cut.push_back({offset+i,x[i]+(load?o[i]:1)-x[j],1});
            if (!j && exact) line.cut.push_back({offset+i,x[i]+(load?o[i]:1)-(load?sumO:n+1),1});
            for (int u : incoming[i]) if (!inside[u])
                line.cut.push_back({offset+u,x[u]+(load?o[u]:1)-x[i],-1});
            if (!load) {
                for (int e : in[i]) if (!inside[dag[e].first])
                    line.cut.push_back({G+e,t[dag[e].first]+1-t[i],-1});
                for (int e : out[i]) if (!inside[dag[e].second])
                    line.cut.push_back({G+e,t[i]+1-t[dag[e].second],1});
            }
        }
        return line;
    }
    void optimize(Choice& best, int root, bool load, int dir=0) {
        if (!root) return;
        Line line=makeLine(root,load,dir);
        if (line.low==line.high || (dir && line.nodes.size()==1)) return;
        if (dir) ++st.groupTests;
        auto probe = [&](int dx) {
            if (!dx) return 0.;
            ++st.candidates;
            Change c;
            for (auto [r,res,sign] : line.cut) {
                int y=res+sign*dx;
                touch(c,r,exact && r<G ? abs(y) : max(0,y));
            }
            ll dc=0;
            for (int i : line.nodes) {
                dc += term(i,t[i]+(!load?dx:0),z[i]+(load?dx:0))-term(i,t[i],z[i]);
            }
            costChange(c,dc);
            best.offer(c,load?Move::LOAD:Move::TIME,root,dx,&line.nodes);
            return c.phi;
        };
        int lo=line.low, hi=line.high;
        // Discrete convex search. Keep all probes, including expensive repairs.
        while (lo<hi) {
            int mid=lo+(hi-lo)/2;
            double a1=probe(mid), a2=probe(mid+1);
            if (a1<=a2) hi=mid; else lo=mid+1;
        }
        probe(lo);
        if (line.low<0) probe(-1);
        if (line.high>0) probe(1);
        for (auto [r,res,sign] : line.cut) if (r==selected)
            probe(clamp(-res*sign,line.low,line.high));
        if (selected==GOAL || selected==CAP) probe(line.low);
    }
    void options(Choice& best) {
        int r=selected;
        if (r<T) {
            if (!deg(r)) {
                for (int i=0; i<=n; ++i) single(best,i,r);
            } else {
                for (int i : incoming[r]) scan(best,i);
            }
        } else if (r<CAP) {
            bool load=r>=Z && r<G;
            int i,j;
            if (r<G) {
                i=r-(load?Z:T); j=s[i];
                scan(best,i);
            } else {
                i=dag[r-G].first; j=dag[r-G].second;
            }
            optimize(best,i,load); optimize(best,j,load);
            if (!best.best.kind && groups) {
                int sign=1;
                if (exact && r<G && (load ? z[i]+o[i]-(j?z[j]:sumO) : t[i]+1-(j?t[j]:n+1))<0)
                    sign=-1;
                optimize(best,i,load,-sign); optimize(best,j,load,sign);
            }
            if ((!best.best.kind && r>=G) || fixed[i]) {
                if (randInt(2)) scan(best,j);
                else if (deg(i)) scan(best,incoming[i][randInt(deg(i))]);
            }
        } else {
            int i=1+randInt(n);
            if (r==GOAL) scan(best,randInt(n+1));
            optimize(best,i,true); optimize(best,i,false);
            if (!best.best.kind && groups) optimize(best,i,true,-1);
        }
        if (!best.best.kind && !randInt(4)) scan(best,randInt(n+1));
    }

    // Full replay is independent of t,z. Never optimize return counts by discarding
    // inferior legal routes; the gate is about *reaching* those routes.
    void collect() {
        if (degErrors) return;
        ++st.covers;
        Route order;
        order.reserve(n);
        int location[N]{};
        for (int i=s[0]; i; i=s[i]) {
            assert(!location[i]);
            order.push_back(i); location[i]=int(order.size());
        }
        if (int(order.size())!=n) return;
        ++st.paths;
        for (int i : order) if (location[i]<l[i] || location[i]>h[i]) return;
        ++st.windowOK;
        for (auto [i,j] : dag) if (location[i]>=location[j]) return;
        ++st.dagOK;
        Real e=evaluate(order);
        assert(e.quality==quality && e.risks==totalRisk);
        if (e.cost>b) return;
        double now=elapsed();
        if (!stepLimit && now>wallLimit) return;
        ++st.legalVisits;
        if (!routes.insert(order).second) return;
        if (st.atLegal<0) st.atLegal=now;
        if (e.points>basePoints+1e-9) ++st.better;
        if (e.f>=tau-1e-12) {
            ++st.met;
            if (st.atHit<0) st.atHit=now;
        }
        if (winner.empty() || e.points>st.best) {
            if (e.points>basePoints+1e-9) {
                ++st.records;
                st.recordCandidates=st.candidates;
            }
            st.best=e.points; winner=order;
        }
        st.worst=min(st.worst,e.points);
    }
    void commit(const Move& mv) {
        ++st.moves;
        int i=mv.i, j=mv.j;
        if (mv.kind==Move::SINGLE || mv.kind==Move::SWAP) {
            if (mv.kind==Move::SINGLE) { ++st.singles; relink(i,j); }
            else {
                ++st.swaps;
                int a0=s[i], a1=s[j];
                relink(i,a1); relink(j,a0);
            }
            updateGlobal();
            ++st.transitions;
            if (!hashes.insert(stateHash).second) ++st.repeat;
            collect();
        } else {
            bool load=mv.kind==Move::LOAD;
            if (load) ++st.loads; else ++st.times;
            if (mv.group.size()>1) { ++st.groups; st.groupSize+=mv.group.size(); }
            for (int u : mv.group) {
                raw-=term(u,t[u],z[u]);
                (load?z[u]:t[u])+=j;
                raw+=term(u,t[u],z[u]);
            }
            for (int u : mv.group) {
                updateArc(u);
                for (int pre : incoming[u]) updateArc(pre);
                if (!load) {
                    for (int e : in[u]) updateDag(e);
                    for (int e : out[u]) updateDag(e);
                }
            }
            updateGlobal();
        }
    }
    double verifyState() const {
        ll rawCheck=c0;
        int g=q, risks=0, d[N]{};
        double result=0;
        auto check=[&](int r,double val) {
            assert(abs(val-v[r])<1e-7);
            assert((idx[r]>=0)==(val>0));
            if (val>0) assert(bad[idx[r]]==r);
            result+=val*w[r];
        };
        for (int i=0; i<=n; ++i) {
            int j=s[i];
            assert(i!=j && (!fixed[i] || fixed[i]==j) && incoming[j][pin[i]]==i);
            assert(l[i]<=t[i] && t[i]<=h[i] && 0<=z[i] && z[i]<=sumO-o[i]);
            rawCheck+=term(i,t[i],z[i]); g+=gain[i][j]; risks+=risk[i][j]; ++d[j];
            check(T+i,arcT(i,j)); check(Z+i,arcZ(i,j));
        }
        for (int i=0; i<=n; ++i) { assert(deg(i)==d[i]); check(i,abs(d[i]-1)); }
        for (int e=0; e<m; ++e) check(G+e,max(0,t[dag[e].first]+1-t[dag[e].second]));
        assert(rawCheck==raw && g==quality && risks==totalRisk && costHat==max(rawCheck,pairLB));
        check(CAP,scale*pos(costHat-b)/b);
        check(GOAL,hinge(scale*(tau-F(g,risks,costHat))));
        return result;
    }
    bool step() {
        ++st.attempts;
        selected=bad[randInt(int(bad.size()))];
        Choice choice;
        options(choice);
        const Move* move=&choice.best;
        double predicted=choice.bestDelta;
        if (!choice.best.kind) {
            if (!events || !choice.forced.kind) return false;
            // The selected row gets just enough extra weight for a strict descent.
            double extra=max(0.,choice.ratio) + (1e-5+1e-7*abs(choice.forcedDelta))/choice.drop;
            w[selected]+=extra;
            ++st.events;
            if (selected==GOAL) ++st.goalEvents;
            else if (selected==CAP) ++st.budgetEvents;
            else if (selected<T) ++st.degEvents;
            else if (selected>=Z && selected<G) ++st.zEvents;
            else ++st.posEvents;
            move=&choice.forced;
            predicted=choice.forcedDelta-choice.drop*extra;
        }
        double old=audit?verifyState():0.;
        commit(*move);
        if (audit) {
            double now=verifyState();
            if (!(predicted<0 && abs((now-old)-predicted)<1e-6+2e-9*abs(old))) {
                cerr << setprecision(17) << st.attempts << " row " << selected << " price " << w[selected]
                     << " kind " << move->kind << " i " << move->i << " dx " << move->j
                     << " group " << move->group.size() << " old " << old << " new " << now
                     << " predict " << predicted << " discrepancy " << now-old-predicted << '\n';
            }
            assert(predicted<0 && abs((now-old)-predicted)<1e-6+2e-9*abs(old));
        }
        return true;
    }
    void solve() {
        started=Clock::now();
        guard=!has("raw"); groups=!has("plain"); events=!has("static"); audit=has("audit");
        exact=has("exact");
        if (guard) bounds();
        Real start=evaluate(a);
        assert(start.quality>0 && start.cost<=b && start.f<tau);
        basePoints=start.points;
        scale=start.quality*.001;
        meanO=max(1.,double(sumO)/n);
        bool compound=has("triple");
        if (has("warm") || has("stable") || compound) {
            double timestamp=elapsed();
            SpliceResult splice=stableSplice(*this,fixed,tau,audit);
            st.spliceMs=elapsed()-timestamp;
            st.spliceValid=splice.legal; st.spliceChecks=splice.tested;
            st.spliceBetter=splice.better; st.spliceMet=splice.hit; st.spliceBest=splice.points;
            st.candidates+=splice.tested;
            if (!splice.best.empty()) a=move(splice.best);
        }
        reset();
        st.initStructural=structure();
        if (audit) verifyState();
        collect();
        st.setupMs=elapsed();
        if (compound || has("stable")) {
            st.minStructural=structure();
            auto end=started+chrono::microseconds(ll(wallLimit*1000.));
            if (stepLimit) end=Clock::time_point::max();
            while (compound && !winner.empty() && Clock::now()<end) {
                Triple mv=bestTriple(*this,fixed,end);
                ++st.triplePasses; st.candidates+=mv.cuts; st.tripleLegal+=mv.legal;
                if (mv.i<0 || Clock::now()>=end) break;
                double old=evaluate(a).f;
                rotate(a.begin()+mv.i,a.begin()+mv.j,a.begin()+mv.k);
                assert(abs(evaluate(a).f-old-mv.delta)<1e-9);
                ++st.moves;
                reset(); collect();
                if (audit) { verifyState(); assert(routes.count(a)); }
            }
            st.bestRelax=st.best;
            st.elapsed=elapsed();
            return;
        }
        ll lastReset=0, lastMove=0;
        while (true) {
            double at=elapsed();
            if (stepLimit ? st.attempts>=stepLimit : at>=wallLimit) break;
            st.minStructural=min(st.minStructural,structure());
            st.bestRelax=max(st.bestRelax,100.*quality/(q+100000.*(n-1))*exp(-double(costHat)/b-.000002*totalRisk));
            bool fake=v[GOAL]==0 && structure()>0;
            bool fakeBudget=fake && v[CAP]==0;
            if (bad.empty()) break;
            if (step()) lastMove=st.attempts;
            if (st.attempts-lastReset>=4096 || st.attempts-lastMove>500 || w[selected]>1e7) {
                ++st.restarts;
                reset();
                lastReset=lastMove=st.attempts;
            }
            if (fake) {
                double dt=elapsed()-at;
                st.fakeMs+=dt;
                if (fakeBudget) st.fakeBudgetMs+=dt;
            }
        }
        st.elapsed=elapsed();
    }
    void report(const string& base) {
        ofstream answer(base+".out"), all(base+".all");
        assert(answer && all);
        auto write=[](ostream& f,const Route& r) { for (int i : r) f << i << ' '; f << '\n'; };
        if (!winner.empty()) write(answer,winner);
        else st.worst=0;
        for (const auto& r : routes) write(all,r);
        cout << setprecision(15) << "{\"valid\":" << routes.size();
#define FIELD(key) cout << ",\"" #key "\":" << st.key
        FIELD(attempts); FIELD(moves); FIELD(events); FIELD(scans); FIELD(singles); FIELD(swaps);
        FIELD(times); FIELD(loads); FIELD(groups); FIELD(groupSize); FIELD(groupTests); FIELD(restarts);
        FIELD(transitions); FIELD(repeat); FIELD(covers); FIELD(paths); FIELD(windowOK); FIELD(dagOK);
        FIELD(legalVisits); FIELD(better); FIELD(met); FIELD(candidates); FIELD(headTries); FIELD(swapTries);
        FIELD(records); FIELD(recordCandidates); FIELD(goalEvents); FIELD(degEvents); FIELD(zEvents);
        FIELD(posEvents); FIELD(budgetEvents); FIELD(best); FIELD(worst); FIELD(atHit); FIELD(atLegal);
        FIELD(fakeMs); FIELD(fakeBudgetMs); FIELD(setupMs); FIELD(elapsed); FIELD(bestRelax);
        FIELD(minStructural); FIELD(initStructural);
        FIELD(spliceChecks); FIELD(spliceValid); FIELD(spliceBetter); FIELD(spliceMet);
        FIELD(spliceBest); FIELD(spliceMs); FIELD(triplePasses); FIELD(tripleLegal);
#undef FIELD
        cout << "}\n";
    }
};

int main(int argc,char** argv) {
    if (argc!=10) {
        cerr << "jump INPUT A OUTPUT_PREFIX TAU I,J,K,L SEED MS MODE STEPS\n";
        return 2;
    }
    auto p=make_unique<Jump>();
    p->read(argv[1],argv[2]);
    p->tau=stod(argv[4]);
    string hints=argv[5];
    replace(hints.begin(),hints.end(),',',' ');
    istringstream arcs(hints);
    int i,j,count=0;
    while (arcs>>i>>j) {
        assert(i>0 && i<=p->n && j>0 && j<=p->n && i!=j && !p->fixed[i]);
        p->fixed[i]=j; ++count;
    }
    assert(count==2);
    p->rng.seed(stoul(argv[6]));
    p->wallLimit=stod(argv[7]); p->mode=argv[8]; p->stepLimit=stoi(argv[9]);
    p->solve();
    p->report(argv[3]);
}
