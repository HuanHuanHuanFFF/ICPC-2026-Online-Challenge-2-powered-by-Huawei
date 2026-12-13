// D13: thermally perturbed prefix lattices with free strands.
// No arguments, tuning data or auxiliary files are needed in release builds.
#include <algorithm>
#include <array>
#include <bit>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <numeric>
#include <vector>
using namespace std;
using i64 = long long;
using u32 = unsigned;
using u64 = unsigned long long;
constexpr int N = 512, M = 5010, K = 8;
constexpr double INF = 1e90;
using Order = array<int,N>;
using Clock = chrono::steady_clock;
Clock::time_point t0;
double elapsed() { return chrono::duration<double>(Clock::now()-t0).count(); }
// Production policy: early cost pressure, two-way bridge partitioning,
// alternating orbit and strip lattices, mobility and energy-tail scaling.
constexpr int POLICY=16|64|128|512|2048|4096|32768;
#ifdef D13_TEST
double seconds=4.60, heat=.94;
int flags=POLICY, trace=0;
#else
constexpr double seconds=4.60, heat=.94;
constexpr int flags=POLICY, trace=0;
#endif
u64 seed = 0x134e756cd01abc9ULL;
u32 rng() {
    seed ^= seed >> 12;
    seed ^= seed << 25;
    seed ^= seed >> 27;
    return u32((seed * 2685821657736338717ULL) >> 32);
}
int pick(int n) { return int((u64(rng())*n)>>32); }
double unit() { return rng() * 0x1p-32; }
double gumbel[16384];
struct Correction { float add; u32 threshold; } corr[4096];

struct Reader {
    char buf[65536];
    int at=0, len=0;
    int get() {
        if (at==len) {
            len=(int)fread(buf,1,sizeof buf,stdin);
            at=0;
            if (!len) return -1;
        }
        return buf[at++];
    }
    int start() {
        int c=get();
        while (c>=0 && c<=32) c=get();
        return c;
    }
    i64 integer() {
        int c=start();
        i64 x=0;
        while (c>='0' && c<='9') { x=x*10+c-'0'; c=get(); }
        return x;
    }
    double dec() {
        int c=start(), x=0, d=1;
        while (c>='0' && c<='9') { x=x*10+c-'0'; c=get(); }
        if (c=='.') {
            c=get();
            while (c>='0' && c<='9') { x=x*10+c-'0'; d*=10; c=get(); }
        }
        return double(x)/d;
    }
} in;
int n, m, o[N], p[N], lo[N], hi[N], deg[N];
struct Edge { int a,b; } edges[M];
vector<int> after[N], before[N];
i64 B, C0;
double Q, U;
bool impossible[N][N];
struct Reward { double s,r; } adj[N][N];
void readInput() {
    n=in.integer();
    i64 L=in.integer();
    B=in.integer();
    for (int i=0;i<n;i++) {
        Q+=in.dec();
        o[i]=in.integer(); p[i]=in.integer();
        C0+=L*p[i]+o[i]*in.integer();
    }
    U=Q+100*(n-1);
    for (int i=0;i<n;i++) for (int j=0;j<n;j++) adj[i][j].s=in.dec();
    for (int i=0;i<n;i++) for (int j=0;j<n;j++) adj[i][j].r=.002*in.dec();
    m=in.integer();
    for (int k=0;k<m;k++) {
        int a=in.integer()-1, b=in.integer()-1;
        edges[k]={a,b}; after[a].push_back(b); before[b].push_back(a); deg[b]++;
    }
    for (int i=0;i<n;i++) { lo[i]=in.integer()-1; hi[i]=in.integer()-1; }
    int topo[N], left[N], tail=0;
    for (int i=0;i<n;i++) if (!(left[i]=deg[i])) topo[tail++]=i;
    for (int i=0;i<n;i++) {
        int x=topo[i];
        for (int y:after[x]) {
            lo[y]=max(lo[y],lo[x]+1);
            if (!--left[y]) topo[tail++]=y;
        }
    }
    for (int i=n-1;i>=0;i--) {
        int x=topo[i];
        for (int y:after[x]) hi[x]=min(hi[x],hi[y]-1);
    }
    bitset<N> reach[N],longArc[N];
    for (int i=n-1;i>=0;i--) {
        int x=topo[i];
        for (int y:after[x]) {
            longArc[x]|=reach[y]; reach[x].set(y);
        }
        reach[x]|=longArc[x];
    }
    for (int i=0;i<n;i++) for (int j=0;j<n;j++)
        impossible[i][j]=i==j || reach[j][i] || longArc[i][j] || lo[i]+1>hi[j] || lo[j]>hi[i]+1;
}

struct Sol {
    Order a{};
    i64 c=0;
    double h=0, risk=0, f=-INF;
    void evaluate() {
        c=C0; h=Q; risk=0;
        int sum=0, last=n;
        for (int i=0;i<n;i++) {
            int x=a[i];
            c+=i64(sum)*p[x]; sum+=o[x];
            Reward r=adj[last][x]; h+=r.s; risk+=r.r;
            last=x;
        }
        f=log(max(h,1e-40))-risk-double(c)/B;
    }
    double score() const {
        return c>B ? 0 : 100*(U==0?1:h/U)*exp(-risk-double(c)/B);
    }
    void print(const char* label) const {
        fprintf(stderr,"%s=%.7f c=%.6f h=%.3f e=%.4f ",label,score(),double(c)/B,h/n,risk*500/n);
    }
} best, cheap;
bool legal=false;
void save(const Sol &s) {
    if (!cheap.c || s.c<cheap.c) cheap=s;
    if (s.c<=B && (!legal || s.f>best.f)) best=s, legal=true;
}
double rank0[N], sigma, meanGain;
double mobility, tailness;
void profile(const Sol &s) {
    int pos[N];
    for (int i=0;i<n;i++) pos[s.a[i]]=i;
    double spread=0, peaks=0;
    for (int i=0;i<n;i++) {
        int l=lo[i],r=hi[i];
        for (int z:before[i]) l=max(l,pos[z]+1);
        for (int z:after[i]) r=min(r,pos[z]-1);
        spread+=sqrt(r-l+1.);
        double best=-INF;
        for (int j=0;j<n;j++) if (i!=j)
            best=max(best,adj[i][j].s-(Q+86*(n-1))*adj[i][j].r);
        peaks+=best;
    }
    mobility=(spread/n)*(spread/n);
    tailness=(peaks/n-meanGain)/sigma;
}
void initialize() {
    double h=Q+86*(n-1), sum=0,sq=0;
    for (int i=0;i<n;i++) for (int j=0;j<n;j++) if (i!=j) {
        double w=adj[i][j].s-adj[i][j].r*h;
        sum+=w; sq+=w*w;
    }
    int cnt=max(1,n*(n-1));
    meanGain=sum/cnt;
    sigma=max(.001,sqrt(max(0.,sq/cnt-meanGain*meanGain)));
    for (int i=0;i<16384;i++) gumbel[i]=-log(-log((i+.5)/16384))-.57721566;
    for (int i=0;i<4096;i++) {
        double neg=exp(-(i+.5)/256);
        corr[i]={float(log1p(neg)),u32(0x1p32*neg/(1+neg))};
    }
    // Project processing times/prices onto the order cone, weighted by price.
    double y[M]={};
    for (int i=0;i<n;i++) rank0[i]=double(o[i])/p[i];
    for (int it=0;it<100;it++) {
        double err=0;
        for (int j=0;j<m;j++) {
            auto [a,b]=edges[j];
            double d=max(-y[j],(rank0[a]-rank0[b])/(1./p[a]+1./p[b]));
            y[j]+=d; rank0[a]-=d/p[a]; rank0[b]+=d/p[b];
            err=max(err,abs(d));
        }
        if (err<1e-5) break;
    }
}
Sol construct(double influence) {
    int left[N], cnt[N]={};
    Sol s;
    for (int i=0;i<n;i++) { left[i]=deg[i]; cnt[hi[i]]++; }
    int last=n;
    for (int t=0;t<n;t++) {
        // First tight deadline prefix among remaining jobs.
        int end=t, k=0;
        while (end<n-1 && (k+=cnt[end])<end-t+1) ++end;
        int z=-1;
        double low=INF;
        for (int i=0;i<n;i++) if (!left[i] && lo[i]<=t && hi[i]<=end) {
            double r=rank0[i]+.015*o[i]/p[i];
            auto e=adj[last][i];
            double v=log(.05+r)-influence*(e.s-e.r*(Q+85*n))/sigma;
            if (v<low) low=v,z=i;
        }
        s.a[t]=last=z; left[z]=-1; cnt[hi[z]]--;
        for (int v:after[z]) left[v]--;
    }
    s.evaluate(); save(s); return s;
}
void smallExact() {
    Sol s;
    int left[N];
    copy_n(deg,n,left);
    auto rec=[&](auto &&go,int t)->void {
        if (t==n) { s.evaluate(); save(s); return; }
        for (int i=0;i<n;i++) if (!left[i] && lo[i]<=t && t<=hi[i]) {
            s.a[t]=i; left[i]=-1;
            for (int z:after[i]) --left[z];
            go(go,t+1);
            for (int z:after[i]) ++left[z];
            left[i]=0;
        }
    };
    rec(rec,0);
}
void exactBudget() {
    int full=(1<<n)-1;
    vector<i64> dp(full+1,1LL<<60);
    vector<int> sum(full+1);
    vector<unsigned char> choose(full+1);
    u32 pred[21]={},window[21]={};
    for (int i=0;i<n;i++) {
        for (int z:before[i]) pred[i]|=1u<<z;
        for (int t=lo[i];t<=hi[i];t++) window[t]|=1u<<i;
    }
    dp[0]=C0;
    for (int mask=0;mask<full;mask++) if (dp[mask]<=B) {
        for (u32 todo=window[popcount((u32)mask)]&~mask;todo;todo&=todo-1) {
            int x=countr_zero(todo);
            if (pred[x]&~mask) continue;
            int dest=mask|(1<<x);
            i64 c=dp[mask]+i64(sum[mask])*p[x];
            if (c<dp[dest]) {
                dp[dest]=c; choose[dest]=x;
                sum[dest]=sum[mask]+o[x];
            }
        }
    }
    if (dp[full]<=B) {
        Sol s;
        for (int i=n-1;i>=0;i--) {
            int x=choose[full]; s.a[i]=x; full^=1<<x;
        }
        s.evaluate(); save(s);
    }
}
// Layer t of the ideal lattice: each chain has a permitted interval
// of consumed prefix lengths. Omit the widest coordinate because their
// sum is t. The omitted coordinate may change between layers.
struct CostSlice {
    int lower[N],upper[N],stride[N],pivot,length,begin;
} slices[N];
void chainBudget() {
    int inMatch[N],nxt[N],seen[N]={};
    fill_n(inMatch,n,-1); fill_n(nxt,n,-1);
    auto augment=[&](auto &&rec,int x,int stamp)->bool {
        for (int y:after[x]) if (seen[y]!=stamp) {
            seen[y]=stamp;
            if (inMatch[y]<0 || rec(rec,inMatch[y],stamp)) {
                inMatch[y]=x; nxt[x]=y; return true;
            }
        }
        return false;
    };
    for (int i=0;i<n;i++) augment(augment,i,i+1);
    int id[N], index[N], digits[N], chainCount=0;
    vector<int> chain[N],pref[N];
    for (int i=0;i<n;i++) if (inMatch[i]<0) {
        int k=chainCount++;
        pref[k].push_back(0);
        for (int x=i;x>=0;x=nxt[x]) {
            id[x]=k; index[x]=int(chain[k].size());
            chain[k].push_back(x);
            pref[k].push_back(pref[k].back()+o[x]);
        }
    }
    int total=0,maximum=0;
    for (int t=0;t<=n;t++) {
        auto &s=slices[t];
        int widest=0;
        for (int j=0;j<chainCount;j++) {
            int l=0,r=0;
            for (int u:chain[j]) {
                l+=hi[u]<t; r+=lo[u]<t;
            }
            s.lower[j]=l; s.upper[j]=r;
            if (r-l+1>widest) widest=r-l+1,s.pivot=j;
        }
        s.length=1;
        for (int j=0;j<chainCount;j++) {
            if (j==s.pivot) { s.stride[j]=0; continue; }
            s.stride[j]=s.length;
            s.length*=s.upper[j]-s.lower[j]+1;
            if (s.length>1800000) return;
        }
        maximum=max(maximum,s.length);
        s.begin=total;
        total+=s.length;
        if (total>24000000 || i64(total)*chainCount>165000000) return;
    }
    vector<i64> dp(maximum),row(maximum);
    vector<unsigned short> which(total);
    dp[0]=C0;
    for (int t=0;t<n;t++) {
        const auto &a=slices[t], &b=slices[t+1];
        fill_n(row.data(),b.length,1LL<<60);
        for (int z=0;z<a.length;z++) {
            if (!(z&4095) && elapsed()>seconds*.6) return;
            if (dp[z]>B) continue;
            int code=z,tot=0,base=0,forced=-1;
            digits[a.pivot]=t;
            for (int j=chainCount-1;j>=0;j--) if (j!=a.pivot) {
                int d=code/a.stride[j]; code-=d*a.stride[j];
                digits[j]=a.lower[j]+d; digits[a.pivot]-=digits[j];
            }
            if (digits[a.pivot]<a.lower[a.pivot] || digits[a.pivot]>a.upper[a.pivot]) continue;
            for (int j=0;j<chainCount;j++) {
                tot+=pref[j][digits[j]];
                base+=(digits[j]-b.lower[j])*b.stride[j];
                if (digits[j]<b.lower[j]) forced=forced<0?j:n;
            }
            if (forced==n) continue;
            for (int j=0;j<chainCount;j++) {
                if (forced!=-1 && j!=forced) continue;
                int q=digits[j];
                if (q>=b.upper[j]) continue;
                int u=chain[j][q];
                if (lo[u]>t || hi[u]<t) continue;
                bool ok=true;
                for (int y:before[u]) if (digits[id[y]]<=index[y]) { ok=false; break; }
                if (!ok) continue;
                int dest=base+b.stride[j];
                i64 cost=dp[z]+i64(tot)*p[u];
                if (cost<row[dest]) row[dest]=cost,which[b.begin+dest]=j;
            }
        }
        row.swap(dp);
    }
    if (dp[0]>B) return;
    Sol s;
    for (int j=0;j<chainCount;j++) digits[j]=int(chain[j].size());
    for (int t=n-1;t>=0;t--) {
        const auto &b=slices[t+1];
        int z=b.begin;
        for (int j=0;j<chainCount;j++) z+=(digits[j]-b.lower[j])*b.stride[j];
        int j=which[z];
        s.a[t]=chain[j][--digits[j]];
    }
    s.evaluate(); save(s);
}

// If the ideal lattice is too large, beam-prune by the exact accumulated
// loss relative to the Smith lower bound with isotonic processing times.
struct BudgetBeam {
    static constexpr int WIDTH=768, TAB=65536;
    struct Label {
        u64 mask[8],hash;
        double debt,loss;
        bool has(int x) const { return (mask[x>>6]>>(x&63))&1; }
    } a[WIDTH],b[WIDTH];
    struct Offer { u64 hash; double loss; int from,task; } offer[TAB];
    int stamps[TAB],entries[TAB],back[N][WIDTH];
    int rank[N];
    u64 code[N];
    void run(double deadline) {
        iota(rank,rank+n,0);
        sort(rank,rank+n,[](int x,int y){return rank0[x]<rank0[y];});
        double sum=0,base=C0;
        for (int j=0;j<n;j++) {
            int x=rank[j];
            base+=sum*p[x]; sum+=rank0[x]*p[x];
            code[x]=(u64(rng())<<32)|rng();
        }
        int num=1;
        Label *cur=a,*next=b;
        cur[0]={};
        int width=min(WIDTH,40+int(seconds*110));
        for (int t=0;t<n;t++) {
            int count=0;
            if (elapsed()>=deadline) return;
            for (int j=0;j<num;j++) {
                const auto &r=cur[j];
                int last=n-1;
                if (mobility<.8*n) {
                    int end[N]={};
                    for (int v=0;v<n;v++) if (!r.has(v)) ++end[hi[v]];
                    int k=0;
                    for (int v=t;v<n;v++) if ((k+=end[v])==v-t+1) {last=v; break;}
                }
                double so=0,sp=0;
                for (int k=0;k<n;k++) {
                    int x=rank[k];
                    if (r.has(x)) continue;
                    double loss=r.loss+p[x]*(r.debt+rank0[x]*sp-so);
                    so+=rank0[x]*p[x]; sp+=p[x];
                    if (lo[x]>t || hi[x]<t || hi[x]>last || loss+base>B+8) continue;
                    bool ok=true;
                    for (int v:before[x]) if (!r.has(v)) {ok=false;break;}
                    if (!ok) continue;
                    u64 h=r.hash^code[x];
                    int slot=h>>(64-16);
                    if (stamps[slot]==t+1 && offer[entries[slot]].hash==h) {
                        auto &c=offer[entries[slot]];
                        if (loss<c.loss) c.loss=loss,c.from=j,c.task=x;
                        continue;
                    }
                    stamps[slot]=t+1; entries[slot]=count;
                    offer[count++]={h,loss,j,x};
                    if (count==TAB) break;
                }
                if (count==TAB) break;
            }
            if (!count) return;
            num=min(count,width);
            if (count>num) nth_element(offer,offer+num,offer+count,
                    [](const Offer &x,const Offer &y){return x.loss<y.loss;});
            for (int z=0;z<num;z++) {
                auto [h,loss,from,x]=offer[z];
                auto &v=next[z]; v=cur[from];
                v.mask[x>>6]|=1ULL<<(x&63);
                v.hash=h; v.loss=loss;
                v.debt+=o[x]-rank0[x]*p[x];
                back[t][z]=from*N+x;
            }
            swap(cur,next);
        }
        Sol s;
        for (int t=n-1,z=0;t>=0;t--) {
            int c=back[t][z];
            s.a[t]=c%N; z=c/N;
        }
        s.evaluate(); save(s);
    }
} budgetBeam;

// A stochastic contraction of an incumbent path. All atom-internal terms
// are constant on this lattice. Positions are indexed from 0.
struct Atom {
    int start, len, first, last, l, r, O, P;
    int high;
    u32 pred, freePred;
    void requireBase(int x) {
        if (x>high) {
            pred=x-high>=32 ? 0 : pred>>(x-high);
            high=x;
        }
        if (high-x<32) pred|=0x80000000u>>(high-x);
    }
};
Atom tmp[N], A[N];
int block[N], selected[N];
double wgt[N][N];
double old[N];
int bridgeMode=0;
int cuts[N];
// Select a coarse path by tracing attractive "skip" arcs along the
// incumbent, so that every removed atom has a plausible replacement bond.
void bridges(const Sol &s,double cut,double bias) {
    int first=0,prev=-1,prev2=-1;
    double H=s.h;
    old[0]=old[n]=0;
    for (int i=1;i<n;i++) {
        auto e=adj[s.a[i-1]][s.a[i]];
        old[i]=(e.s-H*e.r)*.48;
    }
    double fuzz=sigma*(.17+.60*unit());
    int range=clamp(int(2.4/cut),3,n+3);
    double beta=(bridgeMode&2)? .75+.5*unit():0;
    while (first<n) {
        int end=min(n,first+range),take=first+1;
        double top=-INF;
        if (!first) take=1+pick(max(1,end/2));
        else for (int j=first+1;j<=end;j++) {
            double alt=0;
            if (j<n) {
                auto e=adj[s.a[first-1]][s.a[j]];
                alt=e.s-H*e.r-old[first]-old[j];
                if (prev>=0 && beta) {
                    auto h=adj[s.a[j-1]][s.a[prev]];
                    double v=h.s-H*h.r-old[j]-old[prev];
                    if (prev2>=0 && v<0) {
                        auto a=adj[s.a[j-1]][s.a[prev2]];
                        v=max(v,a.s-H*a.r-old[j]-old[prev2]-sigma*.5);
                    }
                    alt+=beta*v;
                }
            }
            alt+=fuzz*gumbel[rng()&16383];
            if (alt>top) top=alt,take=j;
        }
        if (bias>0 && unit()<bias*.15) take=first+1;
        prev2=prev; prev=first;
        cuts[first]=take;
        first=take;
    }
}
int contract(const Sol &s,int d,double cut,double bias) {
    int cnt=0;
    if (bridgeMode) bridges(s,cut,bias);
    for (int i=0,j;i<n;i=j) {
        Atom &a=tmp[cnt++];
        a={i,0,s.a[i],0,0,n,0,0,-1,0,0};
        for (j=i;j<n;) {
            int x=s.a[j];
            a.l=max(a.l,lo[x]-a.len);
            a.r=min(a.r,hi[x]-a.len);
            a.O+=o[x]; a.P+=p[x];
            a.last=x; ++a.len; ++j;
            if (bridgeMode) {
                if (j==cuts[i]) break;
                continue;
            }
            if (j==n || cut>=1) break;
            auto e=adj[x][s.a[j]];
            double gain=(e.s-e.r*s.h-meanGain)/sigma;
            if (unit()<cut*clamp(1+bias*(1.65-gain),.15,3.)) break;
        }
        selected[cnt-1]=0;
    }
    d=min(d,cnt-1);
    for (int k=0;k<d;) {
        int u=pick(cnt);
        if (!selected[u]) selected[u]=1,k++;
    }
    int f=cnt-d, b=0;
    for (int i=0;i<cnt;i++) {
        int j=selected[i]?f++:b++;
        A[j]=tmp[i];
        for (int k=A[j].start;k<A[j].start+A[j].len;k++) block[s.a[k]]=j;
    }
    for (int k=0;k<m;k++) {
        int x=block[edges[k].a], y=block[edges[k].b];
        if (x==y) continue;
        if (x<b) A[y].requireBase(x);
        else A[y].freePred|=1u<<(x-b);
    }
    return cnt;
}
// The oldest unselected base atom is i. Bits 0..w-2 indicate i+1..i+w-1
// already selected. The rest of the mask represents free, long-range atoms.
struct Step { int t,delta; };
struct Rule { Step step[K]; int count; };
struct Grid {
    Rule rule[1<<(K-1)];
    bool done=false;
    void prepare(int w,int d) {
        if (done) return;
        done=true;
        int low=(1<<(w-1))-1, stride=1<<(w-1+d);
        for (int s=0;s<stride;s++) {
            Rule &r=rule[s];
            int skip=1+countr_one((u32)(s&low));
            int target=stride*skip+(s&~low)+((s&low)>>skip);
            r.step[r.count++]={0,target-s};
            for (int t=1;t<w+d;t++) if (!((s>>(t-1))&1))
                r.step[r.count++]={t,1<<(t-1)};
        }
    }
} grids[K+1][K];
struct Entry { double val; int prev, atom; };
struct Node { int count,pos,O; };
constexpr int MAXNODE=N<<(K-1);
Entry paths[MAXNODE*K];
Node nodes[MAXNODE];
double pressure=1;

// Sum-product in logarithms, with online conditional sampling of the
// backpointer. At zero temperature this becomes ordinary max-product.
template<bool gibbs> inline void append(double &val,int &arg,double x,int j,double temp,double mult) {
    if constexpr (gibbs) {
        double dist=abs(x-val)*mult;
        if (dist<4096) {
            auto z=corr[int(dist)];
            if ((x>val)!=(rng()<z.threshold)) arg=j;
            val=max(val,x)+temp*z.add;
            return;
        }
    }
    if (x>val) val=x,arg=j;
}
template<bool gibbs>
void lattice(const Sol &s,Sol &out,int w,int d,double cut,double bias,double temp,double adjScale) {
    int cnt=contract(s,d,cut,bias);
    d=min(d,cnt-1);
    int b=cnt-d;
    w=min(w,b);
    Grid &g=grids[w][d];
    g.prepare(w,d);
    int stride=1<<(w-1+d);
    auto reward=[&](int x,int y) {
        auto e=adj[A[x].last][A[y].first];
        wgt[x][y]=adjScale*(e.s-e.r*s.h)+(gibbs?0:temp*gumbel[rng()&16383]);
    };
    for (int j=0;j<cnt;j++) {
        int l=j>=b?0:max(0,j-2*w+1);
        for (int i=l;i<j;i++) reward(i,j), reward(j,i);
        wgt[cnt][j]=0;
    }
    double rate=pressure*max(s.h,1.)/B, mult=256/max(1e-10,temp);
    memset(nodes,0,(b+1)*stride*sizeof(Node));
    paths[0]={0,-1,cnt};
    nodes[0]={1,0,0};
    for (int i=0;i<=b;i++) {
        for (int mask=0;mask<stride;mask++) {
            int z=i*stride+mask;
            auto [num,pos,O]=nodes[z];
            if (!num || (i<b && pos>A[i].r)) continue;
            auto freeSet=(u32)(mask>>(w-1));
            Rule &r=g.rule[mask];
            const Entry *inrow=&paths[z*K];
            for (int a=0;a<r.count;a++) {
                auto [t,delta]=r.step[a];
                int v;
                if (t<w) {
                    if (i+t>=b) continue;
                    v=i+t;
                } else v=b+t-w;
                const Atom &u=A[v];
                if (pos<u.l || pos>u.r || (u.freePred&~freeSet)) continue;
                int dist=u.high-i;
                if (dist>=0 && (dist>=w || ((u.pred>>(31-dist))&~u32(mask*2)))) continue;
                double val=inrow[0].val+wgt[inrow[0].atom][v];
                int arg=0;
                for (int j=1;j<num;j++) {
                    double x=inrow[j].val+wgt[inrow[j].atom][v];
                    append<gibbs>(val,arg,x,j,temp,mult);
                }
                int next=z+delta;
                Node &dst=nodes[next];
                dst.O=O+u.O; dst.pos=pos+u.len;
                paths[next*K+dst.count++]={val-rate*O*u.P,z*K+arg,v};
            }
        }
    }
    int end=b*stride+((1<<d)-1)*(1<<(w-1)), ptr=end*K;
    double val=paths[ptr].val;
    for (int j=1;j<nodes[end].count;j++) {
        append<gibbs>(val,ptr,paths[end*K+j].val,end*K+j,temp,mult);
    }
    int pos=n;
    while (ptr!=0) {
        Entry &e=paths[ptr];
        const Atom &a=A[e.atom];
        pos-=a.len;
        memcpy(&out.a[pos],&s.a[a.start],sizeof(int)*a.len);
        ptr=e.prev;
    }
    out.evaluate();
}

// A second lattice works with open edge defects. A transition on it is a
// complete reconnecting assignment orbit. Prefix DP packs compatible orbits.
struct Orbits {
    static constexpr int L=64, D=11;
    struct Range { int l,r; u64 needs; } range[L][L];
    struct Route { double gain; int count; unsigned char a[D],b[D]; } path[L][L];
    int cut[L], O[L], P[L], where[N], next[L];
    u64 can[L], rev[L], strong[L];
    double d[L][L], rate, tol, sumSlack;
    int len,maxLen,fuel,root;
    i64 evaluated=0, admitted=0, selected=0, selectedDeep=0;
    struct Fragment { u64 set; double gain; unsigned char order[4]; };
    Fragment parts[3][192];
    int size[3], seenParts[3];
    i64 joint=0;
    void record(u64 set,int k,double gain) {
        if (countr_zero(set)!=root) return;
        int type=k-2, id=seenParts[type]++;
        if (id>=192) {
            id=pick(id+1);
            if (id>=192) return;
        } else size[type]++;
        Fragment &f=parts[type][id];
        f.gain=gain; f.set=set;
        for (int i=0,j=root;i<k;i++,j=next[j]) f.order[i]=j;
    }
    void apply(const Fragment &f,int k) {
        for (int i=1;i<k;i++) next[f.order[i-1]]=f.order[i];
        next[f.order[k-1]]=f.order[0];
    }
    static inline u64 bit(int i) { return 1ULL<<i; }
    static inline u64 lowbits(int i) { return bit(i)-1; }
    void offer(u64 set,int k,double gain) {
        ++evaluated;
        int left=countr_zero(set), right=63-countl_zero(set);
        int pos=cut[left], z=left, sum=O[left];
        i64 diff=0;
        u64 done=0;
        unsigned char a[D],b[D];
        for (int i=0;i<k-1;i++) {
            int x=next[z];
            if (x==right) return;
            int y=countr_zero(set&~lowbits(x+1));
            Range t=range[x][y];
            int shift=pos-cut[x];
            if (shift<t.l || shift>t.r || (t.needs&~done)) return;
            a[i]=x; b[i]=y;
            done|=lowbits(y)-lowbits(x);
            diff+=i64(sum-O[x])*(P[y]-P[x]);
            sum+=O[y]-O[x]; pos+=cut[y]-cut[x];
            z=y;
        }
        gain-=rate*diff;
        auto &v=path[left][right];
        if (gain>v.gain+1e-9) {
            ++admitted;
            v.gain=gain; v.count=k-1;
            memcpy(v.a,a,k-1); memcpy(v.b,b,k-1);
        }
    }
    void visit(u64 set,int last,int k,double partial) {
        u64 more=can[last]&~set;
        if (!(k&1) || ((flags&131072) && k<=3)) {
            u64 finish=more&rev[root];
            while (finish) {
                int x=countr_zero(finish);
                finish&=finish-1;
                double gain=partial+d[last][x]+d[x][root];
                if (gain<-sumSlack) continue;
                next[last]=x; next[x]=root;
                if ((flags&131072) && k<=3) record(set|bit(x),k+1,gain);
                if (!(k&1)) offer(set|bit(x),k+1,gain);
            }
            if (k+1>=maxLen) return;
        }
        while (more && fuel>0) {
            u64 hot=more&strong[last];
            int x=countr_zero(hot?hot:more);
            more^=bit(x);
            double gain=partial+d[last][x];
            if (gain<-tol) continue;
            next[last]=x; --fuel;
            visit(set|bit(x),x,k+1,gain);
        }
    }
    void islands(const Sol &s) {
        int pieces=2+pick(4), size=L/pieces;
        len=0;
        int hub=pick(n-1)+1;
        for (int piece=0;piece<pieces;piece++) {
            if (piece) {
                int chosen=hub;
                double best=-INF;
                int radius=min(n-1,32+int(mobility));
                int low=max(1,hub-radius),high=min(n-1,hub+radius);
                for (int q=0;q<36;q++) {
                    int j=low+pick(high-low+1);
                    if (abs(j-hub)<size) continue;
                    int a=s.a[hub-1],b=s.a[j],c=s.a[j-1],d=s.a[hub];
                    auto e=adj[a][b], f=adj[c][d];
                    if (impossible[a][b] && impossible[c][d]) continue;
                    double score=max(e.s-e.r*s.h,f.s-f.r*s.h);
                    if (score>best) best=score,chosen=j;
                }
                hub=chosen;
            }
            int first=clamp(hub-pick(size),0,n+1-size);
            for (int i=0;i<size;i++) cut[len++]=first+i;
        }
        sort(cut,cut+len);
        len=unique(cut,cut+len)-cut;
    }
    // An open walk and a disconnected loop need not separately be
    // feasible: overlaying a second defect can repair the connectivity.
    void overlay(int a,int b) {
        int na=size[a-2],nb=size[b-2];
        if (!na || !nb) return;
        int tries=min(nb,max(7,1600/na));
        for (int i=0;i<na;i++) {
            auto &u=parts[a-2][i];
            u64 side=a==2?lowbits(u.order[1])-lowbits(u.order[0]):0;
            apply(u,a);
            int j=pick(nb);
            for (int t=0;t<tries;t++) {
                if (++j==nb) j=0;
                if (a==b && j>=i && tries==nb) continue;
                auto &v=parts[b-2][j];
                if ((u.set&v.set) || u.gain+v.gain<-sumSlack*.65) continue;
                if (side && (!(v.set&side)||!(v.set&~side))) continue;
                apply(v,b);
                i64 was=admitted;
                offer(u.set|v.set,a+b,u.gain+v.gain);
                joint+=admitted-was;
            }
        }
    }
    void build(const Sol &s,int span,double temp) {
        int l=pick(n+1-span), r=l+span;
        len=min(L,span+1);
        cut[0]=l;
        for (int i=1;i<len;i++) {
            int slack=(r-cut[i-1])-(len-i);
            cut[i]=cut[i-1]+1+pick(1+min(slack,3*slack/(len-i)));
        }
        cut[len-1]=r;
        if ((flags&2097152) && n>77 && mobility>55 && pick(5)<3) islands(s);
        memset(where,0xff,sizeof where);
        O[0]=P[0]=0;
        for (int i=0;i<len-1;i++) {
            O[i+1]=O[i]; P[i+1]=P[i];
            Range t={-n,n,0};
            for (int j=cut[i];j<cut[i+1];j++) {
                int x=s.a[j];
                t.l=max(t.l,lo[x]-j); t.r=min(t.r,hi[x]-j);
                O[i+1]+=o[x]; P[i+1]+=p[x];
                for (int v:before[x]) if (where[v]>=0) t.needs|=bit(where[v]);
                where[x]=i;
            }
            range[i][i+1]={t.l,t.r,t.needs&lowbits(i)};
        }
        for (int i=0;i<len-1;i++) {
            auto t=range[i][i+1];
            path[i][i+1].gain=0;
            for (int j=i+2;j<len;j++) {
                auto u=range[j-1][j];
                t.l=max(t.l,u.l); t.r=min(t.r,u.r);
                t.needs|=u.needs&lowbits(i);
                range[i][j]=t;
                path[i][j].gain=0;
            }
        }
        int a[L],b[L];
        double pay[L], H=s.h;
        for (int i=0;i<len;i++) {
            a[i]=cut[i]?s.a[cut[i]-1]:n;
            b[i]=cut[i]<n?s.a[cut[i]]:n;
            auto e=adj[a[i]][b[i]];
            pay[i]=.5*(e.s-H*e.r);
            can[i]=rev[i]=strong[i]=0;
        }
        double edgeLimit=sigma*(.24+.7*unit());
        tol=sigma*(.06+.45*unit());
        sumSlack=sigma*(.14+.7*unit());
        rate=pressure*max(H,1.)/B;
        for (int i=0;i<len;i++) for (int j=0;j<len;j++) if (i!=j) {
            if ((flags&4194304) && impossible[a[i]][b[j]]) continue;
            auto e=adj[a[i]][b[j]];
            double gain=e.s-H*e.r-pay[i]-pay[j]+temp*gumbel[rng()&16383];
            d[i][j]=gain;
            if (gain>=-edgeLimit) can[i]|=bit(j),rev[j]|=bit(i);
            if ((flags&4194304) && gain>=-.1*sigma) strong[i]|=bit(j);
        }
    }
    void step(const Sol &s,Sol &out,double temp) {
        int span=pick(100)<75 ? 22+pick(42) : 64+pick(min(n,180));
        if (flags&131072) {
            fill(size,size+3,0); fill(seenParts,seenParts+3,0);
            if (mobility<75 && pick(4)) span=11+pick(28);
        }
        build(s,min(span,n),temp);
        int start=pick(len);
        maxLen=5+2*pick(3);
        int totalFuel=len*(18+pick(80));
        if (flags&4194304) {
            for (int i=0;i+2<len;i++) {
                for (u64 first=can[i]&~lowbits(i+1);first;first&=first-1) {
                    int j=countr_zero(first);
                    if (j+1>=len) break;
                    u64 end=can[j]&rev[i]&~lowbits(j+1);
                    while (end) {
                        int k=countr_zero(end); end&=end-1;
                        double value=d[i][j]+d[j][k]+d[k][i];
                        if (value<-sumSlack) continue;
                        next[i]=j; next[j]=k; next[k]=i;
                        offer(bit(i)|bit(j)|bit(k),3,value);
                    }
                }
            }
        }
        for (int i=0;i<len;i++) {
            root=(start+i)%len;
            fuel=totalFuel/len;
            visit(bit(root),root,1,0.);
        }
        if (flags&131072) {
            overlay(2,2);
            overlay(2,4);
            overlay(3,3);
            if (pick(4)==0) overlay(4,4);
        }
        int from[L+1];
        double dp[L+1]={};
        for (int j=0;j<len;j++) {
            dp[j+1]=dp[j]; from[j+1]=-1;
            for (int i=0;i<j;i++) {
                double val=dp[i]+path[i][j].gain;
                if (val>dp[j+1]) dp[j+1]=val,from[j+1]=i;
            }
        }
        out=s;
        if (!dp[len]) return;
        for (int z=len;z>0;) {
            int j=z-1,i=from[z];
            if (i<0) { z=j; continue; }
            auto &v=path[i][j];
            ++selected; selectedDeep+=(v.count>=4);
            int pos=cut[i];
            for (int h=0;h<v.count;h++) {
                int l=cut[v.a[h]],r=cut[v.b[h]];
                memcpy(&out.a[pos],&s.a[l],sizeof(int)*(r-l));
                pos+=r-l;
            }
            z=i;
        }
        out.evaluate();
    }
} orbit;

// Anchor-priced lattice: allow an arbitrary subset in a strip to be the
// next prefix. Keep a small beam per consumed cardinality. The reference
// path gives a zero-value completion; all pair terms telescope exactly.
struct Ribbon {
    static constexpr int L=62, W=256, H=32768;
    struct Beam { u64 rem; double v; int last,prev; };
    Beam layer[L+1][W+1];
    struct Pending { double key; int at; } pending[W*L];
    Beam buffer[W*L];
    int mark[H], key[H], generation=0;
    u64 pred[L], due[L], ready[L];
    int id[N], op[L], pp[L];
    double w[L+1][L+1];
    i64 calls=0, changed=0;
    static u64 bit(int i) { return 1ULL<<i; }
    void step(const Sol &s,Sol &out,double temp) {
        ++calls;
        int len=min(n,17+pick(46)), pivot=pick(n-len+1);
        int width=32<<pick(3);
        bool lite=flags&4096;
        if (lite) {
            len=min(n,15+pick(31)); pivot=pick(n-len+1);
            width=16<<pick(3);
        }
        fill(id,id+n,-1);
        fill(due,due+len,0);
        fill(ready,ready+len,0);
        int tail=pivot?s.a[pivot-1]:n;
        int following=pivot+len<n?s.a[pivot+len]:n;
        int x[L+1], y[L+1]; double pay[L+1];
        x[0]=tail; y[len]=following;
        int maxDue=-1;
        for (int i=0;i<len;i++) {
            int u=s.a[pivot+i]; id[u]=i;
            x[i+1]=y[i]=u;
            pred[i]=0;
            for (int z:before[u]) if (id[z]>=0) pred[i]|=bit(id[z]);
            op[i]=o[u]; pp[i]=p[u];
            int r=min(len-1,hi[u]-pivot);
            if (r<len-1) maxDue=max(maxDue,r);
            due[r]|=bit(i);
            ready[max(0,lo[u]-pivot)]|=bit(i);
        }
        for (int i=1;i<len;i++) {
            ready[i]|=ready[i-1]; due[i]|=due[i-1];
        }
        for (int i=0;i<=len;i++) {
            for (int j=0;j<=len;j++) {
                Reward e=adj[x[i]][y[j]];
                w[i][j]=e.s-s.h*e.r+temp*gumbel[rng()&16383];
            }
            pay[i]=.5*w[i][i];
        }
        double bound=lite ? sigma*(.5+unit()*.85) : INF;
        u64 edges[L+1]={};
        for (int i=0;i<=len;i++) for (int j=0;j<=len;j++) {
            w[i][j]-=pay[i]+pay[j];
            if (w[i][j]>=-bound) edges[i]|=bit(j);
        }
        layer[0][0]={bit(len)-1,0.,0,-1};
        int num=1;
        double price=pressure*max(1.,s.h)/B;
        double top=0;
        int best=-1,ending=0;
        for (int t=0;t<len;t++) {
            int cnt=0;
            if (++generation>1000000000) memset(mark,0,sizeof mark),generation=1;
            for (int z=0;z<num;z++) {
                const Beam &u=layer[t][z];
                u64 avail=u.rem&ready[t]&edges[u.last];
                for (int j=t;j<=maxDue;j++) if (popcount(u.rem&due[j])==j-t+1) {
                    avail&=due[j]; break;
                }
                int sumO=0,sumP=0;
                double *row=w[u.last];
                for (u64 r=u.rem;r&&avail;r&=r-1) {
                    int j=countr_zero(r);
                    int a=sumO, q=sumP;
                    sumO+=op[j]; sumP+=pp[j];
                    if (!(avail&bit(j)) || (pred[j]&u.rem)) continue;
                    avail^=bit(j);
                    u64 rem=u.rem^bit(j);
                    double delta=price*(i64(op[j])*q-i64(pp[j])*a);
                    double v=u.v+row[j]-delta;
                    if (v<-bound) continue;
                    if (rem==(bit(len)-bit(t+1)) && v+w[j+1][t+1]>top+1e-9) {
                        top=v+w[j+1][t+1];
                        best=z; ending=t;
                        layer[t+1][W]={rem,v,j+1,z};
                    }
                    if (t==len-1) continue;
                    u64 mix=rem^(0x9e3779b97f4a7c15ULL*(j+1));
                    int b=(mix*0xbf58476d1ce4e5b9ULL)>>(64-15);
                    if (mark[b]==generation) {
                        auto &pr=buffer[key[b]];
                        if (pr.rem==rem && pr.last==j+1) {
                            if (v>pr.v) pr.v=v,pr.prev=z;
                            continue;
                        }
                    }
                    key[b]=cnt; mark[b]=generation;
                    buffer[cnt++]={rem,v,j+1,z};
                }
            }
            if (!cnt) break;
            for (int z=0;z<cnt;z++) pending[z]={buffer[z].v,z};
            num=min(cnt,width);
            if (num<cnt) nth_element(pending,pending+num,pending+cnt,
                        [](const Pending &a,const Pending &b) { return a.key>b.key; });
            for (int z=0;z<num;z++) layer[t+1][z]=buffer[pending[z].at];
        }
        out=s;
        if (best<0) return;
        int ptr=W;
        for (int t=ending;t>=0;t--) {
            auto &u=layer[t+1][ptr];
            out.a[pivot+t]=y[u.last-1];
            ptr=u.prev;
        }
        out.evaluate();
        ++changed;
    }
} ribbon;

// Meeting of two sampled trajectories. The intersection of their orders
// is a 2-dimensional poset containing every hard precedence arc. Its
// minimal elements are precisely the record lows in the second ranking.
struct Meeting {
    static constexpr int W=56;
    struct State {
        u64 rem[8],hash;
        int qmin,last;
        double val;
        bool has(int i) const { return (rem[i>>6]>>(i&63))&1; }
        void remove(int i) { rem[i>>6]^=1ULL<<(i&63); }
    } a[W],b[W];
    struct Child { double val; u64 hash; int prev,pick; } offers[W*N];
    int seen[16384],index[16384],stamp=0;
    int bp[N][W], id[N][W], pr[N], qr[N], other[N];
    u64 random[N],urgent[N][8];
    double out0[N],in0[N];
    int count=0,wins=0;
    void setup() {
        for (int i=0;i<n;i++) random[i]=(u64(rng())<<32)|rng();
    }
    bool meet(const Sol &u,const Sol &v,Sol &out,double temp,int width) {
        ++count;
        double H=u.h, price=pressure*max(1.,H)/B;
        memset(urgent,0,sizeof urgent);
        for (int i=0;i<n;i++) {
            pr[u.a[i]]=qr[v.a[i]]=i;
            urgent[hi[u.a[i]]][i>>6]|=1ULL<<(i&63);
        }
        for (int i=0;i<=n;i++) {
            int x=i?u.a[i-1]:n, y=i<n?u.a[i]:n;
            auto e=adj[x][y];
            out0[x]=in0[y]=(e.s-H*e.r)*.5;
            if (i<n) other[i]=pr[v.a[i]];
        }
        State *src=a,*dst=b;
        src[0]={};
        memset(src[0].rem,255,sizeof src[0].rem);
        src[0].last=n;
        int num=1;
        double bestValue=.00000001;
        int end=-1,parent=-1,last=-1;
        for (int t=0;t<n;t++) {
            int cnt=0;
            if (++stamp>=1000000000) memset(seen,0,sizeof seen),stamp=1;
            for (int z=0;z<num;z++) {
                const auto &r=src[z];
                int forced=-1;
                for (int i=0;i<8;i++) if (u64 mask=r.rem[i]&urgent[t][i]) {
                    if (forced!=-1 || (mask&(mask-1))) { forced=n; break; }
                    forced=64*i+countr_zero(mask);
                }
                if (forced==n) continue;
                int limit=other[r.qmin], rank=n;
                int sumO=0,sumP=0;
                for (int word=0;word<=(limit>>6);word++) {
                    for (u64 mask=r.rem[word];mask;mask&=mask-1) {
                        int i=word*64+countr_zero(mask);
                        if (i>limit) break;
                        int x=u.a[i],so=sumO,sp=sumP;
                        sumO+=o[x]; sumP+=p[x];
                        if (qr[x]>=rank) continue;
                        rank=qr[x];
                        if (lo[x]>t || hi[x]<t || (forced!=-1 && forced!=i)) continue;
                        auto e=adj[r.last][x];
                        double value=r.val+e.s-H*e.r-out0[r.last]-in0[x]
                           -price*(i64(o[x])*sp-i64(p[x])*so)+temp*gumbel[rng()&16383];
                        if (t==n-1) {
                            value-=out0[x]+in0[n];
                            if (value>bestValue) {
                                bestValue=value;
                                end=t; parent=z; last=x;
                            }
                            continue;
                        }
                        u64 key=r.hash+random[i]*0xbf58476d1ce4e5b9ULL;
                        int slot=key>>50;
                        if (seen[slot]==stamp && offers[index[slot]].hash==key && offers[index[slot]].pick==i) {
                            auto &c=offers[index[slot]];
                            if (value>c.val) c.val=value,c.prev=z;
                        } else {
                            offers[cnt]={value,key,z,i};
                            index[slot]=cnt++; seen[slot]=stamp;
                        }
                    }
                }
            }
            if (!cnt) break;
            num=min(cnt,width);
            if (num<cnt) nth_element(offers,offers+num,offers+cnt,
                [](const Child &x,const Child &y){return x.val>y.val;});
            for (int z=0;z<num;z++) {
                auto c=offers[z];
                auto &r=dst[z]; r=src[c.prev];
                r.remove(c.pick); r.hash^=random[c.pick];
                r.val=c.val; r.last=u.a[c.pick];
                while (r.qmin+1<n && !r.has(other[r.qmin])) ++r.qmin;
                bp[t][z]=c.prev; id[t][z]=r.last;
            }
            swap(src,dst);
        }
        if (end<0) return false;
        out.a[end]=last;
        for (int t=end-1;t>=0;t--) {
            out.a[t]=id[t][parent]; parent=bp[t][parent];
        }
        out.evaluate();
        if (out.f>max(u.f,v.f)) ++wins;
        return true;
    }
} meeting;

// Price excursions away from the reference prefix directly in time
// order. Admissible exits return to a completely covered prefix. The
// continuation values then pack multiple excursions without overlap.
struct Corridor {
    static constexpr int L=62;
    double d[L+1][L+1], value[L+2], fee, debt;
    int start,len,fuel, jump[L+2],loc[N],pp[L+1],op[L+1],sumP[L+1],sumO[L+1];
    u64 pred[L], ready[L], urgent[L], can[L+1];
    unsigned char work[L+1], chosen[L][L+1];
    struct Mark { u64 hash; double val; } table[4096];
    u64 salt;
    i64 steps=0, moves=0, priced=0, exits=0;
    static u64 bit(int i) { return 1ULL<<i; }
    static u64 low(int i) { return bit(i)-1; }
    double extra(int j,u64 missing) const {
        if (!(missing&low(j))) return 0.;
        int a=sumO[j], b=sumP[j];
        u64 occupied=~missing&low(j)&~low(start);
        if (occupied) {
            if ((occupied&(occupied-1)) && (missing&low(j))<occupied) {
                a=b=0;
                for (u64 r=missing&low(j);r;r&=r-1) {
                    int t=countr_zero(r);
                    a+=op[t]; b+=pp[t];
                }
                return fee*(i64(op[j])*b-i64(pp[j])*a);
            }
            do {
                int t=countr_zero(occupied);
                a-=op[t]; b-=pp[t]; occupied&=occupied-1;
            } while (occupied);
        }
        a-=sumO[start]; b-=sumP[start];
        return fee*(i64(op[j])*b-i64(pp[j])*a);
    }
    void tracePath(int t,int from,u64 rem,double credit) {
        --fuel; ++priced;
        if (rem==low(len)-low(t) && start!=t) {
            ++exits;
            double net=credit+d[from][t]+value[t+1];
            if (net>value[start]+1e-8) {
                value[start]=net; jump[start]=t+1;
                memcpy(chosen[start]+start,work+start,t-start);
            }
            if (t==len || from==t) return;
        }
        u64 now=rem&ready[t]&can[from];
        if (t==start) now&=~bit(t);
        if (u64 forced=rem&urgent[t]) {
            if (forced&(forced-1)) return;
            now&=forced;
        }
        if (!now) return;
        if (t>start+2) {
            u64 h=salt+rem+(u64(from)*0xbf58476d1ce4e5b9ULL);
            auto &cell=table[(h*0x94d049bb133111ebULL)>>52];
            if (cell.hash==h && credit<cell.val-1e-7) return;
            cell.hash=h; cell.val=credit;
        }
        while (now && fuel>0) {
            int j=countr_zero(now);
            now&=now-1;
            if (rem&pred[j]) continue;
            double net=credit+d[from][j]-extra(j,rem);
            if (net<-debt) continue;
            work[t]=j;
            tracePath(t+1,j+1,rem^bit(j),net);
        }
    }
    void step(const Sol &s,Sol &out,double temp) {
        ++steps;
        len=min(n,17+pick(46));
        int left=pick(n-len+1);
        int x[L+1], y[L+1];
        x[0]=left?s.a[left-1]:n;
        y[len]=left+len==n?n:s.a[left+len];
        fill_n(loc,n,-1);
        fill_n(ready,len,0);
        fill_n(urgent,len,0);
        for (int i=0;i<len;i++) {
            int u=s.a[left+i];
            loc[u]=i;
            x[i+1]=y[i]=u; op[i]=o[u]; pp[i]=p[u];
            sumO[i+1]=sumO[i]+op[i];
            sumP[i+1]=sumP[i]+pp[i];
            pred[i]=0;
            for (int v:before[u]) if (loc[v]>=0) pred[i]|=bit(loc[v]);
            ready[max(0,lo[u]-left)]|=bit(i);
            urgent[min(len-1,hi[u]-left)]|=bit(i);
        }
        for (int i=1;i<len;i++) ready[i]|=ready[i-1];
        double pay[L+1],pot[L+1]={},outMax[L+1],inMax[L+1];
        double edgeBand=sigma*(.3+.95*unit());
        debt=sigma*(.25+.95*unit());
        fee=pressure*max(1.,s.h)/B;
        for (int i=0;i<=len;i++) {
            for (int j=0;j<=len;j++) {
                auto e=adj[x[i]][y[j]];
                d[i][j]=e.s-s.h*e.r+temp*gumbel[rng()&16383];
            }
            pay[i]=.5*d[i][i];
        }
        if (pick(4)) {
            fill_n(outMax,len+1,-INF);
            fill_n(inMax,len+1,-INF);
            for (int i=0;i<=len;i++) for (int j=0;j<=len;j++) if (i!=j && i!=j+1) {
                double val=d[i][j]-pay[i]-pay[j];
                outMax[i]=max(outMax[i],val); inMax[j]=max(inMax[j],val);
            }
            for (int i=0;i<=len;i++) pot[i]=.37*(inMax[i]-outMax[i]);
        }
        for (int i=0;i<=len;i++) {
            can[i]=0;
            for (int j=0;j<=len;j++) {
                d[i][j]+=pot[i]-pot[j]-pay[i]-pay[j];
                if (d[i][j]>=-edgeBand) can[i]|=bit(j);
            }
        }
        salt=(u64(rng())<<32)|rng();
        int tries=22+pick(108);
        value[len]=value[len+1]=0.;
        for (start=len-1;start>=0;start--) {
            value[start]=value[start+1]; jump[start]=start+1;
            fuel=tries;
            tracePath(start,start,low(len)-low(start),0.);
        }
        out=s;
        if (value[0]<=0) return;
        for (int i=0;i<len;i=jump[i]) {
            if (jump[i]==i+1) continue;
            ++moves;
            for (int j=i;j<jump[i]-1;j++)
                out.a[left+j]=s.a[left+chosen[i][j]];
        }
        out.evaluate();
    }
} corridor;

void run() {
    initialize();
    if (n<=9) { smallExact(); return; }
    Sol cur=construct(0), nxt;
    if (!legal && n<=21) exactBudget();
    if (!legal && !(flags&1048576)) {
        chainBudget();
        if (!legal) {
            profile(cur);
            budgetBeam.run(seconds*.48);
            cur=cheap;
        }
    }
    if (legal) construct(.25);
    if (legal) cur=best;
    profile(cur);
    bool adaptive=flags&2048;
    double flex=clamp((mobility-18)/145,0.,1.);
    bool mixing=flags&8192;
    if (mixing) meeting.setup();
    Sol archive[8];
    int archived=0;
    if (trace) { cur.print("init"); fprintf(stderr,"sigma=%.2f mob=%.2f tail=%.2f\n",sigma,mobility,tailness); }
    int it=0, changed=0;
    double begin=elapsed(), checkpoint=0;
    double budgetPressure=1;
    int over=0;
    while (true) {
        double now=elapsed(), frac=(now-begin)/max(1e-8,seconds-begin);
        if (now>=seconds) break;
        int typ=pick(100), w,d;
        if (typ<25) w=3,d=0;
        else if (typ<40) w=4,d=0;
        else if (typ<48) w=5,d=0;
        else if (typ<68) w=2,d=1;
        else if (typ<86) w=3,d=1;
        else if (typ<94) w=2,d=2;
        else w=1,d=3;
        if (flags&65536) {
            if (typ<16) w=2,d=0;
            else if (typ<64) w=3,d=0;
            else if (typ<73) w=4,d=0;
            else if (typ<92) w=2,d=1;
            else w=3,d=1;
        }
        if (flags&2) w+=d,d=0;
        double cut=exp(-2.4*unit()), bias=unit()*.75;
        if ((flags&4) || pick(5)==0) cut=1;
        bridgeMode=((flags&96) && cut<1 && pick(10)<8) ? (flags>>5)&3 : 0;
        if (bridgeMode==3) bridgeMode=1+pick(2);
        if (bridgeMode && pick(2)) cut*=.5;
        double temp=(flags&1)?0:sigma*heat*.47*exp(-1.65*frac);
        if (flags&32768) temp*=clamp(.92+.34*(tailness-2.2)-.25*flex,.60,1.65);
        if (frac>.94) temp*=max(0.,(.98-frac)*25);
        double scale=1;
        if (!legal) {
            scale=0;
            temp=sigma*(it<60 ? 0 : .02*unit());
            if (it%50==0) cur=cheap;
        }
        if (trace && frac>=checkpoint) {
            fprintf(stderr,"%7.4f it=%d m=%d T=%.3f ",now,it,changed,temp);
            cur.print("cur"); if (legal) best.print("best");
            fprintf(stderr,"\n");
            checkpoint+=.05;
        }
        pressure=budgetPressure;
        if ((flags&16) && legal) pressure+=2*max(0.,1-1.3*frac)*(adaptive?flex:1.);
        bool useOrbit=(flags&128) && (flags&256 ? frac>.68 : pick(100)<48);
        bool useRibbon=(flags&512) && (flags&1024 ? frac>.70 : pick(100)<9);
        if (adaptive) {
            useOrbit=(flags&128) && frac>.14 && unit()<min(.72,.70*flex+((flags&131072)?.09:.04));
            useRibbon=(flags&512) && frac>.1 && unit()<(.002+.09*max(0.,1.-3.1*flex));
        }
        bool useCorridor=(flags&262144) && legal && unit()<((flags&524288)?.79:.31);
        if (useCorridor) corridor.step(cur,nxt,temp*.89);
        else if (useRibbon && legal) ribbon.step(cur,nxt,temp*.80);
        else if (useOrbit && legal) orbit.step(cur,nxt,temp*.87);
        else if ((flags&8) && temp>0) lattice<true>(cur,nxt,w,d,cut,bias,temp,scale);
        else lattice<false>(cur,nxt,w,d,cut,bias,temp,scale);
        save(nxt);
        if (nxt.c!=cur.c || nxt.f!=cur.f) ++changed;
        cur=nxt;
        if (legal) {
            if (cur.c>B) {
                budgetPressure=min(256.,budgetPressure*1.05);
                if (++over>80) cur=best,over=0;
            } else {
                budgetPressure=max(1.,budgetPressure*.993);
                over=0;
            }
        }
        ++it;
        if (mixing && legal && frac>.18 && it%213==0) {
            Sol child;
            const Sol &anchor=archived>0 && pick(2) ? archive[pick(min(8,archived))] : best;
            archive[archived%8]=cur;
            if (meeting.meet(cur,anchor,child,0,24+pick(32))) {
                save(child);
                if (flags&16384) cur=child;
            }
            ++archived;
        }
    }
    if (trace) {
        fprintf(stderr,"corridor %lld/%lld %lld/%lld\n",corridor.moves,corridor.steps,corridor.exits,corridor.priced);
        fprintf(stderr,"meetings %d/%d\n",meeting.wins,meeting.count);
        fprintf(stderr,"ribbons %lld/%lld\n",ribbon.changed,ribbon.calls);
        fprintf(stderr,"circuits %lld/%lld/%lld deep %lld joint %lld\n",orbit.evaluated,orbit.admitted,orbit.selected,orbit.selectedDeep,orbit.joint);
        fprintf(stderr,"time=%.5f it=%d m=%d ",elapsed(),it,changed);
        (legal?best:cheap).print("final"); fprintf(stderr,"\n");
    }
}
int main(int argc,char **argv) {
    t0=Clock::now();
#ifdef D13_TEST
    if (argc>1) seconds=atof(argv[1]);
    if (argc>2) flags=atoi(argv[2]);
    if (argc>3) trace=atoi(argv[3]);
    if (argc>4) heat=atof(argv[4]);
    if (argc>5) seed+=atoll(argv[5]);
#else
    (void)argc; (void)argv;
#endif
    readInput();
    if (n<2) { puts("1"); return 0; }
    run();
    const auto &s=legal?best:cheap;
    for (int i=0;i<n;i++) printf("%d%c",s.a[i]+1,i+1==n?'\n':' ');
    return 0;
}
