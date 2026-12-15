/**
 * REFINEMENT
 * 父代 R16-Q5，初测 910.289。
 * 新机制：以候选有向弧为锚点，拆出两条有序任务队列，用网格动态规划
 * 生成跨越长区间的新前缀，再交给 Mosaic 重组，紧预算时保留目标包络。
 * 降费阶段单独使用无收益项的交织动态规划，保留原有槽位与退火救援。
 * 风险：固定队列顺序可能遗漏更好的重排，额外搜索也会占用接缝搜索时间。
 * MOSAIC_WEAVE 和 MOSAIC_LABELS 可分别测试前缀扩张与标签容量。
 */
#pragma GCC optimize("O3,unroll-loops")
#include <algorithm>
#include <array>
#include <bitset>
#include <chrono>
#include <cmath>
#include <climits>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <random>
#include <utility>
#include <vector>

#ifndef PAIR_PROPOSAL
#define PAIR_PROPOSAL 1
#endif
#ifndef PAIR_RATE
#define PAIR_RATE 9
#endif
#ifndef PAIR_MATES
#define PAIR_MATES 6
#endif
#ifndef PAIR_GAPS
#define PAIR_GAPS 4
#endif

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

#ifndef MOSAIC_WEAVE
#define MOSAIC_WEAVE 1
#endif
#ifndef MOSAIC_LABELS
#define MOSAIC_LABELS 6
#endif
#ifndef REPAIR_DEPTH
#define REPAIR_DEPTH 1
#endif
static_assert(MOSAIC_LABELS>=1 && MOSAIC_LABELS<=10);
static_assert(REPAIR_DEPTH>=1 && REPAIR_DEPTH<=3);

namespace routing {
using namespace std;
using ll = long long;
using U64 = uint64_t;
using Clock = chrono::steady_clock;
const auto started = Clock::now();

constexpr int N=504;
constexpr float NEG=-1e20f;
constexpr double deadline=SEARCH_MS*.001;

/** 从程序启动起计时，包含读入和预处理。 */
inline double seconds() {
    return chrono::duration<double>(Clock::now()-started).count();
}

int n,m,Q,L[N],H[N],O[N],P[N],S[N][N],R[N][N];
ll B,c0;
vector<int> out[N],in[N],topo;
bitset<N> before[N],after[N];

unsigned seed=172944199;
inline unsigned rnd() {
    seed^=seed<<13; seed^=seed>>17; seed^=seed<<5;
    return seed;
}
inline int pick(int k) {return (uint64_t(rnd())*k)>>32;}
inline float uniform01() {return (rnd()+1.)*2.3283064365386963e-10;}
float noise[65536];
unsigned short noiseIndex;
inline float gumbel() {return noise[++noiseIndex];}

struct Input {
    char buf[1<<16];
    int k=0,s=0;
    inline int get() {
        if(k==s) k=0,s=int(fread(buf,1,sizeof buf,stdin));
        return k<s?buf[k++]:-1;
    }
    /** 小数直接转为千分单位，避免累计舍入误差。 */
    ll read(bool real=false) {
        int c=get();
        while(c<=32 && c!=-1)c=get();
        ll v=0;
        while(c>='0' && c<='9')v=v*10+c-48,c=get();
        if(!real)return v;
        int d=1000;
        if(c=='.') {
            c=get();
            while(c>='0' && c<='9')v=v*10+c-48,d/=10,c=get();
        }
        return v*d;
    }
} io;

struct Route {
    ll c;
    int g,e;
    int a[N],pos[N],u[N],v[N];

    /** 仅重建次序发生变化的区间。 */
    inline void rebuild(int l,int r) {
        for(int i=l;i<=r;i++) {
            int x=a[i];
            pos[x]=i;
            u[i]=u[i-1]+O[x];
            v[i]=v[i-1]+P[x];
        }
    }

    /** 从原始整数数据精确重算三项目标。 */
    void count() {
        c=c0;g=Q;e=0;
        rebuild(1,n);
        for(int i=1;i<=n;i++) {
            int x=a[i-1],y=a[i];
            c+=1LL*u[i-1]*P[y];
            g+=S[x][y];e+=R[x][y];
        }
    }
    double value() const {return g*exp(-double(c)/B-.000002*e);}
} best,cheap,cur;

double record=-1;

/** 费用最低解和真实得分最高解分别保存。 */
inline void keep(const Route& t) {
    if(t.c<cheap.c)cheap=t;
    if(t.c<=B) {
        double z=t.value();
        if(z>record)best=t,record=z;
    }
}

int fixedCount,openWindows;
bool wide,pinned,repair;

/** 计算传递闭包，并用祖先和后继的窗口收紧每个任务的可用位置。 */
void input() {
    n=int(io.read());
    ll len=io.read();B=io.read();
    for(int i=1;i<=n;i++) {
        Q+=int(io.read(true));
        O[i]=int(io.read());P[i]=int(io.read());
        c0+=len*P[i]+io.read()*O[i];
    }
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)S[i][j]=int(io.read(true));
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)R[i][j]=int(io.read(true));
    m=int(io.read());
    for(int i=0;i<m;i++) {
        int x=int(io.read()),y=int(io.read());
        out[x].push_back(y);in[y].push_back(x);
    }
    int deg[N]={};
    for(int i=1;i<=n;i++) {
        L[i]=int(io.read());H[i]=int(io.read());
        openWindows+=H[i]-L[i]==n-1;
        deg[i]=int(in[i].size());
        if(!deg[i])topo.push_back(i);
    }
    for(int i=0;i<n;i++) {
        int x=topo[i];
        vector<int> d;
        for(int y:in[x])before[x]|=before[y],before[x].set(y);
        for(int y=1;y<=n;y++)if(before[x][y])d.push_back(L[y]);
        sort(d.begin(),d.end());
        int t=0;
        for(int j:d)t=max(t+1,j);
        L[x]=max(L[x],t+1);
        for(int y:out[x])if(!--deg[y])topo.push_back(y);
    }
    int freedom=0;
    for(int i=n-1;i>=0;i--) {
        int x=topo[i];
        vector<int> d;
        for(int y:out[x])after[x]|=after[y],after[x].set(y);
        for(int y=1;y<=n;y++)if(after[x][y])d.push_back(H[y]);
        sort(d.rbegin(),d.rend());
        int t=n+1;
        for(int j:d)t=min(t-1,j);
        H[x]=min(H[x],t-1);
        fixedCount+=H[x]==L[x];
        pinned|=H[x]==L[x] && L[x]!=1 && H[x]!=n;
        freedom+=H[x]-L[x];
    }
    wide=freedom>.43*n*n;
    cheap.c=LLONG_MAX;
    for(float& x:noise)x=-logf(-logf(min(uniform01(),.9999999f)));
}

/** 独立验证排列、窗口、依赖与增量维护结果。 */
bool legal(const Route& s) {
    int pos[N]={};
    for(int i=1;i<=n;i++) {
        int x=s.a[i];
        if(x<1 || x>n || pos[x] || i<L[x] || i>H[x])return false;
        pos[x]=i;
    }
    for(int i=1;i<=n;i++)for(int y:out[i])if(pos[i]>=pos[y])return false;
    Route t=s;t.count();
    return s.c==t.c && s.g==t.g && s.e==t.e;
}

double priorityPath[2][N];

/** 参数化最长路近似计算有向链的最高密度前缀。 */
void pathPricing(bool rev) {
    for(int k=0;k<=512;k++) {
        double f[N]={};
        for(int i=0;i<n;i++) {
            int x=topo[rev?i:n-1-i];
            double r=0;
            for(int y:rev?in[x]:out[x])r=max(r,f[y]);
            double a=rev?O[x]:5.*P[x],b=rev?5.*P[x]:O[x];
            f[x]=r+512*a-k*(a+b);
            if(f[x]>=0)priorityPath[rev][x]=k/512.;
        }
    }
}

/** 正反向构造，在最早饱和的截止日前选择可执行任务。 */
void construct(bool rev,int mode) {
    int lb[N],ub[N],cnt[N]={},deg[N];
    bool used[N]={};
    Route t{};
    for(int i=1;i<=n;i++) {
        lb[i]=rev?n+1-H[i]:L[i];
        ub[i]=rev?n+1-L[i]:H[i];
        ++cnt[ub[i]];
        deg[i]=int(rev?out[i].size():in[i].size());
    }
    int last=0;
    for(int k=1;k<=n;k++) {
        int end=k,space=1;
        while(end<n && (space-=cnt[end])>0)++end,++space;
        int x=0;
        double top=-1e100;
        for(int y=1;y<=n;y++)if(!used[y] && !deg[y] && lb[y]<=k && ub[y]<=end) {
            int i=rev?y:last,j=rev?last:y;
            double ratio=double(P[y])/(P[y]+O[y]*.2)*(rev?-1:1);
            double edge=(S[i][j]-.000002*(Q+85000.*n)*R[i][j])*1e-5;
            double val;
            if(mode==0)val=ratio;
            else if(mode==1)val=-ub[y]+.5*ratio;
            else if(mode==2)val=edge+ratio*1.45;
            else if(mode==3)val=edge;
            else if(mode==4)val=rev?y:-y;
            else if(mode==5)val=priorityPath[rev][y]+.001*ratio;
            else val=priorityPath[rev][y]+edge*(mode==6?.075:.37);
            if(val>top)top=val,x=y;
        }
        if(!x)return;
        t.a[rev?n+1-k:k]=last=x;
        used[x]=true;--cnt[ub[x]];
        for(int y:rev?in[x]:out[x])--deg[y];
    }
    t.count();keep(t);
}

unsigned exactVisits;
bool exactExpired;

/** 小规模实例枚举可行拓扑序，截止时终止整个递归。 */
void exact(int k,ll c,int len,bitset<N> used) {
    if(c>B || exactExpired)return;
    if(!(++exactVisits&16383) && seconds()>=deadline-.004) {
        exactExpired=true;
        return;
    }
    if(k>n) {cur.count();keep(cur);return;}
    for(int i=1;i<=n;i++)if(!used[i] && L[i]<=k && H[i]>=k && (before[i]&~used).none()) {
        cur.a[k]=i;used[i]=1;
        exact(k+1,c+1LL*len*P[i],len+O[i],used);
        used[i]=0;
    }
}

/** 用子集费用动态规划寻找小规模预算内首解。 */
void minimumDP() {
    int size=1<<n;
    vector<ll> d(size,LLONG_MAX);
    vector<int> parent(size),sum(size);
    d[0]=c0;
    for(int s=1;s<size;s++)sum[s]=sum[s&(s-1)]+O[1+__builtin_ctz(s)];
    int need[N]={};
    for(int i=1;i<=n;i++)need[i]=int(before[i].to_ulong()>>1);
    for(int s=0;s<size;s++)if(d[s]<=B) {
        if(!(s&4095) && seconds()>=deadline-.004)return;
        int k=__builtin_popcount(s)+1;
        for(int rem=(size-1)^s;rem;rem&=rem-1) {
            int i=__builtin_ctz(rem)+1;
            if((need[i]&~s) || k<L[i] || k>H[i])continue;
            int t=s|(1<<(i-1));
            ll z=d[s]+ll(sum[s])*P[i];
            if(z<d[t])d[t]=z,parent[t]=i;
        }
    }
    if(d.back()<=B) {
        int t=size-1;
        for(int i=n;i>0;i--)cur.a[i]=parent[t],t^=1<<(parent[t]-1);
        cur.count();keep(cur);
    }
}

constexpr int K=24;
struct List {int size,to[K];};
List go[N],backTo[N];
float loss[N][N],original[N][N];
double scale,slope,mult=1,price;
int quality;

/** 对弧做行列减价，估计断开端口的机会成本，并生成双向候选表。 */
void market(const Route& t) {
    static float kernel[N][N],score[N][N];
    int cnt=0;
    double sum=0,sq=0;
    quality=max(1,t.g);
    for(int i=0;i<=n;i++)for(int j=0;j<=n;j++) {
        bool ok=!i?j && L[j]==1:!j?H[i]==n:
            i!=j && L[i]+1<=H[j] && H[i]+1>=L[j] &&
            !before[i][j] && (after[i]&before[j]).none();
        float w=float(S[i][j]-.000002*quality*R[i][j]);
        score[i][j]=ok?w:NEG;
        if(ok && i && j)++cnt,sum+=w,sq+=double(w)*w;
    }
    cnt=max(1,cnt);
    double mean=double(t.u[n])*t.v[n]/n/n;
    scale=max({10.,sqrt(max(0.,sq/cnt-pow(sum/cnt,2))),quality*mean*3/B});
    slope=quality/scale/B;
    if(repair)scale=1e30,slope=1/max(1.,mean);
    float row[N]={},col[N]={},maxRow[N]={};
    for(int i=0;i<=n;i++) {
        float high=NEG;
        for(int j=0;j<=n;j++)if(score[i][j]>NEG/2) {
            float cost=0;
            if(i && j) {
                int a=t.pos[i],b=t.pos[j],l=min(a,b),r=max(a,b)-1;
                auto delta=[&](int h) {
                    ll u=t.u[h],v=t.v[h];
                    return (u-t.u[a])*P[i]-(v-t.v[a])*O[i]
                         +(u-t.u[b])*P[j]-(v-t.v[b])*O[j];
                };
                ll d=min({delta(l),delta(r),delta((l+r)/2)});
                if(a>b)d+=1LL*O[i]*P[j]-1LL*O[j]*P[i];
                cost=float(clamp(d*slope,-.18,1.65)+(wide?.0016:.005)*abs(b-a-1));
            }
            score[i][j]=float(score[i][j]/scale)-cost;
            high=max(high,score[i][j]);
        }
        maxRow[i]=high;
        for(int j=0;j<=n;j++) {
            float d=(score[i][j]-high)*8;
            kernel[i][j]=d<-30?0:expf(d);
        }
        col[i]=1;
    }
    for(int k=0;k<9;k++) {
        float tmp[N]={};
        for(int i=0;i<=n;i++) {
            float z=0;
            for(int j=0;j<=n;j++)z+=kernel[i][j]*col[j];
            row[i]=1/max(z,1e-19f);
            for(int j=0;j<=n;j++)tmp[j]+=kernel[i][j]*row[i];
        }
        for(int j=0;j<=n;j++)col[j]=1/max(tmp[j],1e-19f);
    }
    for(int i=0;i<=n;i++) {
        row[i]=maxRow[i]-.125f*logf(row[i]);
        col[i]=-.125f*logf(col[i]);
    }
    for(int i=0;i<=n;i++)for(int j=0;j<=n;j++) {
        loss[i][j]=original[i][j]=repair?0:
            float(row[i]+col[j]-(S[i][j]-.000002*quality*R[i][j])/scale);
        score[i][j]-=row[i]+col[j];
    }
    for(int x=0;x<=n;x++)for(int rev=0;rev<2;rev++) {
        pair<float,int> rank[N];
        List& list=rev?backTo[x]:go[x];
        int k=0;
        for(int y=0;y<=n;y++) {
            float z=rev?score[y][x]:score[x][y];
            if(z>NEG/2)rank[k++]={-z,y};
        }
        list.size=min(k,K);
        partial_sort(rank,rank+list.size,rank+k);
        for(int i=0;i<list.size;i++)list.to[i]=rank[i].second;
    }
}

/** 两段交叉费用是产出和单价两个前缀向量的叉积。 */
inline ll cross(const Route& s,int i,int j,int k) {
    return 1LL*(s.u[k]-s.u[j])*(s.v[j]-s.v[i])
          -1LL*(s.v[k]-s.v[j])*(s.u[j]-s.u[i]);
}

// 三切口旋转与任意长度四切口交换共享一种表示。
// 原次序 A B C 变成 C B A，各段内部不变。
struct Move {
    int a,b,c,d;
#if PAIR_PROPOSAL
    // kind=0: original block move; kind=1: extract a,b and insert after c.
    // The payload is positional in the immutable parent route of this Arc.
    int kind=0;
#endif

    inline ll charge(const Route& t) const {
#if PAIR_PROPOSAL
        if(kind) {
            int x=t.a[a],y=t.a[b];
            auto shift=[&](int p,int z) {
                return 1LL*(t.u[c]-t.u[p])*P[z]
                     -1LL*(t.v[c]-t.v[p])*O[z];
            };
            ll fix=1LL*O[x]*P[y]-1LL*O[y]*P[x];
            return shift(a,x)+shift(b,y)+fix*(1+(a<b)-(c<b)-(c>=a));
        }
#endif
        return 1LL*(t.u[d]-t.u[b])*(t.v[c]-t.v[a])
              -1LL*(t.v[d]-t.v[b])*(t.u[c]-t.u[a]);
    }

    /** 检查跨段依赖和每段的统一位置偏移。 */
    bool ok(const Route& t) const {
#if PAIR_PROPOSAL
        if(kind) {
            if(a<1 || a>n || b<1 || b>n || abs(a-b)<2 ||
               c<0 || c>n || c==a || c==b || c+1==a || c+1==b)return false;
            int x=t.a[a],y=t.a[b],q=c+1-(c>=a)-(c>=b);
            if(q<L[x] || q>H[x] || q+1<L[y] || q+1>H[y])return false;
            auto where=[&](int z) {
                if(z==x)return q;
                if(z==y)return q+1;
                int k=t.pos[z];
                return k-(k>a)-(k>b)+2*(k>c);
            };
            // All other tasks retain their mutual order.
            for(int z:in[x])if(where(z)>=q)return false;
            for(int z:out[x])if(where(z)<=q)return false;
            for(int z:in[y])if(where(z)>=q+1)return false;
            for(int z:out[y])if(where(z)<=q+1)return false;
            if(openWindows<n)for(int k=min({a,b,c+1});k<=max({a,b,c});k++) {
                int z=t.a[k],p=where(z);
                if(p<L[z] || p>H[z])return false;
            }
            return true;
        }
#endif
        if(b==c) {
            bool left=b-a<=d-c;
            if(left || openWindows!=n)
                for(int i=a+1;i<=b;i++) {
                    int x=t.a[i];
                    if(H[x]<i+d-c)return false;
                    if(left)for(int y:out[x])if(t.pos[y]>b && t.pos[y]<=d)return false;
                }
            if(!left || openWindows!=n)
                for(int i=c+1;i<=d;i++) {
                    int x=t.a[i];
                    if(L[x]>i-b+a)return false;
                    if(!left)for(int y:in[x])if(t.pos[y]>a && t.pos[y]<=c)return false;
                }
        } else {
            for(int i=a+1;i<=b;i++) {
                int x=t.a[i];
                if(H[x]<i+d-b)return false;
                for(int y:out[x])if(t.pos[y]>b && t.pos[y]<=d)return false;
            }
            for(int i=c+1;i<=d;i++) {
                int x=t.a[i];
                if(L[x]>i-c+a)return false;
                for(int y:in[x])if(t.pos[y]>a && t.pos[y]<=c)return false;
            }
            int shift=d-c-b+a;
            if(shift>0) {
                for(int i=b+1;i<=c;i++)if(i+shift>H[t.a[i]])return false;
            } else if(shift<0) {
                for(int i=b+1;i<=c;i++)if(i+shift<L[t.a[i]])return false;
            }
        }
        return true;
    }

    template<class F> inline void arcs(F f) const {
#if PAIR_PROPOSAL
        if(kind) {
            // old l->x,x->r,u->y,y->v,b->c becomes
            //     l->r,u->v,b->x,x->y,y->c (five distinct cut positions).
            f(a-1,a);f(b-1,b);f(c,a-1);f(a,b-1);f(b,c);
            return;
        }
#endif
        f(a,c);f(b,d);f(d,b==c?a:b);
        if(b!=c)f(c,a);
    }

    /** 更新受影响的弧和费用，再执行实际的块置换。 */
    void play(Route& t) const {
        t.c+=charge(t);
        arcs([&](int i,int j) {
            int x=t.a[i],y=t.a[i+1],z=t.a[j+1];
            t.g+=S[x][z]-S[x][y];t.e+=R[x][z]-R[x][y];
        });
#if PAIR_PROPOSAL
        if(kind) {
            int x=t.a[a],y=t.a[b];
            int first=min({a,b,c+1}),last=max({a,b,c});
            int temp[N],size=0;
            for(int k=first-1;k<=last;k++) {
                if(k>=first && k!=a && k!=b)temp[size++]=t.a[k];
                if(k==c)temp[size++]=x,temp[size++]=y;
            }
            memcpy(t.a+first,temp,(last-first+1)*sizeof(int));
            t.rebuild(first,last);
#ifdef CHECK
            if(size!=last-first+1 || !legal(t))abort();
#endif
            return;
        }
#endif
        if(b==c)rotate(t.a+a+1,t.a+b+1,t.a+d+1);
        else if(b-a==d-c)swap_ranges(t.a+a+1,t.a+b+1,t.a+c+1);
        else {
            int temp[N];
            int ka=b-a,kb=c-b,kc=d-c;
            memcpy(temp,t.a+c+1,kc*sizeof(int));
            memcpy(temp+kc,t.a+b+1,kb*sizeof(int));
            memcpy(temp+kc+kb,t.a+a+1,ka*sizeof(int));
            memcpy(t.a+a+1,temp,(d-a)*sizeof(int));
        }
        t.rebuild(a+1,d);
#ifdef CHECK
        if(!legal(t))abort();
#endif
    }
};

constexpr int Width=4,Limit=32;
struct Arc {
    Move move;
    float key,gain;
    int port;
};
struct Node {
    Route t;
    Arc next[Width];
    int root;
    float gain;
} node[Limit];

unsigned removed[N][N],lineage[Limit];
int previous[N];
float heat,credit;
int radius,band,thin,cap,active;
bool farStep,hot;
float target;
Arc answer;
int winner;
int splitRate;

struct Search {
    const Route& t;
    Node& state;
    int h;
    Search(const Route& t,Node& state,int h):t(t),state(state),h(h) {}
    struct Side {float prev,to,from;int u,v;};
    Side side[N];
    unsigned char ready[N];
    short lo[N],hi[N];
    int low,high,count=0;
    float base,threshold=NEG,amp=.033f+.58f*heat;
    unsigned mask;

    inline float old(int i) const {return loss[t.a[i]][t.a[i+1]];}

    /** 复用相对根切口的弧代价和两个前缀差。 */
    inline Side& use(int i) {
        if(!(ready[i]&1)) {
            ready[i]|=1;
            side[i]={old(i),loss[t.a[h]][t.a[i+1]],loss[t.a[i]][t.a[h+1]],
                     t.u[i]-t.u[h],t.v[i]-t.v[h]};
        }
        return side[i];
    }

    inline const Side& nearby(int i) {
        if(i<low || i>high) {
            if(i<low)low=i;else high=i;
            side[i]={old(i),loss[t.a[h]][t.a[i+1]],loss[t.a[i]][t.a[h+1]],
                     t.u[i]-t.u[h],t.v[i]-t.v[h]};
        }
        return side[i];
    }

    /** 每个分支保留少量具有不同后续修复机会的移动。 */
    inline void store(Move move,float key,float gain,int port) {
        auto a=state.next;
        int k=min(count,Width-1);
        while(k && a[k-1].key<key)a[k]=a[k-1],--k;
        a[k]={move,key,gain,port};
        if(count<Width)++count;
        if(count==Width)threshold=a[Width-1].key;
    }

    /** 枚举三切口旋转，允许下一层继续修复最昂贵的新接缝。 */
    template<bool checked>
    [[gnu::always_inline]] inline void triangle(int i,int j,const Side& u,const Side& v) {
        float x=u.to,y=loss[t.a[i]][t.a[j+1]],z=v.from;
        ll dc=1LL*v.u*u.v-1LL*v.v*u.u;
        float gain=base+u.prev+v.prev-x-y-z-float(dc*price);
        float close=gain+(hot?heat*gumbel():0);
        float worst=max({0.f,x,y,z});
        float key=gain+credit*worst+amp*gumbel();
        if(close<=answer.key && key<=threshold)return;
        int a=t.a[h],b=t.a[i],c=t.a[j];
        bool undo=(removed[a][t.a[i+1]]|removed[b][t.a[j+1]]|
                   removed[c][t.a[h+1]])&mask;
        if(undo && (gain<=.00001f || close<=answer.key))return;
        Move move=h<i?(i<j?Move{h,i,i,j}:Move{j,h,h,i}):Move{i,j,j,h};
        if(!checked && !move.ok(t))return;
        if(close>answer.key) {
            winner=active;answer={move,close,gain,0};threshold=-NEG;
        }
        if(!undo && key>threshold)store(move,key,gain,x==worst?a:y==worst?b:c);
    }

    /** 完整四切口交换，两个交叉的端口对共同决定收益。 */
    template<bool checked>
    inline void four(int a,int b,int c,int d) {
        int x=t.a[a],y=t.a[b],u=t.a[c],v=t.a[d];
        float w0=loss[x][t.a[c+1]],w1=loss[y][t.a[d+1]];
        float w2=loss[u][t.a[a+1]],w3=loss[v][t.a[b+1]];
        Move move{a,b,c,d};
        float gain=state.gain+old(a)+old(b)+old(c)+old(d)
                  -w0-w1-w2-w3-float(move.charge(t)*price);
        float close=gain+(hot?heat*gumbel():0);
        float worst=max(max(w0,w1),max(w2,w3));
        float key=gain+credit*max(0.f,worst)+amp*gumbel();
        if(close<=answer.key && key<=threshold)return;
        bool undo=(removed[x][t.a[c+1]]|removed[y][t.a[d+1]]|
                   removed[u][t.a[a+1]]|removed[v][t.a[b+1]])&mask;
        if(undo && (gain<=.00001f || close<=answer.key))return;
        if(!checked && !move.ok(t))return;
        if(close>answer.key) {
            winner=active;answer={move,close,gain,0};threshold=-NEG;
        }
        if(!undo && key>threshold)
            store(move,key,gain,worst==w0?x:worst==w1?y:worst==w2?u:v);
    }

    inline void bridge(int a,int c,int len) {
        int b=a+len,d=c+len;
        if(a<0 || d>n || b>=c)return;
        if(H[t.a[a+1]]<=c || L[t.a[c+1]]>a+1)return;
        four<false>(a,b,c,d);
    }

#if PAIR_PROPOSAL
    // The five-arc move is ranked and accepted exactly like triangle/four.
    // No secondary annealing decision, nested tree or temporary trajectory.
    inline void pairCandidate(int x,int y,int gap) {
        if(!x || !y)return;
        int i=t.pos[x],j=t.pos[y];
        if(abs(i-j)<2 || gap==i || gap==j || gap+1==i || gap+1==j)return;
        int q=gap+1-(gap>=i)-(gap>=j);
        if(q<L[x] || q>H[x] || q+1<L[y] || q+1>H[y])return;
        Move move{i,j,gap,0,1};
        float gain=state.gain-float(move.charge(t)*price),worst=0;
        int port=t.a[gap];
        unsigned undo=0;
        move.arcs([&](int a,int b) {
            int u=t.a[a],v=t.a[b+1];
            float w=loss[u][v];
            gain+=old(a)-w;
            if(w>worst)worst=w,port=u;
            undo|=removed[u][v]&mask;
        });
        float close=gain+(hot?heat*gumbel():0);
        float key=gain+credit*worst+amp*gumbel();
        if(close<=answer.key && key<=threshold)return;
        if(undo && (gain<=.00001f || close<=answer.key))return;
        if(!move.ok(t))return;
        if(close>answer.key) {
            winner=active;answer={move,close,gain,0};threshold=-NEG;
        }
        if(!undo && key>threshold)store(move,key,gain,port);
    }

    void pairProposals() {
        auto trial=[&](int x,int y) {
            if(!x || !y || abs(t.pos[x]-t.pos[y])<2)return;
            for(int k=0;k<min(PAIR_GAPS,go[y].size);k++) {
                int z=go[y].to[k];
                pairCandidate(x,y,z?t.pos[z]-1:n);
            }
            for(int k=0;k<min(PAIR_GAPS,backTo[x].size);k++)
                pairCandidate(x,y,t.pos[backTo[x].to[k]]);
            pairCandidate(x,y,(t.pos[x]+t.pos[y])/2);
        };
        int x=t.a[h],y=t.a[h+1];
        for(int k=0;k<min(PAIR_MATES,go[x].size);k++)trial(x,go[x].to[k]);
        for(int k=0;k<min(PAIR_MATES,backTo[y].size);k++)trial(backTo[y].to[k],y);
    }
#endif

    /** 连续扩张两段，遇到首个不可跨越的任务就截断。 */
    template<bool rev,bool center> void local() {
        static unsigned stamp,blocked[N];
        int bound=n;
        ++stamp;
        int size=(rev || center)?h:n-h;
        for(int q=1;q<=size;q++) {
            int k=(rev || center)?h-q+1:h+q;
            int x=t.a[k];
            bound=min(bound,rev?k-L[x]:H[x]-k);
            if(!bound)break;
            for(int y:rev?in[x]:out[x])blocked[y]=stamp;
            int range=center?n-h:size-q;
            range=min({range,bound,q<=thin?n:q<=radius?radius:thin});
            int fixed=rev || center?h-q:h+q;
            const Side& e=nearby(fixed);
            for(int r=1;r<=range;r++) {
                int j=center?h+r:rev?h-q-r+1:h+q+r;
                int y=t.a[j];
                if((rev?H[y]-j:j-L[y])<q || blocked[y]==stamp)break;
                int other=rev?j-1:j;
                const Side& f=nearby(other);
                if(rev || center)triangle<true>(other,fixed,f,e);
                else triangle<true>(fixed,other,e,f);
            }
            if(q>=radius && thin==0)break;
        }
    }

    inline int cut(int y) const {return y?t.pos[y]-1:n;}

    /** 缓存旋转中心两侧任务最早和最晚能到达的位置。 */
    inline bool possible(int a,int b,int c) {
        if(!(ready[b]&2)) {
            int x=t.a[b],y=t.a[b+1],l=L[y]-1,r=H[x];
            for(int z:in[y])l=max(l,t.pos[z]);
            for(int z:out[x])r=min(r,t.pos[z]-1);
            lo[b]=short(l);hi[b]=short(r);ready[b]|=2;
        }
        return a>=lo[b] && c<=hi[b];
    }

    inline void extra(int i,int j) {
        if(unsigned(i)>unsigned(n) || unsigned(j)>unsigned(n))return;
        if(abs(i-h)<=radius && abs(j-h)<=radius)return;
        int a,b,c;
        if(i>h && j>i)a=h,b=i,c=j;
        else if(j<h && i>h)a=j,b=h,c=i;
        else if(i<j && j<h)a=i,b=j,c=h;
        else return;
        if(m*3>=n && !possible(a,b,c))return;
        triangle<false>(i,j,use(i),use(j));
    }

    /** 从双向候选表挑选替换后净代价较低的远端切口。 */
    template<bool rev> int wing(int *v,int k) {
        List& p=rev?backTo[t.a[h+1]]:go[t.a[h]];
        pair<float,int> q[K];
        int last=0;
        for(int j=0;j<p.size;j++) {
            int x=p.to[j],i=rev?t.pos[x]:cut(x);
            if(i==h)continue;
            Side& a=use(i);
            float d=(rev?a.from:a.to)-a.prev*.68f+.0018f*abs(i-h)+.01f*j;
            q[last++]={d,i};
        }
        k=min(k,last);
        if(last>k)nth_element(q,q+k,q+last);
        for(int i=0;i<k;i++)v[i]=q[i].second;
        return k;
    }

    void remote() {
        int l[K],r[K];
        int k=active?5:7;
        int nl=wing<false>(l,k),nr=wing<true>(r,k);
        for(int a=0;a<nl;a++) {
            int i=l[a];
            for(int b=0;b<nr;b++)extra(i,r[b]);
            List& adj=go[t.a[i]];
            for(int b=0;b<min(9,adj.size);b++)extra(i,cut(adj.to[b]));
            for(int z=1;z<=5;z++)extra(i,i+z),extra(i,h-z);
        }
        for(int b=0;b<nr;b++) {
            int j=r[b];
            List& adj=backTo[t.a[j+1]];
            for(int a=0;a<min(9,adj.size);a++)extra(t.pos[adj.to[a]],j);
            for(int z=1;z<=5;z++)extra(j-z,j),extra(h+z,j);
        }
    }

    // 新机制一：先交换两条弧形成暂时分离的子环。
    // 固定子环的两个切口 a,c，再联合寻找交叉切口 b,d。
    // 中间无需构造可行排列，因此能一次跨过普通旋转的障碍。
    template<bool rev> void split(int a,int c) {
        int w=c-a;
        if(w<2 || c>=n)return;
        auto task=[&](int i){return t.a[rev?n+1-i:i];};
        auto pos=[&](int x){return rev?n+1-t.pos[x]:t.pos[x];};
        auto early=[&](int i,int x){return rev?H[x]-(n+1-i):i-L[x];};
        auto late=[&](int i,int x){return rev?n+1-i-L[x]:H[x]-i;};

        // C 整体左移 w 位。依赖和窗口共同限制其最大长度。
        int ext=min(n-c,5+190/w);
        ext=min(ext,active?20:35);
        int right=0;
        for(int z=1;z<=ext;z++) {
            int i=c+z,x=task(i);
            if(early(i,x)<w)break;
            bool fail=false;
            for(int y:rev?out[x]:in[x]) {
                int p=pos(y);
                if(p>a && p<=c){fail=true;break;}
            }
            if(fail)break;
            right=z;
        }
        if(!right)return;

        int slack[N],bound=n;
        for(int i=a+1;i<c;i++) {
            int x=task(i);
            slack[i]=bound=min(bound,late(i,x));
        }
        int first=n+1,leftSlack=n,rightSlack=n;
        for(int b=c-1;b>a;b--) {
            int i=b+1,x=task(i);
            leftSlack=min(leftSlack,early(i,x));
            rightSlack=min(rightSlack,late(i,x));
            for(int y:rev?out[x]:in[x]) {
                int p=pos(y);
                if(p>a)first=min(first,p);
            }
            // B 内任务的所有区间内前驱都必须留在 B。
            if(first<=b)continue;
            int lo=max(1,b-a-leftSlack);
            int hi=min({right,slack[b]-(c-b),b-a+rightSlack});
            for(int z=lo;z<=hi;z++) {
                int d=c+z;
                if constexpr(rev)four<true>(n-d,n-c,n-b,n-a);
                else four<true>(a,b,c,d);
            }
        }
    }

    /** 按两条对接弧的联合代价选择子环，同时保留随机探索。 */
    void doubleExchange() {
        int span=active?12+pick(15):17+pick(27);
        int pivot=-1,second=-1;
        float high=NEG,next=NEG;
        float temp=.13f+heat*.67f;
        auto consider=[&](int i) {
            int a=min(i,h),c=max(i,h);
            if(c-a<2 || c-a>96 || (a==0 && c==n))return;
            if(before[t.a[c]][t.a[a+1]])return;
            bool right=c<n && L[t.a[c+1]]<=a+1;
            bool left=a>0 && H[t.a[a]]>=c;
            if(!right && !left)return;
            Side& e=use(i);
            float z=e.prev-e.to-e.from+.44f*max({0.f,e.to,e.from})
                   -.005f*(c-a)+temp*gumbel();
            if(z>high)second=pivot,next=high,pivot=i,high=z;
            else if(z>next && i!=pivot)next=z,second=i;
        };
        for(int i=max(0,h-span);i<=min(n,h+span);i++)consider(i);
        if(!active || farStep) {
            List& l=go[t.a[h]];
            List& r=backTo[t.a[h+1]];
            for(int j=0;j<min(7,l.size);j++)consider(cut(l.to[j]));
            for(int j=0;j<min(7,r.size);j++)consider(t.pos[r.to[j]]);
        }
        auto expand=[&](int i) {
            if(i<0)return;
            int a=min(h,i),c=max(h,i);
            split<false>(a,c);
            split<true>(n-c,n-a);
        };
        expand(pivot);
        if(!active && second!=pivot && !pick(3))expand(second);
    }

    /** 组合三切口、子环重接和固定槽交换三类邻域。 */
    void enumerate() {
        for(Arc& a:state.next)a.key=NEG;
        threshold=active+1<cap?-.930001f-heat*8:-NEG;
        low=high=h;
        mask=lineage[active];
        base=state.gain+old(h);
        local<false,false>();local<true,false>();local<false,true>();
        bool dual=pick(100)<(active?splitRate/2:splitRate);
        if(farStep || dual) {
            memset(ready,0,n+1);
            if(low<h)memset(ready+low,1,h-low);
            if(high>h)memset(ready+h+1,1,high-h);
            if(farStep)remote();
            if(dual)doubleExchange();
        }
        if(band) {
            int size=pinned && !active?3:2;
            for(int i=max(0,h-band);i<=min(n,h+band);i++) {
                int a=min(h,i),c=max(h,i);
                for(int len=1;len<=size;len++)bridge(a,c,len),bridge(a-len,c-len,len);
            }
            List& p=go[t.a[h]];
            for(int i=0;i<min(8,p.size);i++) {
                int j=cut(p.to[i]),a=min(h,j),c=max(h,j);
                bridge(a,c,1);bridge(a-1,c-1,1);
            }
        }
#if PAIR_PROPOSAL
        if(!repair && !hot && !active && !pick(PAIR_RATE))pairProposals();
#endif
    }
};

/** 最佳优先展开未修复的接缝，每条分支独立继承禁忌弧。 */
bool tree(int h,int depth) {
    cap=depth;
    node[0].root=cur.a[h];
    node[0].gain=0;
    target=heat*(hot?gumbel():logf(uniform01()));
    answer.key=target;
    noiseIndex=static_cast<unsigned short>(rnd());
    // Up to five original arcs are removed by each pair proposal.
#if PAIR_PROPOSAL
    int undoX[5*Limit],undoY[5*Limit],size=0;
#else
    int undoX[4*Limit],undoY[4*Limit],size=0;
#endif
    for(active=0;active<cap;active++) {
        Node& u=node[active];
        const Route& route=active?u.t:cur;
        Search s{route,u,route.pos[u.root]};
        s.enumerate();
        if(answer.key>target || active+1==cap)break;
        float priority=NEG;
        int parent=-1;
        for(int i=0;i<=active;i++)if(node[i].next[0].key>priority)
            priority=node[i].next[0].key,parent=i;
        if(parent<0 || priority<-.93f-heat*8)break;
        Node& p=node[parent];
        Arc v=p.next[0];
        for(int i=1;i<Width;i++)p.next[i-1]=p.next[i];
        p.next[Width-1].key=NEG;
        Node& child=node[active+1];
        const Route& source=parent?p.t:cur;
        child.t=source;child.root=v.port;child.gain=v.gain;
        unsigned bit=1u<<(active+1);
        lineage[active+1]=lineage[parent]|bit;
        v.move.arcs([&](int i,int) {
            int x=source.a[i],y=source.a[i+1];
            removed[x][y]|=bit;
            undoX[size]=x;undoY[size]=y;++size;
        });
        v.move.play(child.t);
        keep(child.t);
    }
    for(int i=0;i<size;i++)removed[undoX[i]][undoY[i]]=0;
    if(answer.key<=target)return false;
    if(winner)cur=node[winner].t;
    answer.move.play(cur);
    keep(cur);
    return true;
}

namespace Weave {
// 同一网格坐标对应相同的前缀集合，只有末任务影响下一条接缝。
// 两条队列各自保序，允许在一次转移中跨越原排列中的多段障碍。
constexpr double Bad=-1e90;
mt19937 engine(15485917u);

inline int draw(int k) {return int((U64(engine())*k)>>32);}
inline float jitter() {return noise[engine()&65535];}

struct Chain {
    int k,x[N],need[N],sum[N];

    /** 清空队列，并记录区间左侧的固定任务。 */
    void reset(int left) {
        k=0;x[0]=left;sum[0]=0;
    }

    /** 插入一个任务，维护该队列的累计输出量。 */
    void add(int y) {
        x[++k]=y;
        sum[k]=sum[k-1]+O[y];
    }
} first,second;

int indexOf[N];
unsigned char direction[(N/2+2)*(N/2+2)];
double rowA[N],rowB[N];

/** 每个任务只需记录另一队列中最晚的前驱。 */
bool dependencies(const Route& t,int l,int r) {
    for(int i=1;i<=first.k;i++)indexOf[first.x[i]]=i;
    for(int i=1;i<=second.k;i++)indexOf[second.x[i]]=-i;
    for(int side=0;side<2;side++) {
        Chain& c=side?second:first;
        for(int i=1;i<=c.k;i++) {
            int x=c.x[i],need=0;
            for(int y:in[x]) {
                int p=t.pos[y];
                if(p<l)continue;
                if(p>r)return false;
                int j=side?-indexOf[y]:indexOf[y];
                if(j>=i)return false;
                if(j<0)need=max(need,-j);
            }
            c.need[i]=need;
        }
    }
    return true;
}

/** 两行滚动求最优交织，seal 指定第一队列中不可拆开的接缝。 */
template<bool feeOnly>
bool align(const Route& t,Route& result,int l,int r,int seal,double mu) {
    const Chain& a=first;
    const Chain& b=second;
    if(a.k+b.k!=r-l+1 || !dependencies(t,l,r))return false;
    int stride=b.k+1;
    auto edge=[](int x,int y)->double {
        if constexpr(feeOnly)return 0.;
        else return -original[x][y];
    };
    if constexpr(feeOnly)mu=1.;
    for(int i=0;i<=a.k;i++) {
        int x=a.x[i];
        for(int j=0;j<=b.k;j++) {
            if(!i && !j) {
                rowA[0]=rowB[0]=0;
                continue;
            }
            int y=b.x[j],p=l+i+j-1;
            double va=Bad,vb=Bad;
            unsigned char bits=0;
            if(i && j>=a.need[i] && L[x]<=p && p<=H[x]) {
                double u=rowA[j]+edge(a.x[i-1],x);
                double v=rowB[j]+edge(y,x);
                if(v>u)u=v,bits|=1;
                va=u-mu*(a.sum[i-1]+b.sum[j])*P[x];
            }
            if(j && i!=seal && i>=b.need[j] && L[y]<=p && p<=H[y]) {
                double u=rowA[j-1]+edge(x,y);
                double v=rowB[j-1]+edge(b.x[j-1],y);
                if(v>u)u=v,bits|=2;
                vb=u-mu*(a.sum[i]+b.sum[j-1])*P[y];
            }
            rowA[j]=va;
            rowB[j]=vb;
            direction[i*stride+j]=bits;
        }
    }
    int i=a.k,j=b.k;
    int right=t.a[r+1];
    double va=rowA[j]+edge(a.x[i],right);
    double vb=rowB[j]+edge(b.x[j],right);
    if(max(va,vb)<Bad/2)return false;
    int side=vb>va;
    result=t;
    for(int p=r;p>=l;p--) {
        int prev=(direction[i*stride+j]>>side)&1;
        if(side) {
            if(!j)return false;
            result.a[p]=b.x[j--];
        } else {
            if(!i)return false;
            result.a[p]=a.x[i--];
        }
        side=prev;
    }
    if(i || j)return false;
    result.count();
    return true;
}

/** 强制连接 x 到 y，把必须提前和必须推迟的任务放在接缝两侧。 */
bool anchored(const Route& t,Route& result,int x,int y,double mu) {
    int px=t.pos[x],py=t.pos[y];
    int a=min(px,py),b=max(px,py);
    if(x==y || px+1==py || before[x][y])return false;
    if(max(L[x],L[y]-1)>min(H[x],H[y]-1))return false;
    bitset<N> pre=before[x]|before[y],post=after[x]|after[y];
    pre.reset(x);post.reset(y);
    if((pre&post).any())return false;

    // 携带原路径中价格较低的短接缝，减少远距离重排的破坏。
    int low=a,high=b;
    int bonded=draw(4);
    for(int i=px-1;i>=1 && px-i<=bonded;i--) {
        int z=t.a[i];
        if(z==y || post[z] || before[z][y])break;
        if(original[z][t.a[i+1]]>.35f+.13f*jitter())break;
        pre.set(z);
        pre|=before[z];
        low=min(low,i);
    }
    bonded=draw(4);
    for(int i=py+1;i<=n && i-py<=bonded;i++) {
        int z=t.a[i];
        if(z==x || pre[z] || after[z][x])break;
        if(original[t.a[i-1]][z]>.35f+.13f*jitter())break;
        post.set(z);
        post|=after[z];
        high=max(high,i);
    }
    if(pre[x] || pre[y] || post[x] || post[y] || (pre&post).any())return false;

    bool mobile=draw(2);
    int pad=4+draw(23);
    if(mobile && !draw(4))pad+=draw(64);
    int l=max(1,low-pad),r=min(n,high+pad);
    first.reset(t.a[l-1]);
    second.reset(t.a[l-1]);

    // 一种分拆保留外侧骨架，另一种允许锚点沿骨架自由滑动。
    for(int p=l;p<=r;p++) {
        int z=t.a[p];
        if(z==x || z==y)continue;
        bool inside=p>=low && p<=high;
        if((inside && pre[z]) || (!mobile && p<low))first.add(z);
        else if((inside && post[z]) || (!mobile && p>high))continue;
        else second.add(z);
    }
    first.add(x);
    int seal=first.k;
    first.add(y);
    for(int p=l;p<=r;p++) {
        int z=t.a[p];
        if(z==x || z==y)continue;
        if((p>=low && p<=high && post[z]) || (!mobile && p>high))
            first.add(z);
    }
    return align<false>(t,result,l,r,seal,mu);
}

/** 降费专用交织，分别尝试连续切分、祖先闭包和后继闭包。 */
void reduce(double end) {
    if(record>=0 || n<3)return;
    int order[N];
    for(int i=1;i<=n;i++)order[i]=i;
    shuffle(order+1,order+n+1,engine);
    for(int pass=0;pass<3 && record<0;pass++) {
        for(int h=1;h<=n && record<0;h++) {
            if(seconds()>=end)return;
            int x=order[h],at=cheap.pos[x];
            int l=1,r=n,mode=(pass+h)%3;
            if(mode==1)r=at;
            if(mode==2)l=at;
            if(r-l<2)continue;
            first.reset(cheap.a[l-1]);
            second.reset(cheap.a[l-1]);
            for(int i=l;i<=r;i++) {
                int y=cheap.a[i];
                bool select=mode==0?i<=at:
                    mode==1?(y==x || before[x][y]):(y==x || after[x][y]);
                if(select)first.add(y);
                else second.add(y);
            }
            if(!first.k || !second.k)continue;
            Route t;
            if(align<true>(cheap,t,l,r,-1,1.) && t.c<cheap.c && legal(t))
                keep(t);
        }
    }
}
}

namespace Mosaic {
// 大部分宽预算接续仍走单标签快速路径。
// 费用紧张时，标签携带真实费用、收益和风险，在共同后缀上比较支配关系。
constexpr int W=18,Extras=6,Pool=W+Extras,Cap=MOSAIC_LABELS;
constexpr int MaxTrace=N*Pool*Pool*Cap+8;
static_assert(MaxTrace<(1<<23));

struct Cell {
    double value;
    ll c;
    int id,last,g,e;
};
struct State {
    U64 key;
    ll tail;
    int sum,output,size;
    Cell cell[Pool*Cap];
};
struct Sample {
    int a[N];
    ll c;

    /** 仅复制用于重组的排列和总费用。 */
    void assign(const Route& t) {
        memcpy(a,t.a,(n+2)*sizeof(int));
        c=t.c;
    }
};
Sample pool[Pool],extra[Extras];
int size;
U64 salt[N];
unsigned trace[MaxTrace];
State layer[2][Pool];
double extraKey[Extras];
unsigned seen[N][N],epoch;
double spent;
int batches,hits;

/** 初始化集合指纹，保持主搜索的随机数流独立。 */
void init() {
    for(int i=1;i<=n;i++) {
        U64 z=U64(i)*0x9e3779b97f4a7c15ULL;
        z=(z^(z>>30))*0xbf58476d1ce4e5b9ULL;
        z=(z^(z>>27))*0x94d049bb133111ebULL;
        salt[i]=z^(z>>31);
    }
}

/** 采样不同阶段的轨迹，保留全局最优和扩张路径的位置。 */
inline void sample(const Route& t) {
    if(size<W-1)pool[size++].assign(t);
}

/** 从双向候选表提名未反复测试的有向接缝。 */
bool nominate(const Route& t,int& x,int& y,int center,int width) {
    float high=NEG;
    x=y=0;
    for(int z=0;z<7;z++) {
        int p=1+Weave::draw(n);
        if(z<3 && center)
            p=clamp(center+Weave::draw(2*width+1)-width,1,n);
        int a=t.a[p];
        bool rev=Weave::draw(2);
        const List& list=rev?backTo[a]:go[a];
        if(!list.size)continue;
        int rank=Weave::draw(min(list.size,Weave::draw(4)?10:K));
        int b=list.to[rank];
        if(!b)continue;
        int u=rev?b:a,v=rev?a:b;
        int i=t.pos[u],j=t.pos[v];
        if(i+1==j || i==j || (seen[u][v] && epoch-seen[u][v]<4))continue;
        float old=original[u][t.a[i+1]]+original[t.a[j-1]][v];
        float key=.63f*old-original[u][v]-.012f*rank
                  -.0024f*abs(j-i-1)+.205f*Weave::jitter();
        if(key>high)high=key,x=u,y=v;
    }
    if(!x)return false;
    seen[x][y]=epoch;
    return true;
}

/** 分区保存不同的交织结果，偶尔让优质的远距离重排启动新一轮搜索。 */
void expand(double begin,double end,bool burst,int& root,int& width) {
    fill(extraKey,extraKey+Extras,-1e80);
    if(!MOSAIC_WEAVE || n<15 || record<0)return;
    ++epoch;
    double start=seconds();
    double share=batches<10?.105:hits*7>=batches?.145:
                 hits*22>=batches?.083:.045;
    double available=(start-begin-.30*(end-begin))*share-spent;
    if(available<.00015 || start+.004>=end)return;
    double stop=min(end-.002,start+min(.0045,available));
    double beforeScore=record;
    Route base=best,proposal,kick;
    double kickKey=-1e80;
    int kickCenter=0,kickWidth=0,miss=0;
    bool tight=mult>1.0001 || double(base.c)>.999*B;
    for(int z=0;z<150;z++) {
        if(!(z&3) && seconds()>=stop)break;
        int x,y;
        if(!nominate(base,x,y,burst?root:0,width)) {
            if(++miss>=9)break;
            continue;
        }
        miss=0;
        double lambda=mult;
        if(tight) {
            int k=Weave::draw(5);
            if(k==0)lambda=1.;
            if(k==1)lambda=min(2048.,mult*1.55+.25);
        }
        if(!Weave::anchored(base,proposal,x,y,slope*lambda))continue;
        int i=base.pos[x],j=base.pos[y];
        int region=(i+j)*Extras/(2*n+1);
        double delta=(double(proposal.g-base.g)-
                      .000002*quality*(proposal.e-base.e))/scale
                      -slope*mult*(proposal.c-base.c);
        double key=delta+.047*Weave::jitter();
        if(tight && proposal.c<base.c)
            key+=min(.42,slope*mult*(base.c-proposal.c)*.12);
        bool take=proposal.c<=B && proposal.value()>record;
        if(!take && key<=extraKey[region] && delta<kickKey-.9)continue;
        if(proposal.pos[x]+1!=proposal.pos[y] || !legal(proposal))continue;
        keep(proposal);
        if(key>extraKey[region] && delta>-5.2) {
            extraKey[region]=key;
            extra[region].assign(proposal);
        }
        if(burst && delta>-2.3 && abs(i-j)>=5) {
            double q=delta+.12*Weave::jitter()+.045*log1p(abs(i-j));
            if(q>kickKey) {
                kickKey=q;kick=proposal;
                kickCenter=proposal.pos[x];
                kickWidth=clamp(abs(i-j)/2+12,16,85);
            }
        }
    }
    ++batches;
    hits+=record>beforeScore;
    if(batches>=64)batches/=2,hits/=2;
    if(burst) {
        if(record>beforeScore)cur=best;
        else if(kickCenter && Weave::draw(100)<32) {
            cur=kick;root=kickCenter;width=kickWidth;
        }
    }
    spent+=seconds()-start;
}

/** 比较共同后缀收益区间两端的指数加权直线。 */
inline bool dominates(const Cell& a,const Cell& b,int remaining) {
    if(a.c>b.c)return false;
    if(a.g>=b.g && a.e<=b.e)return true;
    double d=double(a.c-b.c)/B+.000002*(a.e-b.e);
    int tail=d>=0?remaining*100000:0;
    double ratio=abs(d)<.25?d+d*d*(d<0?.5:.57):expm1(d);
    return double(a.g-b.g)>(double(b.g)+tail)*ratio+1e-7;
}

/** 保留最低费用、最优切线和能支付已观测后缀的最高收益标签。 */
inline void trim(Cell* a,int& count,ll allowance,double mu,double unit) {
    int cheapId=0,top=0,fit=-1;
    double high=-1e100;
    for(int i=0;i<count;i++) {
        if(a[i].c<a[cheapId].c)cheapId=i;
        if(a[i].value>a[top].value)top=i;
        if(a[i].c<=allowance) {
            double z=a[i].value+(mu-unit)*a[i].c;
            if(z>high)high=z,fit=i;
        }
    }
    int drop=-1;
    double low=1e100;
    for(int i=0;i<count;i++) {
        if(i==cheapId || i==top || (Cap>=3 && i==fit))continue;
        ll nearCost=LLONG_MAX;
        for(int j=0;j<count;j++)if(i!=j)
            nearCost=min(nearCost,abs(a[i].c-a[j].c));
        double z=a[i].value+.10*mu*min(nearCost,B/100)
                 -.12*mu*max(0LL,a[i].c-allowance);
        if(z<low)low=z,drop=i;
    }
    if(drop<0)drop=top?0:1;
    a[drop]=a[--count];
}

/** 在相同集合、相同末任务下增量维护有限容量的未来目标包络。 */
inline void insert(Cell* a,int& count,const Cell& t,int remaining,
                   ll allowance,double mu,double unit) {
    for(int i=0;i<count;) {
        if(dominates(a[i],t,remaining))return;
        if(dominates(t,a[i],remaining))a[i]=a[--count];
        else ++i;
    }
    a[count++]=t;
    if(count>Cap)trim(a,count,allowance,mu,unit);
}

/** 在分层前缀图上接续，终点按照原始非线性目标精确选择。 */
template<bool rich>
bool optimize(double end,double lambda,int count,bool& pressure) {
    U64 keys[Pool]={};
    int sums[Pool]={},output[Pool]={};
    ll costs[Pool];
    fill(costs,costs+count,c0);
    int used=0,prevCount=1;
    State& start=layer[0][0];
    double unit=double(max(1,best.g))/B;
    double mu=unit*lambda,rho=max(1,best.g)*.000002;
    start.key=0;start.sum=start.output=0;start.size=1;
    start.cell[0]={Q-mu*c0,c0,0,0,Q,0};
    double high=record;
    Cell winner{};
    bool found=false;
    for(int i=1;i<=n;i++) {
        if(!(i&15) && seconds()>=end)return false;
        State* prev=layer[(i-1)&1];
        State* next=layer[i&1];
        int nextCount=0;
        for(int k=0;k<count;k++) {
            int x=pool[k].a[i];
            costs[k]+=1LL*output[k]*P[x];
            keys[k]^=salt[x];sums[k]+=x;output[k]+=O[x];
            int j=0;
            while(j<nextCount &&
                  (next[j].key!=keys[k] || next[j].sum!=sums[k]))++j;
            ll tail=pool[k].c-costs[k];
            if(j==nextCount) {
                State& s=next[nextCount++];
                s.key=keys[k];s.sum=sums[k];s.output=output[k];s.size=0;
                s.tail=tail;
            } else if constexpr(rich) {
                next[j].tail=min(next[j].tail,tail);
            }
        }
        for(int b=0;b<nextCount;b++) {
            State& dest=next[b];
            for(int a=0;a<prevCount;a++) {
                const State& src=prev[a];
                int x=dest.sum-src.sum;
                if(unsigned(x-1)>=unsigned(n) ||
                   (src.key^salt[x])!=dest.key || !src.size)continue;
                if(i<L[x] || i>H[x] || src.output+O[x]!=dest.output)continue;
                ll dc=1LL*src.output*P[x];
                Cell candidates[Cap+1];
                int kept=0;
                for(int j=0;j<src.size;j++) {
                    const Cell& c=src.cell[j];
                    ll cost=c.c+dc;
                    if constexpr(rich)if(cost>B)continue;
                    int gain=S[c.last][x],risk=R[c.last][x];
                    double z=c.value+gain-rho*risk-mu*dc;
                    Cell t{z,cost,c.id,x,c.g+gain,c.e+risk};
                    if(i==n) {
                        if(cost>B) {
                            if(!rich && double(t.g-best.g)-rho*(t.e-best.e)
                               >unit*(t.c-best.c))pressure=true;
                            continue;
                        }
                        double value=t.g*exp(-double(cost)/B-.000002*t.e);
                        if(value>high)high=value,winner=t,found=true;
                    } else if constexpr(rich) {
                        insert(candidates,kept,t,n-i,B-dest.tail,mu,unit);
                    } else if(!kept || z>candidates[0].value) {
                        candidates[0]=t;kept=1;
                    }
                }
                for(int j=0;j<kept;j++) {
                    Cell t=candidates[j];
                    if(used+1>=MaxTrace || dest.size>=Pool*Cap)return false;
                    trace[++used]=(unsigned(t.id)<<9)|unsigned(x);
                    t.id=used;
                    dest.cell[dest.size++]=t;
                }
            }
        }
        prevCount=nextCount;
    }
    if(!found)return false;
    Route t{};
    t.a[n]=winner.last;
    int at=winner.id;
    for(int i=n-1;i>=1;i--) {
        if(!at || at>used)return false;
        unsigned z=trace[at];
        t.a[i]=int(z&511);
        at=int(z>>9);
    }
    t.count();
    if(at || t.c>B || t.c!=winner.c || t.g!=winner.g ||
       t.e!=winner.e || !legal(t))return false;
    double old=record;
    keep(t);
    return record>old;
}

/** 宽预算使用快速接续，发现高收益超支路径时才补做多标签搜索。 */
bool fuse(double end,double lambda) {
    if(size<2)return false;
    pool[size++].assign(best);
    for(int i=0;i<Extras;i++)if(extraKey[i]>-1e70)pool[size++]=extra[i];
    int count=size;
    size=0;
    bool pressure=false;
    if constexpr(Cap>1) {
        if(lambda>1.0001 || double(best.c)>.9997*B)
            return optimize<true>(end,lambda,count,pressure);
    }
    bool improved=optimize<false>(end,lambda,count,pressure);
    if constexpr(Cap>1) {
        if(pressure && seconds()+.0015<end)
            improved|=optimize<true>(end,lambda,count,pressure);
    }
    return improved;
}
}

namespace Fee {
// 预算不足时，允许一个任务越过多个不连续的自由槽。
// 动态规划按被腾出的槽位编号记录最小附加费用。
Route t;

/** 推动任务沿单调方向换槽，上一槽的任务填入更早的空位。 */
template<int d>
void path(int l) {
    int *a=t.a,*p=t.pos,*u=t.u,*v=t.v;
    int x=a[l],last=d==1?H[x]:L[x];
    for(int y:d==1?out[x]:in[x])
        if(d*(p[y]-last)<=0)last=p[y]-d;
    if(d*(last-l)<1)return;
    ll dist[N];int parent[N];
    dist[l]=0;
    int bestAt=l;
    for(int j=l+d;j!=last+d;j+=d) {
        int y=a[j],first=d==1?max(l,L[y]):min(l,H[y]);
        for(int z:d==1?in[y]:out[y])if(d*(p[z]-first)>0)first=p[z];
        ll dx=P[x]-P[y],dy=O[y]-O[x];
        int q=d==1?j-1:j;
        ll base=dx*u[q]+dy*v[q]+d*(1LL*O[y]*P[x]-1LL*O[x]*P[y]);
        ll value=1LL<<58;
        int at=l;
        for(int i=first;i!=j;i+=d) {
            int k=d==1?i:i-1;
            ll z=dist[i]-dx*u[k]-dy*v[k];
            if(z<value)value=z,at=i;
        }
        dist[j]=value+base;parent[j]=at;
        if(dist[j]<dist[bestAt])bestAt=j;
    }
    if(bestAt==l)return;
    int y=x;
    for(int i=bestAt;i!=l;i=parent[i])swap(a[i],y);
    a[l]=y;
    t.rebuild(min(l,bestAt),max(l,bestAt));
    t.c+=dist[bestAt];
}

/** 正反两轮槽位路径搜索，结束时重新验证费用。 */
void improve(double end) {
    t=cheap;
    for(int pass=0;pass<4 && record<0;pass++) {
        ll old=t.c;
        for(int j=1;j<=n;j++) {
            if(!(j&7) && (seconds()>=end || t.c<=B)) {
                // 截止前提交已经完成的降费移动。
                t.count();
                if(legal(t))keep(t);
                return;
            }
            if(pass&1)path<-1>(j);else path<1>(n+1-j);
        }
        t.count();
        if(legal(t))keep(t);
        else return;
        if((pass&1) && old==t.c)break;
    }
}

/** 对连续的一批自由槽精确优化费用，固定任务的交叉费用作为一元项。 */
void slots(double end) {
    constexpr int K=13;
    static ll dp[1<<K];
    static int sum[1<<K],from[1<<K];
    int place[N],cnt=0;
    for(int i=1;i<=n;i++)if(L[cheap.a[i]]<H[cheap.a[i]])place[cnt++]=i;
    for(int start=0;start<cnt && seconds()<end && record<0;start+=K/2) {
        int k=min(K,cnt-start);
        if(k<2)break;
        int id[N]={},x[K],need[K]={},allow[K]={};
        ll unary[K][K];
        int *slot=place+start;
        int pre=0,post=0;
        for(int i=0;i<k;i++) {
            x[i]=cheap.a[slot[i]];
            id[x[i]]=1<<i;post+=P[x[i]];
        }
        for(int i=0;i<k;i++) {
            int v=x[i],l=L[v],r=H[v];
            for(int y:in[v]) {
                if(id[y])need[i]|=id[y];
                else l=max(l,cheap.pos[y]+1);
            }
            for(int y:out[v])if(!id[y])r=min(r,cheap.pos[y]-1);
            for(int j=0;j<k;j++)if(l<=slot[j] && slot[j]<=r)allow[j]|=1<<i;
        }
        for(int i=0;i<k;i++) {
            int p=slot[i];post-=P[x[i]];
            for(int j=0;j<k;j++)
                unary[i][j]=1LL*P[x[j]]*(cheap.u[p-1]-pre)
                           +1LL*O[x[j]]*(cheap.v[n]-cheap.v[p]-post);
            pre+=O[x[i]];
        }
        int full=(1<<k)-1;
        fill(dp+1,dp+full+1,LLONG_MAX);
        for(int s=0;s<full;s++)if(dp[s]!=LLONG_MAX) {
            int i=__builtin_popcount(s);
            for(int rem=allow[i]&~s;rem;rem&=rem-1) {
                int j=__builtin_ctz(rem);
                if(need[j]&~s)continue;
                int u=s|(1<<j);
                ll z=dp[s]+unary[i][j]+1LL*sum[s]*P[x[j]];
                if(z<dp[u])dp[u]=z,from[u]=j,sum[u]=sum[s]+O[x[j]];
            }
        }
        if(dp[full]!=LLONG_MAX) {
            Route r=cheap;
            int s=full;
            for(int i=k-1;i>=0;i--) {
                int j=from[s];s^=1<<j;r.a[slot[i]]=x[j];
            }
            r.count();
            if(legal(r))keep(r);
        }
        if(start+k==cnt)break;
    }
}
}

namespace ExactCuts {
constexpr int CUT_MAX_K=18;

/** 截止日饱和的位置固定了整个前缀集合，可独立求解相邻切点间的费用。 */
int improve(double end) {
    if(record>=0 || cheap.c==LLONG_MAX)return 0;
    int due[N]={},solved=0;
    for(int x=1;x<=n;x++)++due[H[x]];
    for(int k=1;k<=n;k++)due[k]+=due[k-1];
    vector<ll> dp;
    vector<int> sum,parent;
    int left=1;
    for(int right=1;right<=n;right++)if(due[right]==right) {
        int k=right-left+1;
        if(k>=2 && k<=CUT_MAX_K) {
            if(seconds()>=end)return solved;
            int id[N]={},job[20],need[20]={},allow[20]={};
            for(int j=0;j<k;j++) {
                job[j]=cheap.a[left+j];id[job[j]]=1<<j;
            }
            for(int j=0;j<k;j++) {
                for(int p:in[job[j]])need[j]|=id[p];
                for(int at=0;at<k;at++)if(L[job[j]]<=left+at && left+at<=H[job[j]])
                    allow[at]|=1<<j;
            }
            int total=1<<k,full=total-1;
            dp.assign(total,LLONG_MAX);sum.resize(total);parent.resize(total);
            dp[0]=0;sum[0]=0;
            for(int s=1;s<total;s++)
                sum[s]=sum[s&(s-1)]+O[job[__builtin_ctz(unsigned(s))]];
            for(int s=0;s<full;s++) {
                if(!(s&2047) && seconds()>=end)return solved;
                if(dp[s]==LLONG_MAX)continue;
                int at=__builtin_popcount(unsigned(s));
                for(int rem=allow[at]&~s;rem;rem&=rem-1) {
                    int j=__builtin_ctz(unsigned(rem));
                    if(need[j]&~s)continue;
                    int next=s|(1<<j);
                    ll value=dp[s]+1LL*sum[s]*P[job[j]];
                    if(value<dp[next])dp[next]=value,parent[next]=j;
                }
            }
            if(dp[full]==LLONG_MAX)return solved; // cannot occur for a legal seed
            Route t=cheap;
            int s=full;
            for(int at=right;at>=left;at--) {
                int j=parent[s];t.a[at]=job[j];s^=1<<j;
            }
            t.count();
            if(!legal(t) || t.c>cheap.c)return solved;
            keep(t);++solved;
            if(record>=0)return solved;
        }
        left=right+1;
    }
    return solved;
}
}

/** 在预算边界附近调整费用乘子，保留严格可行的真实得分。 */
inline void updatePrice() {
    if(!repair) {
        double over=(double(cur.c)-B)/max(1.,double(B-cheap.c));
        mult=clamp(mult*exp(clamp(.15*over,-.055,.06)),1.,2048.);
    }
    price=mult*slope;
}

/** 退火探索、连续接缝搜索和局部破坏重构共享同一套移动算子。 */
void solve(double end,bool rescue) {
    repair=rescue;
    cur=repair?cheap:best;
    market(cur);
    mult=1;
    double begin=seconds(),update=begin;
    if(begin>=end)return;
    int tries=0,ok=0,epoch=0;
    float bias=0;
    Mosaic::size=0;
    Mosaic::spent=0;
    Mosaic::batches=Mosaic::hits=0;
    while(seconds()<end) {
        double f=(seconds()-begin)/(end-begin);
        hot=repair || f<.215;
        bool burst=!repair && f>.655;
        if(burst || (!repair && f>.21 && epoch%12==0))cur=best;
        if(!repair && seconds()-update>.19 && end-seconds()>.055) {
            market(cur);update=seconds();
        }
        ++epoch;
        int rounds=hot?256:burst?300+pick(300):max(256,n*2);
        int root=pick(n+1),changed[N],nd=0;
        int width=15+pick(64);
        float strength=.04f,amplitude=.1f+uniform01()*.16f;
        float goal=min(.35f*n,float(16+pick(44)));
        bool sweep=!hot && !burst && pick(5)<2;
        int direction=pick(2)?1:-1;
        int sampleStep=max(20,rounds/(Mosaic::W-3));
        bool collect=!repair && !hot && (burst || f>.32);
        for(int i=0;i<=n;i++) {
            int x=cur.a[i];
            previous[x]=cur.a[i+1];
        }
        if(collect) {
            Mosaic::size=0;
            Mosaic::sample(cur);
            // 在旧接缝加价之前扩张，交织得分始终采用未扰动的价格。
            Mosaic::expand(begin,end,burst,root,width);
        }
        for(int z=0;z<rounds;z++) {
            float phase=float(z)/rounds;
            if(!(z&7)) {
                if(seconds()>=end || (repair && record>=0))return;
                updatePrice();
                nd=0;
                if(!hot) {
                    for(int i=0;i<=n;i++) {
                        int x=cur.a[i];
                        if(previous[x]!=cur.a[i+1])changed[nd++]=x;
                    }
                    float e=(goal-nd)/goal;
                    strength=clamp(strength+.056f*e,-.23f,.59f);
                    float rent=burst?(phase<.54f?clamp(strength+.21f*e,-.25f,.75f):0)
                                    :amplitude*max(0.f,1.f-1.58f*phase);
                    for(int i=0;i<=n;i++) {
                        int y=previous[i];
                        loss[i][y]=original[i][y]+rent;
                    }
                }
            }
            int h=pick(n+1);
            if(!hot) {
                float top=NEG;
                bool local=burst && nd && pick(10)<8;
                int center=sweep?(root+n+1+direction*int(phase*(n+1)))%(n+1):root;
                for(int i=0;i<5;i++) {
                    int a;
                    if(local)a=clamp(cur.pos[changed[pick(nd)]]+pick(5)-2,0,n);
                    else if((burst || sweep) && pick(4))
                        a=clamp(center+pick(2*width+1)-width,0,n);
                    else a=pick(n+1);
                    float value=loss[cur.a[a]][cur.a[a+1]]+.245f*gumbel();
                    if(value>top)top=value,h=a;
                }
            }
            if(hot)heat=repair?float(.72*exp(-5*f)):float(.42*exp(-12*f+bias));
            else heat=burst?.18f*expf(-5.2f*max(0.f,phase-.53f))
                           :.255f*expf(-4.5f*float(f-.215));
            int k=pick(10);
            radius=hot?10+pick(9):k<5?8:k<9?12:20;
            thin=k==8 && !pinned?1+pick(3):0;
            farStep=m*3>=n?k<(wide?2:1):k<7;
            band=pinned?(k<6?15:0):k==9?14:0;
            splitRate=repair?31:hot?27:burst?46:39;
            if(m>5*n)splitRate-=10;
            credit=.876f+.14f*uniform01();
            int depth=hot?(repair?REPAIR_DEPTH:(k<3?5:1)):burst?8+int(phase*15):9+int(f*14);
            bool did=tree(h,depth);
            if(collect && z%sampleStep==sampleStep-1)Mosaic::sample(cur);
            if(hot && !repair) {
                ok+=did;
                if(++tries==256) {
                    float rate=float(.69*exp(-10*f)+.025);
                    bias=clamp(bias+.31f*(rate-ok/256.f),-1.f,.65f);
                    tries=ok=0;
                }
            }
        }
        for(int i=0;i<=n;i++)loss[i][previous[i]]=original[i][previous[i]];
        if(collect && seconds()+.002<end) {
            Mosaic::sample(cur);
            bool improved=Mosaic::fuse(end,mult);
            if(improved && !burst && !pick(2))cur=best;
        }
        if(repair && epoch%10==0 && seconds()+.008<end) {
            Fee::improve(min(end,seconds()+.018));
            if(record>=0)return;
            if(epoch%30==0) {
                if(epoch%60==0 && seconds()+.008<end) {
                    Weave::reduce(min(end,seconds()+.016));
                    if(record>=0)return;
                }
                cur=cheap;
            }
        }
    }
}

/** 先确保费用可行，再将剩余时间全部投入真实目标。 */
int run() {
    input();
    Mosaic::init();
    construct(false,1);
    if(n<=10) {
        if(record<0)minimumDP();
        exact(1,c0,0,{});
    } else {
        pathPricing(true);pathPricing(false);
        for(int i=0;i<8;i++)for(int r=0;r<2;r++)construct(r,i);
        if(record<0 && n<=20)minimumDP();
        if(fixedCount<n && cheap.c!=LLONG_MAX) {
            double end=deadline-.005;
            if(record<0)Fee::improve(min(end,seconds()+.06));
            if(record<0)Fee::slots(min(end,seconds()+.10));
            if(record<0)ExactCuts::improve(min(end,seconds()+.075));
            if(record<0)Weave::reduce(min(end,seconds()+.065));
            if(record<0 && seconds()<end)solve(end,true);
            if(record>=0 && seconds()+.025<end)solve(end,false);
        }
    }
    const Route& ans=record>=0 && legal(best)?best:cheap;
    for(int i=1;i<=n;i++)printf("%d%c",ans.a[i],i==n?'\n':' ');
    return 0;
}
}

int main() {
    return routing::run();
}