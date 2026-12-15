// Generated v5.inc comes only from the archived V5 plus the hooks in run.py.
#include <bits/stdc++.h>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
using namespace std;
#ifdef WALL
constexpr bool detailed = false;
#else
constexpr bool detailed = true;
#endif

bool useChain, newBase, feedback;
long long beamLower[2], beamOver, totalProps, totalMoved;
int beamDone[2], adjustments;
uint64_t beamHash;
double lastOffset;
double temperature(double t, double offset);
void preparePairs();
void checkSingle(int l, int j, int k, int r);
int possible, within;
bool offered, probe;
inline void observe(bool ok) {
    ++possible;
    within += ok;
}
#include "v5.inc"

double cpuTime() {
    FILETIME start, stop, k, u;
    if (!GetProcessTimes(GetCurrentProcess(), &start, &stop, &k, &u)) abort();
    auto toSec = [](FILETIME t) { return 1e-7 * (t.dwLowDateTime + 4294967296. * t.dwHighDateTime); };
    return toSec(k) + toSec(u);
}

// Prefix state is exactly V5 for both arms. Replace only the value function
// on each two-chain suffix: V4.1 uses independent pairwise minima there.
void preparePairs() {
    using namespace chainPath;
    lower = fixedCost;
    for (int x = 1; x <= n; ++x) {
        for (int y = 1; y < x; ++y) {
            ll xy = len[x]*price[y], yx = len[y]*price[x];
            if (before[y][x] || hi[x] <= lo[y]) lower += xy;
            else if (before[x][y] || hi[y] <= lo[x]) lower += yx;
            else {
                lower += min(xy, yx);
                if (reverseOrder) swap(xy, yx);
                fee[x][y] = max(0LL, xy-yx);
                fee[y][x] = max(0LL, yx-xy);
            }
        }
    }
    // Head y represents itself and the whole suffix of its chain.
    // Keep own-chain suffix too (V4.1 does not close combined window+DAG orders).
    for (int x = 1; x <= n; ++x)
        for (auto &c: chains)
            for (int j = int(c.size())-2; j >= 0; --j)
                fee[x][c[j]] += fee[x][c[j+1]];
}

double temperature(double t, double offset) {
    if (!newBase) return edgeScale * 0.45 * exp(offset - 2.1*t);
    return edgeScale * 0.52 * exp(offset - 1.65*t - 3.8*max(0., t-0.89));
}
double points(const Route &s) {
    return 100.*s.quality / (qsum + 100000.*(n-1)) * exp(-s.cost/double(budget) - 2e-6*s.risk);
}
uint64_t hashRoute(const Route &s) {
    uint64_t h = 14695981039346656037ULL;
    for (int i=1;i<=n;++i) h = (h ^ s.a[i]) * 1099511628211ULL;
    return h;
}

struct Snapshot {
    double valid=0, fit=0, unblocked=0;
    void calc() {
        probe=true;
        auto save=seed;
        cur=best;
        refresh(1,n);
        for (int j=1;j<n;++j) {
            possible=within=0;
            pivot::sample(j,64,0.,-1);
            valid+=possible;
            fit+=within;
            unblocked+=within>0;
        }
        seed=save;
        probe=false;
        valid/=n-1; fit/=n-1; unblocked/=n-1;
    }
};

// Re-evaluate the same structural conditions *even for thermal rejections*,
// leaving the production rejection order and RNG stream untouched.
void checkSingle(int l, int j, int k, int r) {
    offered = true;
    auto &a = cur.a;
    int da=r-j, db=k-l, dm=(r-k)-(j-l);
    for (int i=l; i<=j; ++i) {
        if (i+da > hi[a[i]]) return;
        for (int y:succ[a[i]]) if (pos[y]>j && pos[y]<=r) return;
    }
    for (int i=k; i<=r; ++i) {
        if (i-db < lo[a[i]]) return;
        if (k>j+1)
            for (int y:pred[a[i]]) if (pos[y]>=l && pos[y]<k) return;
    }
    if (dm) for (int i=j+1; i<k; ++i)
        if (i+dm<lo[a[i]] || i+dm>hi[a[i]]) return;
    ll oa=sumLen[j]-sumLen[l-1], pa=sumPrice[j]-sumPrice[l-1];
    ll ob=sumLen[r]-sumLen[k-1], pb=sumPrice[r]-sumPrice[k-1];
    ll om=sumLen[k-1]-sumLen[j], pm=sumPrice[k-1]-sumPrice[j];
    observe(cur.cost + ob*(pa+pm) - pb*(oa+om) + om*pa - pm*oa <= budget);
}
struct Stats {
    ll cnt=0, none=0, blocked=0, hard=0, stay=0, mov=0, legal=0, affordable=0;
    void add(int delta, bool soft) {
        ++cnt;
        legal += possible;
        affordable += within;
        if (!offered) ++none;
        else if (!possible) ++blocked;
        else if (!soft && !within) ++hard;
        else if (!delta) ++stay;
        else { assert(delta==1); ++mov; }
    }
    void emit(string p) const {
        assert(cnt==none+blocked+hard+stay+mov);
        cout<<" "<<p<<"N="<<cnt<<" "<<p<<"Skip="<<none<<" "<<p<<"Block="<<blocked
            <<" "<<p<<"Hard="<<hard<<" "<<p<<"Stay="<<stay<<" "<<p<<"Mov="<<mov
            <<" "<<p<<"Legal="<<legal<<" "<<p<<"Fit="<<affordable;
    }
};
struct Run {
    Stats stats[3];
    int hardSteps=0, overSteps=0, hardOver=0, earlyMoved=0, lateMoved=0;
    uint64_t common=0, commonSeed=0;
    double atFirst=0, after=0, dptime=0, mid=0, tracked=0, dpGain=0, offMean=0, offFirst=0;
    double stage[3]{}, hardStart[3]{};
    void fixedRun(int units, double openness) {
        int batches = units * 48, b = 0;
        double finish = .69-.11*openness;
        int ends[] = {int(lround(batches*(.34-.06*openness)/finish)),
                      int(lround(batches*(.56-.09*openness)/finish)),batches};
        int freq = 3 + min(11, globalSearch::numArcs / (n*30));
        int samples = 0;
        double offset = 0;
        moved = 0;
        for (int ph=0;ph<3;++ph) {
            refresh(1,n);
            int begin=b;
            bool wasHard=false;
            for (;b<ends[ph];++b) {
                double progress=double(b-begin)/(ends[ph]-begin), t=double(b)/batches;
                double penalty = (progress>.86 || ph==2) ? -1 : 8+12*ph;
                if (!wasHard && penalty<0) {
                    wasHard = true;
                    hardStart[ph] = cur.cost/double(budget);
                }
                if (samples>=12288) {
                    double target=.055*exp(-4.4*t);
                    double step=clamp(.14*log(target/((moved+1.)/samples)), -.11, .11);
                    if (feedback) offset=clamp(offset*.965+step, -.60, .69);
                    if (!adjustments) offFirst=offset;
                    ++adjustments;
                    samples=moved=0;
                }
                samples+=256;
                offMean+=offset/batches;
                lastOffset=offset;
                double temp=temperature(t,offset);
                for (int i=0;i<256;++i) {
                    ++totalProps;
                    hardSteps += penalty<0;
                    overSteps += cur.cost>budget;
                    hardOver += penalty<0 && cur.cost>budget;
                    offered=true; possible=within=0;
                    int old=moved, type;
                    if (!rnd(freq)) {
                        type=0;
                        int j=1+rnd(n-1), v=rnd(12);
                        pivot::sample(j, v==0 ? 64 : v<5 ? 26 : 11, temp, penalty);
                    } else if (!rnd(12)) {
                        type=1;
                        globalSearch::relocate(temp,penalty);
                    } else {
                        type=2; offered=false;
                        propose(temp,penalty,false);
                    }
                    stats[type].add(moved-old,penalty>0);
                    if (moved!=old) {
                        ++totalMoved;
                        if (b<48) ++earlyMoved;
                        if (b>=batches-48) ++lateMoved;
                    }
                }
                if (b==47) {
                    common=hashRoute(cur); commonSeed=seed; atFirst=points(best);
                }
                if (b==batches/2-1) mid=points(best);
            }
            stage[ph]=points(best);
            if (ph<2) {
                double beginDP=elapsed();
                auto path=cur;
                bandDP(best,5,false);
                cur=path;
                dptime+=elapsed()-beginDP;
                dpGain+=points(best)-stage[ph];
            }
        }
        assert(totalMoved==stats[0].mov+stats[1].mov+stats[2].mov);
        after=points(best); tracked=points(cur);
    }
    void wallRun(double openness) {
        double start=elapsed(), span=timeLimit-start;
        assert(span>0);
        auto until=[&](double f) {return start+span*f;};
        double end=until(.69-.11*openness);
        double ends[]={until(.34-.06*openness),until(.56-.09*openness),end};
        for (int ph=0;ph<3;++ph) {
            pivot::run(ends[ph],ph,start,end);
            stage[ph]=points(best);
            if (ph<2) {
                auto path=cur;
                double beginDP=elapsed();
                bandDP(best,5,false);
                cur=path;
                dptime+=elapsed()-beginDP;
                dpGain+=points(best)-stage[ph];
            }
        }
        totalMoved+=moved;
        after=points(best); tracked=points(cur);
    }
    void emit() const {
        cout<<" early="<<earlyMoved<<" late="<<lateMoved<<" common="<<common<<" commonSeed="<<commonSeed
            <<" first="<<atFirst<<" mid="<<mid<<" p0="<<stage[0]<<" p1="<<stage[1]<<" p2="<<stage[2]
            <<" hard0="<<hardStart[0]<<" hard1="<<hardStart[1]<<" hard2="<<hardStart[2]
            <<" hardSteps="<<hardSteps<<" overSteps="<<overSteps<<" hardOver="<<hardOver
            <<" offMean="<<offMean<<" offFirst="<<offFirst
            <<" dp="<<dptime<<" dpGain="<<dpGain<<" sa="<<after<<" cur="<<tracked;
        stats[0].emit("pivot"); stats[1].emit("reloc"); stats[2].emit("single");
    }
};

struct Beam {
    Route solution;
    double forward=0, dur=0, ftime=0;
    ll fbound=0, rbound=0, over=0;
    int f=0, r=0, count=0;
    uint64_t hash=0;
    void get(double start, double span) {
        beamDone[0]=beamDone[1]=0; beamOver=beamHash=0;
        double begin=elapsed();
        chainPath::solve(false,76,start+.080*span);
        forward=points(best); ftime=elapsed()-begin;
        chainPath::solve(true,76,start+.160*span);
        dur=elapsed()-begin;
        f=beamDone[0]; r=beamDone[1]; count=int(chainPath::chains.size());
        solution=best;
        fbound=beamLower[0]; rbound=beamLower[1]; over=beamOver; hash=beamHash;
    }
};

int main(int argc, char** argv) {
    assert(argc==5);
    string arms=argv[1];
    int rep=atoi(argv[2]), units=atoi(argv[3]);
    if (!detailed) assert(arms.size()==1);
    readInput();
    timeLimit=detailed ? 10000. : atof(argv[4]);
    prepare();
    for (int mode=0;mode<5;++mode)
        for (bool rev:{false,true}) construct(rev,mode);
    // The factorial excludes feasibility fallback and all-fixed cases.
    assert(best.cost<=budget);
    bool locked=true;
    for (int x=1;x<=n;x++) if (lo[x]<hi[x]) locked=false;
    Route initial=best, low=cheapest;
    double start=elapsed(),span=timeLimit-start;
    if (!locked) globalSearch::priceArcs();
    double pricing=elapsed()-start;
    double density=double(globalSearch::numArcs)/n/(n-1);
    double openness=clamp((density-.40)/.54,0.,1.);
    Beam beams[2];
    cout<<setprecision(15);
    for (char c:arms) {
        int arm=c-'0';
        useChain=arm&4; newBase=arm&2; feedback=arm&1;
        best=initial; bestValue=best.value(); cheapest=low;
        Beam &a=beams[useChain];
        bool first=a.solution.cost==LLONG_MAX;
        if (first) {
            if (!locked) a.get(start,span);
            else a.solution=initial;
        }
        best=cur=a.solution; bestValue=best.value();
        seed=0x7fe32b81491a35d9ULL ^ (0x9e3779b97f4a7c15ULL*rep);
        uint64_t beginSeed=seed;
        totalMoved=totalProps=adjustments=moved=0;
        lastOffset=0;
        Snapshot bc, ec;
        if (detailed) bc.calc();
        double cpuBefore=cpuTime();
        double saStart=elapsed();
        Run path;
        if (!locked) {
            if (detailed) path.fixedRun(units,openness);
            else path.wallRun(openness);
        } else path.after=path.tracked=points(best);
        double saEnd=elapsed();
        double cpuAfter=cpuTime();
        if (!detailed && !locked) circuits::search(saStart+(timeLimit-saStart)*(.72+.13*openness));
        double circ=points(best), circEnd=elapsed();
        if (!detailed && !locked) relink::search(timeLimit);
        double end=elapsed(), cpu=cpuTime();
        if (detailed) ec.calc();
        Route check=best; check.measure();
        assert(check.cost==best.cost && check.quality==best.quality && check.risk==best.risk);
        cout<<"arm="<<arm<<" n="<<n<<" locked="<<locked<<" B="<<budget
            <<" seed="<<beginSeed<<" endSeed="<<seed
            <<" density="<<density<<" open="<<openness<<" scale="<<edgeScale
            <<" init="<<points(initial)<<" fw="<<a.forward<<" beam="<<points(a.solution)
            <<" bh="<<hashRoute(a.solution)<<" bc="<<a.solution.cost<<" bq="<<a.solution.quality
            <<" br="<<a.solution.risk<<" fbound="<<a.fbound<<" rbound="<<a.rbound
            <<" f="<<a.f<<" r="<<a.r<<" chainCount="<<a.count
            <<" beamOver="<<a.over<<" beamHash="<<a.hash<<" newBeam="<<first
            <<" input_s="<<start<<" price_s="<<pricing<<" beam_s="<<a.dur<<" fw_s="<<a.ftime
            <<" sa_s="<<saEnd-saStart<<" circuit_s="<<circEnd-saEnd<<" relink_s="<<end-circEnd
            <<" elapsed_s="<<end<<" cpu_s="<<cpu<<" props="<<totalProps
            <<" sa_cpu="<<cpuAfter-cpuBefore
            <<" cutLegal="<<bc.valid<<" cutFit="<<bc.fit<<" cutAny="<<bc.unblocked
            <<" endLegal="<<ec.valid<<" endFit="<<ec.fit<<" endAny="<<ec.unblocked
            <<" moved="<<totalMoved<<" updates="<<adjustments<<" lastOffset="<<lastOffset;
        path.emit();
        cout<<" circ="<<circ<<" points="<<points(best)<<" h="<<hashRoute(best)<<" cost="<<best.cost
            <<" risk="<<best.risk<<" quality="<<best.quality<<" perm=";
        for (int i=1;i<=n;++i) cout<<best.a[i]<<(i==n?'\n':',');
    }
}
