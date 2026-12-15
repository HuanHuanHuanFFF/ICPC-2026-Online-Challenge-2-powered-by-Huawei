#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using Timer = chrono::steady_clock;
auto started = Timer::now();
double elapsed() { return chrono::duration<double>(Timer::now()-started).count(); }
#ifndef SEARCH_MS
#define SEARCH_MS 4620
#endif
constexpr double limit = SEARCH_MS * .001;
constexpr int N = 504;
unsigned long long state = 5789251351381ULL;
inline unsigned rnd() {
    state ^= state << 7;
    state ^= state >> 9;
    return unsigned(state);
}
inline int pick(int n) { return (unsigned long long)rnd()*n >> 32; }
inline double unit() { return rnd()*(1./4294967296.0); }

int n, p[N], o[N], lo[N], hi[N];
ll fixedCost, budget;
double Q, S[N][N], R[N][N], invB;
vector<int> in[N], out[N], topo;
int x[N], pos[N], preP[N], preO[N], best[N], cheap[N];
ll cost, bestCost, minCost = LLONG_MAX;
double sumS, sumR, bestValue = -1e100;
int totalSpan;

inline double value(double s, double r, ll c) {
    return log(max(Q + s, 1e-16)) - r * .002 - c * invB;
}
inline void save() {
    if (cost < minCost) {
        minCost = cost;
        copy_n(x, n+2, cheap);
    }
    if (cost > budget) return;
    double v = value(sumS, sumR, cost);
    if (v > bestValue + 1e-12) {
        bestValue = v;
        bestCost = cost;
        copy_n(x, n+2, best);
    }
}
void loadOrder(const int *y) {
    sumR = sumS = 0;
    cost = fixedCost;
    for (int i = 1; i <= n; ++i) {
        int u = x[i] = y[i];
        pos[u] = i;
        sumS += S[x[i-1]][u];
        sumR += R[x[i-1]][u];
        cost += (ll)preO[i-1]*p[u];
        preP[i] = preP[i-1]+p[u];
        preO[i] = preO[i-1]+o[u];
    }
    save();
}
struct Scanner {
    char buf[65536];
    int k=0, end=0;
    int get() {
        if (k==end) {
            k=0;
            end=fread(buf,1,sizeof(buf),stdin);
            if (!end) return -1;
        }
        return buf[k++];
    }
    ll integer() {
        int c;
        do c=get(); while (c<=32);
        ll z=0;
        do {
            z=z*10+c-'0';
            c=get();
        } while (c>32);
        return z;
    }
    double real() {
        int c;
        do c=get(); while (c<=32);
        int z=0, d=1;
        while (c>='0') {
            z=z*10+c-'0';
            c=get();
        }
        if (c=='.') while ((c=get())>='0') z=z*10+c-'0', d*=10;
        return double(z)/d;
    }
} sc;

void readInput() {
    n=sc.integer();
    int length=sc.integer();
    budget=sc.integer();
    invB = 1. / budget;
    for (int i = 1; i <= n; ++i) {
        Q+=sc.real();
        o[i]=sc.integer();
        p[i]=sc.integer();
        int q=sc.integer();
        fixedCost += (ll)p[i]*length + (ll)q*o[i];
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) S[i][j]=sc.real();
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) R[i][j]=sc.real();
    int m=sc.integer();
    while (m--) {
        int a=sc.integer(), b=sc.integer();
        in[b].push_back(a);
        out[a].push_back(b);
    }
    int deg[N];
    for (int i = 1; i <= n; ++i) {
        lo[i]=sc.integer();
        hi[i]=sc.integer();
        if (!(deg[i] = in[i].size())) topo.push_back(i);
    }
    // 利用所有前驱、后继的数量与最长路径同时收紧位置窗。
    bitset<N> anc[N], desc[N];
    for (int k = 0; k < n; ++k) {
        int u = topo[k];
        lo[u] = max(lo[u], (int)anc[u].count()+1);
        for (int v : out[u]) {
            anc[v] |= anc[u];
            anc[v].set(u);
            lo[v] = max(lo[v], lo[u]+1);
            if (!--deg[v]) topo.push_back(v);
        }
    }
    for (int k = n-1; k >= 0; --k) {
        int u = topo[k];
        hi[u] = min(hi[u], n-(int)desc[u].count());
        for (int v : in[u]) {
            desc[v] |= desc[u];
            desc[v].set(u);
            hi[v] = min(hi[v], hi[u]-1);
        }
        totalSpan += hi[u]-lo[u];
    }
}

void initOrder(int mode) {
    int cnt[N] = {}, deg[N] = {};
    double key[N];
    for (int i = 1; i <= n; ++i) {
        cnt[hi[i]]++;
        deg[i] = in[i].size();
        key[i] = double(o[i]) / p[i];
    }
    if (mode > 0) {
        // 某些作业本身很贵，却能解锁一组高权重后继。
        double f = mode == 1 ? .8 : unit();
        double so[N], sp[N];
        for (int k = n-1; k >= 0; --k) {
            int u = topo[k];
            so[u] = o[u];
            sp[u] = p[u];
            for (int v : out[u]) if (key[v] < key[u]) {
                so[u] += so[v]*f/in[v].size();
                sp[u] += sp[v]*f/in[v].size();
            }
            key[u] = so[u]/sp[u];
            if (mode > 1) key[u] *= .85 + unit()*.3;
        }
    }
    for (int t = 1; t <= n; ++t) {
        // 最早的满载截止点 d 之前必须只安排截止不晚于 d 的任务。
        int d=t, count=0;
        while ((count+=cnt[d]) < d-t+1) ++d;
        int u = 0;
        for (int i = 1; i <= n; ++i) {
            if (deg[i] || hi[i]>d || lo[i]>t) continue;
            if (!u || key[i] < key[u]) u = i;
        }
        assert(u);
        x[t] = u;
        deg[u] = -1;
        cnt[hi[u]]--;
        for (int v : out[u]) --deg[v];
    }
    loadOrder(x);
}

// A M B -> B M A，M 可以为空。只有三段之间的费用发生了改变。
inline ll crossCost(int a, int b, int c, int d) {
    return (ll)(preP[b]-preP[a])*(preO[d]-preO[c])
         - (ll)(preO[b]-preO[a])*(preP[d]-preP[c]);
}
inline bool canRight(int a, int b, int d) {
    for (int i = a+1; i <= b; ++i) {
        int u = x[i];
        if (hi[u] < i+d-b) return false;
        for (int v : out[u]) if (pos[v] <= d && pos[v] > b) return false;
    }
    return true;
}
inline bool canLeft(int a, int c, int d) {
    for (int i = d; i > c; --i) {
        int u = x[i];
        if (lo[u] > i+a-c) return false;
        for (int v : in[u]) if (pos[v] > a && pos[v] <= c) return false;
    }
    return true;
}
inline bool legal(int a, int b, int c, int d) {
    if (b == c) {
        if (b-a <= d-c) {
            if (!canRight(a,b,d)) return false;
            for (int i = c+1; i <= d; ++i) if (lo[x[i]] > i+a-c) return false;
        } else {
            if (!canLeft(a,c,d)) return false;
            for (int i = a+1; i <= b; ++i) if (hi[x[i]] < i+d-b) return false;
        }
    } else {
        if (!canRight(a,b,d) || !canLeft(a,c,d)) return false;
        int shift = d-c-(b-a);
        if (shift < 0) {
            for (int i = b+1; i <= c; ++i) if (lo[x[i]] > i+shift) return false;
        } else if (shift > 0) {
            for (int i = b+1; i <= c; ++i) if (hi[x[i]] < i+shift) return false;
        }
    }
    return true;
}
inline void transpose(int a, int b, int c, int d) {
    int tmp[N];
    int w=0;
    for (int i = c+1; i <= d; ++i) tmp[w++] = x[i];
    for (int i = b+1; i <= c; ++i) tmp[w++] = x[i];
    for (int i = a+1; i <= b; ++i) tmp[w++] = x[i];
    for (int i = a+1; i <= d; ++i) {
        int u = x[i] = tmp[i-a-1];
        pos[u] = i;
        preP[i] = preP[i-1]+p[u];
        preO[i] = preO[i-1]+o[u];
    }
}
double noise[16384];
ll tries, accepted;
inline void attempt(double T, double penalty, bool minimize) {
    unsigned r = rnd();
    int i = 1+pick(n);
    int lmargin = i-lo[x[i]], rmargin = hi[x[i]]-i;
    if (!(lmargin | rmargin)) return;
    bool right = rmargin && (!lmargin || (r&1));
    int reach = right ? rmargin : lmargin;
    int radius = ((r & 6)==0) ? 8 : ((r & 6)==6 ? n : 42);
    int dist = 1+pick(min(reach,radius));
    int a,b,c,d;
    int len = r & 8 ? 1 : (1+pick((r&16) ? 4 : 12));
    if ((r&224) < 160 || dist == 1) {
        if (right) {
            a=i-1;
            b=c=a+min(len,n-dist-a);
            d=b+dist;
        } else {
            d=i;
            b=c=d-min(len,d-dist);
            a=c-dist;
        }
    } else {
        // 交换相隔的短段，经常保持等长，避免被中间的窄窗挡住。
        a = right ? i-1 : i-dist-1;
        d = a+dist+1;
        int first = min(len,(dist+1)/2);
        int last = ((r&256) || first==1) ? first : 1+pick(min(6,d-a-first));
        b = a + first;
        c = d - last;
    }
    if (lo[x[c+1]] > a+1 || hi[x[b]] < d || lo[x[d]] > d-c+a) return;
    int L=x[a], A=x[a+1], Z=x[b], B=x[c+1], Y=x[d], H=x[d+1];
    double ds = S[L][B]+S[Z][H]-S[L][A]-S[Y][H];
    double dr = R[L][B]+R[Z][H]-R[L][A]-R[Y][H];
    ll dc = crossCost(a,b,c,d);
    if (b == c) {
        ds += S[Y][A]-S[Z][B];
        dr += R[Y][A]-R[Z][B];
    } else {
        int M=x[b+1], U=x[c];
        ds += S[Y][M]+S[U][A]-S[Z][M]-S[U][B];
        dr += R[Y][M]+R[U][A]-R[Z][M]-R[U][B];
        dc += crossCost(a,b,b,c)+crossCost(b,c,c,d);
    }
    double h = max(1.,Q + sumS + ds*.5);
    double delta = minimize ? -dc*invB*h : ds - h*(dr*.002 + dc*invB);
    if (!minimize && penalty > 0 && (cost > budget || cost+dc > budget))
        delta -= (max(cost+dc,budget)-max(cost,budget))*invB*h*penalty;
    if (delta < 0 && delta < T*noise[rnd()&16383]) return;
    if (!legal(a,b,c,d)) return;
    transpose(a,b,c,d);
    sumS += ds;
    sumR += dr;
    cost += dc;
    ++accepted;
    save();
}

// 把一段路线按颜色拆为两条链，动态规划枚举保序交织。
// 状态是两条链各取多少节点及末节点的颜色，转移只依赖前缀总长度。
// 线性化目标用于提案，落地时用精确整数费用与原目标再比较。
unsigned char trace[2][N][N];
void weave(bool minimize, double mult) {
    int a[N]={}, b[N]={}, ia[N]={}, ib[N]={}, na=0, nb=0;
    int cap = (rnd()&1) ? min(n,32+pick(96)) : n;
    int len = cap;
    int l=1+pick(n-len+1), r=l+len-1;
    int kind=pick(4), cut = l+pick(len-1), run=1+pick(13);
    int chance = kind==1 ? 300 : 1+pick(max(1,12000/len));
    for (int k=l; k<=r; ++k) {
        int v=x[k];
        bool first= kind==0 ? k<=cut : kind==2 ? ((k-l)/run)%2==0 : pick(1000)<chance;
        if (first) a[++na]=v, ia[v]=na;
        else b[++nb]=v, ib[v]=nb;
    }
    if (!na || !nb) return;
    int needA[N]={}, needB[N]={}, oa[N]={}, ob[N]={};
    a[0]=b[0]=x[l-1];
    for (int i=1; i<=na; ++i) {
        oa[i]=oa[i-1]+o[a[i]];
        for (int v:in[a[i]]) needA[i]=max(needA[i],ib[v]);
    }
    for (int j=1; j<=nb; ++j) {
        ob[j]=ob[j-1]+o[b[j]];
        for (int v:in[b[j]]) needB[j]=max(needB[j],ia[v]);
    }
    double h = max(1., Q+sumS);
    double risk = minimize ? 0 : h*.002;
    double weight = minimize ? 1. : h*invB*mult;
    auto arc = [&](int u,int v) { return minimize ? 0. : S[u][v]-risk*R[u][v]; };
    constexpr double neg=-1e60;
    double da[N]={},db[N]={};
    for (int i=0; i<=na; ++i) {
        for (int j=0; j<=nb; ++j) {
            if (i+j==0) { da[0]=db[0]=0; continue; }
            int k=l+i+j-1;
            int u=a[i], v=b[j];
            double f=neg,g=neg;
            if (i && j>=needA[i] && lo[u]<=k && k<=hi[u]) {
                double p1 = da[j]+arc(a[i-1],u);
                double p2 = db[j]+arc(v,u);
                trace[0][i][j] = p2>p1;
                f = max(p1,p2) - weight*p[u]*(oa[i-1]+ob[j]);
            }
            if (j && i>=needB[j] && lo[v]<=k && k<=hi[v]) {
                double p1 = da[j-1]+arc(u,v);
                double p2 = db[j-1]+arc(b[j-1],v);
                trace[1][i][j] = p2>p1;
                g = max(p1,p2) - weight*p[v]*(oa[i]+ob[j-1]);
            }
            da[j]=f;
            db[j]=g;
        }
    }
    int color = db[nb]+arc(b[nb],x[r+1]) > da[nb]+arc(a[na],x[r+1]);
    int y[N],old[N];
    copy_n(x,n+2,y);
    copy_n(x,n+2,old);
    for (int k=r; k>=l; --k) {
        int par=trace[color][na][nb];
        y[k]=color ? b[nb--] : a[na--];
        color=par;
    }
    if (equal(y+l,y+r+1,x+l)) return;
    ll c0=cost;
    double v0=value(sumS,sumR,cost);
    loadOrder(y);
    if (minimize ? cost>c0 :
        ((c0<=budget && cost>budget) || value(sumS,sumR,cost)<v0-1e-12))
        loadOrder(old);
}

void exactSmall() {
    // 极小规模全枚举，费用和期限边界均使用整数。
    bool seen[N]={};
    int path[N]={};
    auto dfs = [&](auto &&self,int t,ll c,int len) -> void {
        if (t>n) { loadOrder(path); return; }
        for (int v=1;v<=n;++v) if (!seen[v] && hi[v]<t) return;
        for (int v=1;v<=n;++v) {
            if (seen[v] || lo[v]>t || c+(ll)len*p[v]>budget) continue;
            bool ok=true;
            for (int u:in[v]) if (!seen[u]) ok=false;
            if (!ok) continue;
            path[t]=v;
            seen[v]=true;
            self(self,t+1,c+(ll)len*p[v],len+o[v]);
            seen[v]=false;
        }
    };
    dfs(dfs,1,fixedCost,0);
}

void solve() {
    if (n<=10) { exactSmall(); return; }
    for (double &z : noise) z=log(max(1e-9,unit()));
    for (int k=0;k<6;++k) initOrder(k);
    if (!totalSpan) return;
    loadOrder(cheap);
    int round=0;
    while (elapsed()<limit-.002) {
        bool minimize = !best[1];
        if (minimize || round==0) loadOrder(cheap);
        else loadOrder(best);
        double start=elapsed();
        double slice = min(limit-start,limit*(minimize?.06:.125));
        double tmax = minimize ? 3. : round==0 ? 22. : 6.+unit()*10.;
        double tmin = minimize ? .012 : .6;
        double scale=log(tmin/tmax);
        int steps=0;
        while (true) {
            double phase=(elapsed()-start)/slice;
            if (phase>=1.) break;
            double temp=tmax*exp(scale*phase);
            double penalty= minCost>budget*.90 ? 3+70*phase*phase : 0;
            for (int i=0;i<8192;++i) attempt(temp,penalty,minimize);
            tries += 8192;
            if (minimize && best[1]) break;
            if (++steps % 14 == 0) weave(minimize,cost>budget*.998?1.6:1.);
        }
        loadOrder(best[1]?best:cheap);
        for (int i=0;i<20 && elapsed()<limit;++i)
            weave(!best[1],cost>budget*.998 ? 1.+unit() : 1.);
        ++round;
    }
#ifdef LOCAL
    cerr<<"time "<<elapsed()<<" rounds "<<round<<" tries "<<tries<<" accepted "<<accepted
        <<" min "<<minCost*invB<<" cost "<<bestCost*invB<<" score "
        <<100*exp(bestValue)/(Q+100*(n-1))<<'\n';
#endif
}

int main() {
    readInput();
    solve();
    int *res = best[1]?best:cheap;
    for (int i=1;i<=n;++i) cout<<res[i]<<(i==n?'\n':' ');
}

