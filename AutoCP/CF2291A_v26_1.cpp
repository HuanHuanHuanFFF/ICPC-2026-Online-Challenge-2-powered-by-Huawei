#pragma GCC optimize("O3,unroll-loops")
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
constexpr int N = 505, K = 20;
const auto startAt = chrono::steady_clock::now();
double seconds() { return chrono::duration<double>(chrono::steady_clock::now()-startAt).count(); }
double deadline = 4.22;
uint64_t rng = 123392818948711ULL;
inline unsigned raw() {
    rng ^= rng << 7;
    rng ^= rng >> 9;
    return unsigned(rng);
}
inline int pick(int k) { return (uint64_t(raw())*k)>>32; }
inline double uniform01() { return (raw()+0.5)*0x1p-32; }
float noise[65536];
int n, L, O[N], P[N], lo[N], hi[N], pin;
ll B, base;
double ability, S[N][N], R[N][N];
vector<int> out[N], in[N], topo;
bitset<N> before[N], after[N], possible[N];
bool full = true;
struct Path {
    int v[N]{};
    ll cost = LLONG_MAX;
    double quality = 0, risk = 0, value = -1;
    void measure() {
        cost = base; quality = ability; risk = 0;
        ll z = 0;
        for (int i=1; i<=n; ++i) {
            int x=v[i-1], y=v[i];
            cost += z*P[y];
            z += O[y];
            quality += S[x][y]; risk += R[x][y];
        }
        value = quality*exp(-double(cost)/B-0.002*risk);
    }
    bool check() const {
        bitset<N> used;
        for (int i=1; i<=n; ++i) {
            int x=v[i];
            if (x<1 || x>n || used[x] || i<lo[x] || i>hi[x]) return false;
            if ((before[x]&~used).any()) return false;
            used[x]=1;
        }
        return true;
    }
} cur, best, cheap;
void save() {
    if (cur.cost<cheap.cost) cheap=cur;
    if (cur.cost<=B && cur.value>best.value) best=cur;
}
void input() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin>>n>>L>>B;
    for (int i=1; i<=n; ++i) {
        double q; int c;
        cin>>q>>O[i]>>P[i]>>c;
        ability += q;
        base += ll(O[i])*c+ll(P[i])*L;
    }
    for (int i=1; i<=n; ++i) for (int j=1; j<=n; ++j) cin>>S[i][j];
    for (int i=1; i<=n; ++i) for (int j=1; j<=n; ++j) cin>>R[i][j];
    int m; cin>>m;
    while (m--) {
        int a,b; cin>>a>>b;
        out[a].push_back(b); in[b].push_back(a);
    }
    for (int i=1; i<=n; ++i) {
        cin>>lo[i]>>hi[i];
        full &= lo[i]==1 && hi[i]==n;
    }
    int deg[N]{};
    for (int i=1; i<=n; ++i) if (!(deg[i]=in[i].size())) topo.push_back(i);
    for (int i=0; i<n; ++i) {
        int x=topo[i];
        for (int y:out[x]) {
            before[y]|=before[x]; before[y][x]=true;
            if (--deg[y]==0) topo.push_back(y);
        }
    }
    // 祖先要各占一个位置，按释放时间依次推迟最早可用槽。
    for (int x:topo) {
        vector<int> t;
        for (int y=1; y<=n; ++y) if (before[x][y]) {
            after[y][x]=true; t.push_back(lo[y]);
        }
        sort(t.begin(),t.end());
        int f=1;
        for (int r:t) f=max(r,f)+1;
        lo[x]=max(lo[x],f);
    }
    for (int k=n-1; k>=0; --k) {
        int x=topo[k]; vector<int> t;
        for (int y=1; y<=n; ++y) if (after[x][y]) t.push_back(hi[y]);
        sort(t.rbegin(),t.rend());
        int f=n;
        for (int r:t) f=min(f,r)-1;
        hi[x]=min(hi[x],f);
        pin+=lo[x]==hi[x];
    }
    for (int x=0; x<=n; ++x) for (int y=0; y<=n; ++y) if (x!=y) {
        possible[x][y]=!x ? lo[y]==1 : !y ? hi[x]==n :
            lo[x]+1<=hi[y] && hi[x]+1>=lo[y] && !before[x][y] && !(after[x]&before[y]).any();
    }
}
void exact(int k, int mask, ll cost, int z) {
    if (cost>B) return;
    if (k>n) { cur.measure(); save(); return; }
    for (int i=1; i<=n; ++i) if (!(mask>>i&1) && lo[i]<=k && k<=hi[i] &&
            !(before[i].to_ulong() & ~unsigned(mask))) {
        cur.v[k]=i;
        exact(k+1,mask|(1<<i),cost+ll(z)*P[i],z+O[i]);
    }
}
void minimumDP() {
    int size=1<<n;
    vector<ll> d(size,LLONG_MAX);
    vector<int> parent(size), sum(size);
    d[0]=base;
    for (int s=1; s<size; ++s) sum[s]=sum[s&(s-1)]+O[1+__builtin_ctz(s)];
    int need[N]{};
    for (int i=1; i<=n; ++i) need[i]=before[i].to_ulong()>>1;
    for (int s=0; s<size; ++s) if (d[s]<=B) {
        int k=__builtin_popcount(s)+1;
        for (int rem=(size-1)^s; rem; rem&=rem-1) {
            int i=__builtin_ctz(rem)+1;
            if ((need[i]&~s) || k<lo[i] || k>hi[i]) continue;
            int t=s|(1<<(i-1));
            ll z=d[s]+ll(sum[s])*P[i];
            if (z<d[t]) d[t]=z,parent[t]=i;
        }
    }
    if (d.back()<=B) {
        int t=size-1;
        for (int i=n; i>0; --i) cur.v[i]=parent[t],t^=1<<(parent[t]-1);
        cur.measure(); save();
    }
}
// 优先安排能尽快释放高性价比后继的任务，同时保护紧截止期集合。
void greedy(bool rev, int style) {
    int r[N]{},l[N]{},cnt[N]{},degree[N]{};
    double rank[N]{};
    for (int i=1; i<=n; ++i) {
        l[i]=rev?n+1-hi[i]:lo[i]; r[i]=rev?n+1-lo[i]:hi[i];
        ++cnt[r[i]]; degree[i]=rev?out[i].size():in[i].size();
        rank[i]=atan2(double(P[i]),0.2*O[i])*(rev?-1:1);
    }
    if (style>=2) {
        double a=style==2?.42:style==3?.75:uniform01();
        for (int k=0; k<n; ++k) {
            int i=topo[rev?k:n-1-k];
            for (int y:(rev?in[i]:out[i])) rank[i]=max(rank[i],rank[i]+a*(rank[y]-rank[i]));
        }
    }
    bitset<N> used;
    int prev=0;
    for (int k=1; k<=n; ++k) {
        int f=k,slack=0;
        while (f<n && (slack+=1-cnt[f])) ++f;
        double top=-1e30; int x=0;
        for (int i=1; i<=n; ++i) if (!used[i] && !degree[i] && l[i]<=k && r[i]<=f) {
            double t=rank[i];
            if (style==1) t=-r[i];
            if (style>=4) {
                int a=rev?i:prev,b=rev?prev:i;
                t+= (S[a][b]*.01-R[a][b]*.002*n)*(style==4?1.5:.1)+uniform01()*.08;
            }
            if (t>top) top=t,x=i;
        }
        if (!x) return;
        cur.v[rev?n+1-k:k]=prev=x; --cnt[r[x]]; used[x]=true;
        for (int y:(rev?in[x]:out[x])) --degree[y];
    }
    cur.measure(); save();
}
int pos[N], *v=cur.v, ps[N], os[N];
inline void rebuild(int l=1, int r=n) {
    for (int i=l; i<=r; ++i) {
        int x=v[i]; pos[x]=i;
        ps[i]=ps[i-1]+P[x]; os[i]=os[i-1]+O[x];
    }
}
struct Move {
    int a,b,c,d;
    ll cost() const {
        // (a,b] M (c,d] -> (c,d] M (a,b]，每个倒置任务对恰计算一次。
        return ll(os[d]-os[c])*(ps[c]-ps[a])-ll(ps[d]-ps[c])*(os[c]-os[a])
             + ll(os[c]-os[b])*(ps[b]-ps[a])-ll(ps[c]-ps[b])*(os[b]-os[a]);
    }
    bool legal() const {
        if (a<0 || b<=a || c<b || c>=d || d>n) return false;
        if (c>b || b-a<=d-c) {
            for (int i=a+1; i<=b; ++i) {
                int x=v[i];
                if (hi[x]<i+d-b) return false;
                for (int y:out[x]) if (pos[y]>b && pos[y]<=d) return false;
            }
        }
        if (c>b || b-a>d-c) {
            for (int i=c+1; i<=d; ++i) {
                int x=v[i];
                if (lo[x]>i-(c-a)) return false;
                for (int y:in[x]) if (pos[y]>a && pos[y]<=c) return false;
            }
        }
        if (!full) {
            if (b==c && b-a<=d-c)
                for (int i=c+1; i<=d; ++i) if (lo[v[i]]>i-(c-a)) return false;
            if (b==c && b-a>d-c)
                for (int i=a+1; i<=b; ++i) if (hi[v[i]]<i+d-b) return false;
            int diff=d-c-b+a;
            if (diff) for (int i=b+1; i<=c; ++i)
                if (i+diff<lo[v[i]] || i+diff>hi[v[i]]) return false;
        }
        return true;
    }
    template<class F> void arcs(F f) const {
        // f(原切口, 新后继取自哪个切口)
        f(a,c); f(b,d); f(d,b==c?a:b);
        if (b!=c) f(c,a);
    }
    void apply() const {
        cur.cost+=cost();
        arcs([](int i,int j) {
            int x=v[i]; cur.quality+=S[x][v[j+1]]-S[x][v[i+1]];
            cur.risk+=R[x][v[j+1]]-R[x][v[i+1]];
        });
        int tmp[N];
        memcpy(tmp,v+c+1,(d-c)*sizeof(int));
        memcpy(tmp+d-c,v+b+1,(c-b)*sizeof(int));
        memcpy(tmp+d-b,v+a+1,(b-a)*sizeof(int));
        memcpy(v+a+1,tmp,(d-a)*sizeof(int));
        rebuild(a+1,d);
    }
    Move inverse() const { return {a,a+d-c,d-b+a,d}; }
};
void update() {
    if (cur.cost<cheap.cost || cur.cost<=B) {
        cur.value=cur.quality*exp(-double(cur.cost)/B-0.002*cur.risk);
        save();
    }
}
// 在参考排列上精确求位移受限的最低费用，用于挽救首解。
void reduceCost() {
    constexpr int D=6, W=1<<(2*D+1);
    vector<ll> f(W,LLONG_MAX), g(W);
    vector<unsigned char> pred((n+1)*W);
    int dep[N]{};
    for (int i=1; i<=n; ++i) {
        for (int j=max(1,i-2*D); j<i; ++j)
            if (before[v[i]][v[j]]) dep[i]|=1<<(i-j);
    }
    int init=(1<<D)-1;
    f[init]=base;
    for (int k=1; k<=n; ++k) {
        fill(g.begin(),g.end(),LLONG_MAX);
        for (int m=0; m<W/2; ++m) if (f[m]!=LLONG_MAX) {
            int z=os[max(0,k-D-1)];
            for (int t=m; t; t&=t-1) {
                int j=k-D+__builtin_ctz(t);
                if (j>=1) z+=O[v[j]];
            }
            int available=(m&1)?(W-1)^m:1;
            for (int t=available; t; t&=t-1) {
                int h=__builtin_ctz(t), j=k-D+h;
                if (j<1 || j>n) continue;
                int x=v[j];
                if (lo[x]>k || hi[x]<k) continue;
                bool ok=true;
                for (int u=dep[j]&((2<<h)-1); u; u&=u-1)
                    if (!(m>>(h-__builtin_ctz(u))&1)) { ok=false; break; }
                if (!ok) continue;
                int a=(m|(1<<h))>>1;
                ll p=f[m]+ll(z)*P[x];
                if (p<g[a]) g[a]=p,pred[k*W+a]=h;
            }
        }
        f.swap(g);
    }
    if (f[init]>=cur.cost) return;
    Path t;
    for (int k=n,m=init; k>0; --k) {
        int h=pred[k*W+m];
        t.v[k]=v[k-D+h]; m=((m<<1)|1)^(1<<h);
    }
    if (t.check()) {
        t.measure();
        if (t.cost<cur.cost) cur=t,save(),rebuild();
    }
}
int rankOut[N][K],rankIn[N][K], lenOut[N], lenIn[N];
float loss[N][N];
double unit, slope, lambda=1, density, baseCost;
bool strictBudget;
void price() {
    // 将边的价值拆成两个端口价格和残差，闭合时两端价格的总和不变。
    double q=max(cur.quality,1.), sum=0,sq=0;
    int count=0;
    for (int i=0; i<=n; ++i) for (int j=0; j<=n; ++j) {
        double w=S[i][j]-.002*q*R[i][j];
        loss[i][j]=-w;
        if (i && j && possible[i][j]) sum+=w,sq+=w*w,++count;
    }
    density=count/double(n*(n-1));
    count=max(1,count);
    baseCost=double(os[n])*ps[n]/(double(n)*n);
    unit=max({sqrt(max(0.,sq/count-pow(sum/count,2))),4*q*baseCost/B,1e-8});
    slope=q/B/unit;
    static float cost[N][N],r[N],p[N];
    fill(p,p+n+1,0);
    for (int i=0; i<=n; ++i) for (int j=0; j<=n; ++j) {
        loss[i][j]/=unit;
        int a=pos[i],b=pos[j]-1;
        float x=0;
        if (i && j) {
            ll o=os[b]-os[a],s=ps[b]-ps[a];
            x=abs(a-b)*(density>.78?.0025:.008)+clamp(slope*min(o*P[i]-s*O[i],s*O[j]-o*P[j]),-.1,1.5);
        }
        cost[i][j]=possible[i][j] ? -loss[i][j]-x : -1e10;
    }
    for (int k=0; k<9; ++k) {
        for (int i=0; i<=n; ++i) {
            float a=-1e10;
            for (int j=0; j<=n; ++j) a=max(a,cost[i][j]-p[j]);
            r[i]=a;
        }
        // 对捆绑了很多首选任务的端口抬价。
        float demand[N]{};
        for (int i=0; i<=n; ++i) {
            float w[N],s=0;
            for (int j=0; j<=n; ++j) {
                float d=cost[i][j]-p[j]-r[i];
                w[j]=d< -1.9f ? 0.f : expf(d*7);
                s+=w[j];
            }
            for (int j=0; j<=n; ++j) demand[j]+=w[j]/s;
        }
        for (int j=0; j<=n; ++j) p[j]+=clamp(.105f*logf(.001f+demand[j]),-.32f,.32f);
    }
    for (int i=0; i<=n; ++i) for (int j=0; j<=n; ++j) {
        loss[i][j]+=r[i]+p[j];
        cost[i][j]-=r[i]+p[j];
    }
    for (int i=0; i<=n; ++i) {
        pair<float,int> t[N];
        int k=0;
        for (int j=0; j<=n; ++j) if (possible[i][j]) t[k++]={-cost[i][j],j};
        lenOut[i]=min(k,K); partial_sort(t,t+lenOut[i],t+k);
        for (int a=0; a<lenOut[i]; ++a) rankOut[i][a]=t[a].second;
        k=0;
        for (int j=0; j<=n; ++j) if (possible[j][i]) t[k++]={-cost[j][i],j};
        lenIn[i]=min(k,K); partial_sort(t,t+lenIn[i],t+k);
        for (int a=0; a<lenIn[i]; ++a) rankIn[i][a]=t[a].second;
    }
}
inline int source(int x) { return x?pos[x]:0; }
inline int target(int x) { return x?pos[x]-1:n; }
inline int arcNeighbor(int h) {
    if (raw()&1) {
        int x=v[h];
        return lenOut[x]?target(rankOut[x][pick(lenOut[x])]):h;
    }
    int x=v[h+1];
    return lenIn[x]?source(rankIn[x][pick(lenIn[x])]):h;
}
inline void adjust(double rate) {
    double r=double(cur.cost-B)/max(1LL,B-cheap.cost);
    lambda=clamp(lambda*exp(rate*clamp(r,-.8,.8)),1.,2048.);
}
inline double expense(ll d) {
    if (strictBudget && cur.cost+d>B) return 1e12;
    if (lambda==1 && cur.cost+d<=B && cur.cost<=B) return slope*d;
    ll extra=max(cur.cost+d-B,0LL)-max(cur.cost-B,0LL);
    return slope*(lambda*d+.42*lambda*extra);
}
Move propose(bool rescue) {
    int s=pick(100),a=pick(n+1),d;
    if (s<26 && !rescue) d=arcNeighbor(a);
    else if (s<83) {
        int w=1+pick(s<56?8:40);
        d=a+((raw()&1)?w:-w);
        if (d>n || d<0) d=pick(n+1);
    } else d=pick(n+1);
    if (a>d) swap(a,d);
    if (a==d) return {0,0,0,0};
    int x=(raw()&1)?1:1+pick(6);
    int q=pick(100);
    if (q<(pin?43:19)) {
        x=min(x,(d-a)/2);
        int y=pick(6)==0 ? min(1+pick(4),d-a-x) : x;
        return {a,a+x,d-y,d};
    }
    if (q<71) {
        if (raw()&1) return {a,d,d,min(n,d+x)};
        return {max(0,a-x),a,a,d};
    }
    int b=(raw()&1)?d-x:a+x;
    return {a,b,b,d};
}
void anneal(double end, bool rescue) {
    double begin=seconds(), now=begin;
    double off=0;
    int cycle=0;
    while (now<end) {
        double progress=(now-begin)/(end-begin);
        double temperature=(rescue?2.8:.48)*exp(off-(rescue?4.0:2.25)*progress);
        int taken=0;
        for (int it=0; it<8192; ++it) {
            Move m=propose(rescue);
            if (!m.legal()) continue;
            ll d=m.cost();
            double gain;
            if (rescue) gain=-double(d)/max(baseCost,1.);
            else {
                gain=-expense(d);
                m.arcs([&](int a,int b){ gain+=loss[v[a]][v[a+1]]-loss[v[a]][v[b+1]]; });
            }
            if (gain<0 && (gain< -18*temperature || gain<temperature*log(uniform01()))) continue;
            ++taken;
            m.apply(); update();
            if (rescue && best.value>=0) return;
        }
        if (!rescue) adjust(.15);
        double targetRate=(rescue?.07:.05)*exp(-(rescue?3.0:4.1)*progress);
        off=clamp(.95*off+clamp(.13*log(8192*targetRate/(taken+1)),-.1,.1),-.78,.75);
        if (!(++cycle%128) && !rescue && abs(slope*unit*B-cur.quality)>.08*cur.quality) price();
        now=seconds();
    }
}
// 两组交错的换头配对 (a,c),(b,d) 同时执行，能跨过任意数量的固定位置。
// 三个切口是两组配对共享中间切口的特例。
struct Choice {
    Move m;
    float rank,gain;
    int endpoint;
};
unsigned char cut[N][N];
int referenceNext[N];
float penalty[N];
struct Walk {
    int expanded, budget, radius, maxdepth, width, visits;
    float temp, threshold, result, peak, credit, charge;
    bool far;
    unsigned rnd;
    Move sequence[16],chosen[16];
    int length;
    inline float jitter() {
        return noise[(++rnd)&65535];
    }
    struct Node {
        Walk &w;
        Choice branch[5];
        int count=0;
        float score=0, floorRank=0;
        int depth=0;
        explicit Node(Walk &s):w(s) {}
        inline float old(int i) const { return loss[v[i]][v[i+1]]; }
        template<bool bridge> inline void offer(int a,int b,int c,int d) {
            Move m{a,b,c,d};
            float added[4];
            int left[4]={a,b,d,c},right[4]={c,d,bridge?b:a,a};
            float gain=score;
            int h=0;
            bool banned=false;
            for (int u=0; u<(bridge?4:3); ++u) {
                int i=left[u],x=v[i],y=v[right[u]+1];
                added[u]=loss[x][y];
                gain+=old(i)-added[u];
                if (added[u]>added[h]) h=u;
                banned |= cut[x][y]!=0;
            }
            gain-=expense(m.cost());
            float r=gain+w.credit*max(0.f,added[h])+(w.temp*.88f+.029f)*w.jitter();
            bool extend=!banned && r>floorRank && depth+1<w.maxdepth && w.expanded<w.budget;
            float close=gain+w.temp*.54f*w.jitter();
            if (banned && gain<.00001f) return;
            if (!extend && close<=w.result) return;
            if (!m.legal()) return;
            if (close>w.result && (!banned || gain>.00001f)) {
                w.result=close; w.peak=gain; w.length=depth+1;
                copy_n(w.sequence,depth,w.chosen); w.chosen[depth]=m;
            }
            if (!extend) return;
            int x=v[left[h]];
            int j=0;
            while (j<count && branch[j].endpoint!=x) ++j;
            if (j<count && branch[j].rank>=r) return;
            if (j==count) {
                if (count<w.width) ++count;
                else --j;
            }
            while (j>0 && branch[j-1].rank<r) branch[j]=branch[j-1],--j;
            branch[j]={m,r,gain,x};
            if (count==w.width) floorRank=branch[count-1].rank;
        }
        inline void pairCuts(int a,int c,int w0) {
            if (a>c) swap(a,c);
            if (a<0 || c>n || c-a<2) return;
            int bound=min(w0,c-a-1);
            for (int k=1; k<=bound; ++k) {
                if (c+k<=n) offer<true>(a,a+k,c,c+k);
                if (a>=k) offer<true>(a-k,a,c-k,c);
            }
        }
        // 切口 h 固定，按环序 h,i,j 轮换三条出弧。把两侧端口与相对前缀一次性缓存。
        struct Side {
            float gain,head,tail;
            int o,p;
        };
        Side side[N];
        unsigned char seen[N];
        int root;
        float prefix;
        inline Side &get(int i) {
            Side &a=side[i];
            if (!seen[i]) {
                seen[i]=1;
                a={old(i),loss[v[root]][v[i+1]],loss[v[i]][v[root+1]],
                   os[i]-os[root],ps[i]-ps[root]};
            }
            return a;
        }
        // 保留所有达到竞争线的候选，重的结构检查只给有机会入围者做。
        inline void cycle(int i,int j) {
            Side &a=get(i), &b=get(j);
            float left=a.head,mid=loss[v[i]][v[j+1]],right=b.tail;
            ll d=ll(b.o)*a.p-ll(b.p)*a.o;
            float gain=prefix+a.gain+b.gain-left-mid-right-expense(d);
            float worst=max({left,mid,right,0.f});
            float r=gain+w.credit*worst+(w.temp*.85f+.028f)*w.jitter();
            float close=gain+w.temp*.46f*w.jitter();
            bool extend=r>floorRank && depth+1<w.maxdepth && w.expanded<w.budget;
            if (!extend && close<=w.result) return;
            int x=v[root],y=v[i],z=v[j];
            bool banned=cut[x][v[i+1]] | cut[y][v[j+1]] | cut[z][v[root+1]];
            if (banned && (gain<=.00001f || close<=w.result)) return;
            Move m=root<i ? (i<j ? Move{root,i,i,j}:Move{j,root,root,i}) : Move{i,j,j,root};
            if (!m.legal()) return;
            if (close>w.result) {
                w.result=close; w.peak=gain; w.length=depth+1;
                copy_n(w.sequence,depth,w.chosen); w.chosen[depth]=m;
            }
            if (!extend || banned) return;
            int ep=left==worst?x:mid==worst?y:z;
            int q=0;
            while (q<count && branch[q].endpoint!=ep) ++q;
            if (q<count && branch[q].rank>=r) return;
            if (q==count) {
                if (count<w.width) ++count;
                else --q;
            }
            while (q>0 && branch[q-1].rank<r) branch[q]=branch[q-1],--q;
            branch[q]={m,r,gain,ep};
            if (count==w.width) floorRank=branch[count-1].rank;
        }
        inline void sparse(int i,int j,int rad) {
            if (i<0 || i>n || j<0 || j>n) return;
            bool ok=root<i ? (j>i || j<root) : i<root && i<j && j<root;
            if (ok && (abs(i-root)>rad || abs(j-root)>rad)) cycle(i,j);
        }
        // 新接缝中任意两条由候选表支持即可。跨长段时补上两端附近的薄块。
        void scan(int h) {
            root=h; prefix=score+old(h);
            memset(seen,0,n+1);
            int rad=w.radius;
            if (depth>0) rad=max(7,rad*4/5);
            int l=max(0,h-rad),r=min(n,h+rad);
            for (int i=h+1; i<=r; ++i) {
                for (int j=i+1; j<=r; ++j) cycle(i,j);
                for (int j=l; j<h; ++j) cycle(i,j);
            }
            for (int i=l; i<h; ++i)
                for (int j=i+1; j<h; ++j) cycle(i,j);
            if (w.far || !depth) {
                int x=v[h],y=v[h+1],k=w.far?7:4,t=w.far?10:5;
                for (int u=0; u<min(k,lenOut[x]); ++u) {
                    int i=target(rankOut[x][u]);
                    if (i==h) continue;
                    for (int z=0; z<min(t,lenIn[y]); ++z) sparse(i,source(rankIn[y][z]),rad);
                    for (int z=0; z<min(t,lenOut[v[i]]); ++z) sparse(i,target(rankOut[v[i]][z]),rad);
                    if (abs(i-h)<=rad) continue;
                    for (int z=1; z<=7; ++z) {
                        sparse(i,i+z,rad); sparse(i,h-z,rad);
                    }
                }
                for (int u=0; u<min(k,lenIn[y]); ++u) {
                    int j=source(rankIn[y][u]);
                    if (j==h) continue;
                    for (int z=0; z<min(t,lenIn[v[j+1]]); ++z) sparse(source(rankIn[v[j+1]][z]),j,rad);
                    if (abs(j-h)<=rad) continue;
                    for (int z=1; z<=7; ++z) {
                        sparse(j-z,j,rad); sparse(h+z,j,rad);
                    }
                }
            }
            if (pin || (!depth && density<.4 && pick(4)==0)) {
                int s=min(n,rad*2+5);
                int k=pin*20>n ? 4:2;
                for (int i=max(0,h-s); i<=min(n,h+s); ++i) if (i!=h) pairCuts(i,h,k);
                for (int i=0; i<8; ++i) pairCuts(h,arcNeighbor(h),k);
            }
        }
    };
    void visit(int h,int depth,float score) {
        ++expanded;
        Node p{*this};
        p.depth=depth; p.score=score; p.floorRank=-1e8;
        p.scan(h);
        if (peak>.04f && length && depth>0) return;
        for (int j=0; j<p.count && expanded<budget; ++j) {
            Choice a=p.branch[j];
            if (a.rank < -.48f-temp*7 && depth>=2) break;
            sequence[depth]=a.m;
            a.m.arcs([](int i,int){ ++cut[v[i]][v[i+1]]; });
            a.m.apply();
            visit(source(a.endpoint),depth+1,a.gain);
            a.m.inverse().apply();
            a.m.arcs([](int i,int){ --cut[v[i]][v[i+1]]; });
            if (length && peak>.04f) break;
        }
    }
    int run(int h,float t,float weight,int nodes) {
        temp=t; charge=weight; budget=nodes;
        expanded=length=0; result=temp*.57f*log(uniform01()); peak=-1e8;
        width=3; credit=.94f+.057f*uniform01();
        maxdepth=7+pick(4); rnd=raw();
        radius=(density<.4?11:9)+pick(5);
        far=density>.62 || pick(4)==0;
        visit(h,0,0);
        if (length) {
            for (int j=0; j<length; ++j) chosen[j].apply();
            update();
        }
        return length;
    }
};
int selectRoot(bool local) {
    int h=pick(n+1);
    float val=-1e9;
    for (int i=0; i<6; ++i) {
        int j=pick(n+1);
        float z=min(2.f,loss[v[j]][v[j+1]])+.41f*noise[raw()&65535];
        if (local && referenceNext[v[j]]!=v[j+1]) z+=1.3f;
        if (z>val) val=z,h=j;
    }
    return h;
}
void search() {
    price();
    double t=seconds();
    bool tight=cheap.cost>.95*B || best.cost>.983*B;
    lambda=clamp(.05*B/max(1LL,B-cheap.cost),1.,256.);
    anneal(t+(deadline-t)*(pin?.38:.25),false);
    if (best.value<0 || seconds()>deadline) return;
    cur=best; rebuild(); price();
    int episode=0;
    Walk walk{};
    double begin=seconds(), now=begin;
    while (now<deadline-.002) {
        double f=(now-begin)/(deadline-begin);
        bool warm=f<.44;
        if (!warm || !episode) cur=best,rebuild();
        if (f>.79 && tight) {
            strictBudget=true; lambda=1;
            if (cur.cost>B) cur=best,rebuild();
        }
        if (episode && episode%21==0 && deadline-now>.04) price();
        int count=warm?max(160,n):max(280,n);
        int anchor=pick(n+1);
        for (int i=0; i<=n; ++i) {
            int x=v[i],y=v[i+1];
            referenceNext[x]=y;
            float locality=abs(i-anchor)<(warm?n:25)?1.f:.2f;
            penalty[x]=locality*(.42f+1.14f*uniform01());
        }
        float strength=warm?.27f:.36f+.32f*uniform01(), last=0;
        int changed[N],size=0;
        auto reweight=[&](float price) {
            for (int x=0; x<=n; ++x) loss[x][referenceNext[x]]+=(price-last)*penalty[x];
            last=price;
        };
        for (int k=0; k<count; ++k) {
            double p=double(k)/count;
            if (!(k%8)) {
                size=0;
                for (int i=0; i<=n; ++i)
                    if (referenceNext[v[i]]!=v[i+1]) changed[size++]=v[i];
                float target=clamp(n*.10f,16.f,42.f);
                float e=(target-size)/target;
                if (!warm) strength=clamp(strength+.05f*e,-.3f,.95f);
                reweight(warm ? strength*max(0.,1-1.4*p) : p<.58?clamp(strength+.2f*e,-.42f,.99f):0.f);
            }
            float temp=warm?.255*exp(-f*3.5):.133*exp(-max(0.,p-.46)*5.);
            int h;
            if (!warm && size && pick(4)<2) h=clamp(source(changed[pick(size)])+pick(7)-3,0,n);
            else if (!warm && pick(5)<2) h=clamp(anchor+pick(41)-20,0,n);
            else h=selectRoot(!warm);
            walk.run(h,temp,last,warm?9:10+int(8*p));
            if (!(k%8)) {
                if (!strictBudget) adjust(.072);
                now=seconds();
                if (now>=deadline) return;
            }
        }
        reweight(0);
        ++episode;
    }
}
int main() {
    input();
    deadline=min(deadline,.34+.036*n);
    for (auto &a:noise) a=clamp(-log(-log(uniform01())),-2.5,5.);
    if (n<=10) exact(1,0,base,0);
    else {
        for (int i=0; i<6; ++i) for (int j=0; j<2; ++j) greedy(j,i);
        if (best.value<0 && n<=20) minimumDP();
        if (best.value<0 && cheap.value>=0) {
            cur=cheap; rebuild();
            baseCost=double(ps[n])*os[n]/(double(n)*n);
            reduceCost();
            while (best.value<0 && seconds()<deadline-.06) {
                cur=cheap; rebuild();
                anneal(min(deadline-.04,seconds()+.133),true);
                if (best.value<0 && seconds()<deadline-.045) reduceCost();
            }
        }
        if (best.value>=0 && pin<n && seconds()<deadline-.05) {
            Path fallback=best;
            cur=best; rebuild(); search();
            best.measure();
            if (!best.check() || best.cost>B || best.value<fallback.value) best=fallback;
        }
    }
    if (best.value<0) best=cheap;
    for (int i=1; i<=n; ++i) cout<<best.v[i]<<" \n"[i==n];
}