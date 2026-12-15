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
bool blocked[N][N];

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
    for (int i=1;i<=n;++i)
        for (int j=1;j<=n;++j) blocked[i][j]=anc[i][j];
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
// 先用常数时间计算边分和费用增量，只有通过退火筛选的方案才扫描区段。
inline void propose(int a,int b,int c,int d,double T,double penalty,bool minimize) {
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
    propose(a,b,c,d,T,penalty,minimize);
}

constexpr int K=16;
int nbList[N][K], nbCount[N], prevList[N][K], prevCount[N];


// 在当前排列附近找高价值接边。对目标边两种移动方向取较小的费用损失。
// 后续通过 pos 查询新位置，候选表只影响提案分布，合法性重新检查。
void neighbors() {
    static pair<float,int> reversePool[N][N];
    fill_n(prevCount,n+1,0);
    double h=max(1.,Q+sumS);
    for (int u=1;u<=n;++u) {
        pair<float,int> pool[N];
        int count=0;
        int i=pos[u];
        for (int v=1;v<=n;++v) {
            int j=pos[v];
            if (u==v || lo[u]+1>hi[v] || hi[u]+1<lo[v] || blocked[u][v]) continue;
            ll dc1,dc2;
            if (i<j) {
                dc1 = crossCost(i-1,i,i,j-1);
                dc2 = crossCost(i,j-1,j-1,j);
            } else {
                dc1 = crossCost(j-1,i-1,i-1,i);
                dc2 = crossCost(j-1,j,j,i);
            }
            double score=S[u][v]-.002*h*R[u][v]-.65*h*invB*max(0LL,min(dc1,dc2))
                         -.15*abs(i-j);
            pool[count++]={float(-score),v};
            reversePool[v][prevCount[v]++]={float(-score),u};
        }
        int k=nbCount[u]=min(K,count);
        partial_sort(pool,pool+k,pool+count);
        for (int j=0;j<k;++j) nbList[u][j]=pool[j].second;
    }
    for (int v=1;v<=n;++v) {
        auto pool=reversePool[v];
        int k=min(6,prevCount[v]);
        partial_sort(pool,pool+k,pool+prevCount[v]);
        prevCount[v]=k;
        for (int j=0;j<k;++j) prevList[v][j]=pool[j].second;
    }
}

// 强制接上 u -> v，随机选向前移或向后移，或令两端短段直接互换。
inline void guided(double T,double penalty) {
    int u=1+pick(n);
    if (!nbCount[u]) return;
    unsigned r=rnd();
    int v=nbList[u][pick(min(nbCount[u], (r&1)?5:K))];
    int i=pos[u],j=pos[v];
    if (i+1==j) return;
    int len=(r&2)?1:2+pick((r&4)?4:11);
    int a,b,c,d;
    if ((r&24)==0) {
        if (i<j) {
            a=i; c=j-1;
            b=a+min(len,c-a);
            d=c+min(b-a,n-c);
        } else {
            b=j-1; d=i;
            if (!b) return;
            a=b-min(len,b);
            c=d-min(b-a,d-b-1);
        }
    } else if (i>j) {
        // u 在 v 后面，可在两者之间任意位置切断后旋转。
        a=j-1; d=i;
        len=min(len,d-a-1);
        b=c=(r&32)?a+len:d-len;
    } else if (r&32) {
        a=i; b=c=j-1; d=c+min(len,n-c);
    } else {
        d=j-1; b=c=i; a=b-min(len,b);
    }
    propose(a,b,c,d,T,penalty,false);
}

// 用相邻两段的旋转实现一次有向接边，同时存下费用与得分差。
struct Turn {
    int a=0,b=0,d=0;
    ll dc=0;
    double ds=0,dr=0;
    bool prepare(int i,int j,int len,bool forward) {
        if (i==j || i+1==j) return false;
        if (i<j) {
            if (forward) a=i, b=j-1, d=min(n,b+len);
            else a=max(0,i-len), b=i, d=j-1;
        } else {
            a=j-1; d=i;
            b=forward ? min(i-1,a+len) : max(a+1,d-len);
        }
        if (hi[x[b]]<d || lo[x[b+1]]>a+1) return false;
        int L=x[a], A=x[a+1],Z=x[b],B=x[b+1],Y=x[d],H=x[d+1];
        ds=S[L][B]+S[Y][A]+S[Z][H]-S[L][A]-S[Z][B]-S[Y][H];
        dr=R[L][B]+R[Y][A]+R[Z][H]-R[L][A]-R[Z][B]-R[Y][H];
        dc=crossCost(a,b,b,d);
        return true;
    }
    bool valid() const { return legal(a,b,b,d); }
    void apply() const { transpose(a,b,b,d); }
    void undo() const { transpose(a,a+d-b,a+d-b,d); }
};

// 临时接上一个好后继。优先修复新产生的弱断点，既考虑左端的候选后继，
// 也考虑右端的候选前驱。至多串联三次旋转，统一接受或按相反顺序回退。
void linked(double T,double penalty) {
    int u=1+pick(n);
    if (!nbCount[u]) return;
    int i=pos[u], j=pos[nbList[u][pick(min(7,nbCount[u]))]];
    Turn moves[3];
    if (!moves[0].prepare(i,j,1+pick(4),rnd()&1) || !moves[0].valid()) return;
    double h=max(1.,Q+sumS);
    auto merit=[&](double ds,double dr,ll dc) {
        double z=ds-h*(dr*.002+dc*invB);
        if (penalty>0 && (cost>budget || cost+dc>budget))
            z-=(max(cost+dc,budget)-max(cost,budget))*invB*h*penalty;
        return z;
    };
    double ds=moves[0].ds, dr=moves[0].dr;
    ll dc=moves[0].dc;
    double gain=merit(ds,dr,dc);
    if (gain < -145) return;
    moves[0].apply();
    int depth=1;
    while (depth<3) {
        const Turn &last=moves[depth-1];
        int pivot=last.a+last.d-last.b;
        auto quality=[&](int t) {
            if (!t || t==n) return 1e10;
            return S[x[t]][x[t+1]]-.002*h*R[x[t]][x[t+1]];
        };
        if (quality(last.a)<quality(pivot)) pivot=last.a;
        if (quality(last.d)<quality(pivot)) pivot=last.d;
        int left=x[pivot],right=x[pivot+1];
        double bestZ=gain;
        for (int k=0;k<6;++k) {
            for (int rev=0;rev<2;++rev) {
                if (rev ? k>=prevCount[right] : k>=nbCount[left]) continue;
                int a=rev ? pos[prevList[right][k]] : pivot;
                int b=rev ? pivot+1 : pos[nbList[left][k]];
                for (int side=0;side<2;++side) {
                    Turn change;
                    int len=(rnd()&1)?1:2+pick(5);
                    if (!change.prepare(a,b,len,side)) continue;
                    double z=merit(ds+change.ds,dr+change.dr,dc+change.dc);
                    if (z<=bestZ+1e-7 || !change.valid()) continue;
                    bestZ=z;
                    moves[depth]=change;
                }
            }
        }
        if (!moves[depth].d) break;
        const Turn &op=moves[depth++];
        op.apply();
        gain=bestZ;
        ds+=op.ds;
        dr+=op.dr;
        dc+=op.dc;
        if (gain>=-1e-6 || gain < -95) break;
    }
    if (gain<0 && gain<T*noise[rnd()&16383]) {
        while (depth) moves[--depth].undo();
        return;
    }
    sumS+=ds;
    sumR+=dr;
    cost+=dc;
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

// 移出五个互不重叠的短段，其余点构成一条链。动态规划允许五段任意排列，
// 插入到链上任意位置。段内费用与边分都是常数，只需记录段间转移。
void reinsert(bool minimize) {
    constexpr int k=5, all=(1<<k)-1;
    constexpr double neg=-1e80;
    struct Block {
        int start,end,first,last,L,H,len,price,output,need,mask;
    };
    int width=min(n,18+pick(66));
    int l=1+pick(n-width+1), r=l+width-1;
    int own[N]={}, idx[N]={};
    Block chain[N]={}, seg[k+1]={};
    int m=0;
    auto makeBlock = [&](int a,int b,int tag,int serial) {
        Block z={a,b,x[a],x[b],1,n,b-a+1,0,0,0,0};
        for (int t=a;t<=b;++t) {
            int u=x[t];
            own[u]=tag;
            idx[u]=serial;
            z.L=max(z.L,lo[u]-(t-a));
            z.H=min(z.H,hi[u]-(t-a));
            z.price+=p[u];
            z.output+=o[u];
        }
        return z;
    };
    int offset=pick(width);
    for (int c=1;c<=k;++c) {
        int a=l+((offset+pick(width))%width);
        while (own[x[a]]) a=(a==r ? l : a+1);
        int b=a, len=(rnd()&1)?1:2+pick(2);
        while (b<r && b-a+1<len && !own[x[b+1]] && width>=k*3) ++b;
        seg[c]=makeBlock(a,b,c,0);
    }
    int ou[N]={};
    chain[0].last=x[l-1];
    for (int a=l;a<=r;++a) if (!own[x[a]]) {
        ++m;
        chain[m]=makeBlock(a,a,0,m);
        ou[m]=ou[m-1]+o[x[a]];
    }
    auto prerequisites = [&](Block &z) {
        for (int t=z.start;t<=z.end;++t) for (int v:in[x[t]]) {
            if (!own[v]) z.need=max(z.need,idx[v]);
            else if (own[v]!=own[x[t]]) z.mask|=1<<(own[v]-1);
        }
    };
    for (int i=1;i<=m;++i) prerequisites(chain[i]);
    for (int h=1;h<=k;++h) prerequisites(seg[h]);
    int count[all+1]={}, extra[all+1]={};
    for (int s=1;s<=all;++s) {
        int a=__builtin_ctz(s)+1, b=s&(s-1);
        count[s]=count[b]+seg[a].len;
        extra[s]=extra[b]+seg[a].output;
    }
    double h=max(1.,Q+sumS);
    double w=minimize ? 1. : h*invB*(cost>budget*.998 ? 1.5 : 1.);
    auto edge = [&](int u,int v) { return minimize ? 0. : S[u][v]-.002*h*R[u][v]; };
    static double f[N][all+1][k+1];
    static unsigned char parent[N][all+1][k+1];
    for (int i=0;i<=m;++i) for (auto &row : f[i]) fill_n(row,k+1,neg);
    f[0][0][0]=0;
    for (int i=0;i<=m;++i) for (int s=0;s<=all;++s) {
        int t=l+i+count[s];
        auto add = [&](int c,const Block &z) {
            if (t<z.L || t>z.H || z.need>i || (z.mask&~s)) return;
            int j=i+(!c), next=c ? s|(1<<(c-1)) : s;
            double score=neg;
            int prev=0;
            for (int a=0;a<=k;++a) {
                if (f[i][s][a]<neg/2) continue;
                int u=a?seg[a].last:chain[i].last;
                double v=f[i][s][a]+edge(u,z.first);
                if (v>score) score=v, prev=a;
            }
            f[j][next][c]=score-w*z.price*(ou[i]+extra[s]);
            parent[j][next][c]=prev;
        };
        if (i<m) add(0,chain[i+1]);
        for (int mask=all^s;mask;mask&=mask-1) {
            int c=__builtin_ctz(mask)+1;
            add(c,seg[c]);
        }
    }
    double score=neg;
    int color=0;
    for (int a=0;a<=k;++a) {
        int u=a?seg[a].last:chain[m].last;
        double v=f[m][all][a]+edge(u,x[r+1]);
        if (v>score) score=v,color=a;
    }
    int y[N],old[N];
    copy_n(x,n+2,y);
    copy_n(x,n+2,old);
    int s=all;
    for (int t=r;t>=l;) {
        int prev=parent[m][s][color];
        const Block &z=color?seg[color]:chain[m];
        for (int j=z.end;j>=z.start;--j) y[t--]=x[j];
        if (color) s^=1<<(color-1);
        else --m;
        color=prev;
    }
    if (equal(y+l,y+r+1,x+l)) return;
    ll c0=cost;
    double v0=value(sumS,sumR,cost);
    loadOrder(y);
    if (minimize ? cost>c0 : ((c0<=budget && cost>budget) || value(sumS,sumR,cost)<v0-1e-12))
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
        if (!minimize) neighbors();
        if (elapsed()>=limit) break;
        double start=elapsed();
        double slice = min(limit-start,limit*(minimize?.06:.123));
        double tmax = minimize ? 3. : round==0 ? 16. : round%3==1 ? 8.8 : 4.5+unit()*2.;
        double tmin = minimize ? .012 : 2.0;
        double scale=log(tmin/tmax);
        int steps=0;
        while (true) {
            double phase=(elapsed()-start)/slice;
            if (phase>=1.) break;
            double temp=tmax*exp(scale*phase);
            double penalty= minCost>budget*.90 ? 3+70*phase*phase : 0;
            if (minimize) {
                for (int i=0;i<8192;++i) attempt(temp,penalty,true);
            } else {
                for (int i=0;i<4096;++i) guided(temp,penalty);
                for (int i=0;i<3072;++i) attempt(temp,penalty,false);
                for (int i=0;i<320;++i) linked(temp,penalty);
            }
            tries += minimize ? 8192 : 7488;
            if (minimize && best[1]) break;
            if (++steps % 13 == 0) {
                if (rnd()&1) reinsert(minimize);
                else weave(minimize,cost>budget*.998?1.6:1.);
            }
        }
        loadOrder(best[1]?best:cheap);
        for (int i=0;i<42 && elapsed()<limit;++i) {
            if (i%3) reinsert(!best[1]);
            else weave(!best[1],cost>budget*.998 ? 1.+unit() : 1.);
        }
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