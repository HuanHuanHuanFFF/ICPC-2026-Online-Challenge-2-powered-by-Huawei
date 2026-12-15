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
#include <utility>
#include <vector>

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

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

/** 小规模实例直接枚举可行拓扑序。 */
void exact(int k,ll c,int len,bitset<N> used) {
    if(c>B || exactExpired)return;
    if(!(++exactVisits&16383) && seconds()>=deadline-.003) {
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

    inline ll charge(const Route& t) const {
        return 1LL*(t.u[d]-t.u[b])*(t.v[c]-t.v[a])
              -1LL*(t.v[d]-t.v[b])*(t.u[c]-t.u[a]);
    }

    /** 检查跨段依赖和每段的统一位置偏移。 */
    bool ok(const Route& t) const {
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
    }
};

/** 最佳优先展开未修复的接缝，每条分支独立继承禁忌弧。 */
bool tree(int h,int depth) {
    cap=depth;
    node[0].t=cur;
    node[0].root=cur.a[h];
    node[0].gain=0;
    target=heat*(hot?gumbel():logf(uniform01()));
    answer.key=target;
    noiseIndex=static_cast<unsigned short>(rnd());
    int undoX[4*Limit],undoY[4*Limit],size=0;
    for(active=0;active<cap;active++) {
        Node& u=node[active];
        Search s{u.t,u,u.t.pos[u.root]};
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
        child.t=p.t;child.root=v.port;child.gain=v.gain;
        unsigned bit=1u<<(active+1);
        lineage[active+1]=lineage[parent]|bit;
        v.move.arcs([&](int i,int) {
            int x=p.t.a[i],y=p.t.a[i+1];
            removed[x][y]|=bit;
            undoX[size]=x;undoY[size]=y;++size;
        });
        v.move.play(child.t);
        keep(child.t);
    }
    for(int i=0;i<size;i++)removed[undoX[i]][undoY[i]]=0;
    if(answer.key<=target)return false;
    cur=node[winner].t;
    answer.move.play(cur);
    keep(cur);
    return true;
}

namespace Mosaic {
// 新机制二：收集搜索轨迹经过的前缀集合，而非仅保存完整排列。
// 同一层的集合可以来自不同时刻。相邻层只要相差一个任务就能接续，
// 允许直接生成历史排列中从未出现过的转移。
constexpr int W=18;
constexpr int MaxTrace=N*W*W+8;
struct Trace {int prev,x;};
struct Cell {int id,last;double value;};
struct State {
    U64 key;
    int sum,output,size;
    Cell cell[W];
};
Route pool[W];
int size;
U64 salt[N];
Trace trace[MaxTrace];
State layer[2][W];

/** 固定任务指纹，不消耗主搜索的随机序列。 */
void init() {
    for(int i=1;i<=n;i++) {
        U64 z=U64(i)*0x9e3779b97f4a7c15ULL;
        z=(z^(z>>30))*0xbf58476d1ce4e5b9ULL;
        z=(z^(z>>27))*0x94d049bb133111ebULL;
        salt[i]=z^(z>>31);
    }
}

/** 采样完整可行轨迹，保留最后一个位置给全局最优解。 */
inline void sample(const Route& t) {
    if(size<W-1)pool[size++]=t;
}

/** 在观测到的前缀集合图上优化接续，并由末任务区分状态。 */
bool fuse(double end,double lambda,bool feeOnly=false) {
    if(size<2)return false;
    pool[size++]=feeOnly?cheap:best;
    U64 keys[W]={};
    int sums[W]={},output[W]={};
    int used=1,prevCount=1;
    auto& start=layer[0][0];
    start.key=0;start.sum=start.output=0;start.size=1;
    start.cell[0]={0,0,0};
    double mu=feeOnly?1.:double(max(1,best.g))*lambda/B;
    double rho=feeOnly?0.:max(1,best.g)*.000002;
    for(int i=1;i<=n;i++) {
        if(!(i&31) && seconds()>=end){size=0;return false;}
        State *prev=layer[(i-1)&1],*next=layer[i&1];
        int nextCount=0;
        for(int k=0;k<size;k++) {
            int x=pool[k].a[i];
            keys[k]^=salt[x];sums[k]+=x;output[k]+=O[x];
            int j=0;
            while(j<nextCount && (next[j].key!=keys[k] || next[j].sum!=sums[k]))++j;
            if(j==nextCount) {
                State& s=next[nextCount++];
                s.key=keys[k];s.sum=sums[k];s.output=output[k];s.size=0;
            }
        }
        for(int b=0;b<nextCount;b++) {
            State& dest=next[b];
            for(int a=0;a<prevCount;a++) {
                State& src=prev[a];
                int x=dest.sum-src.sum;
                if(unsigned(x-1)>=unsigned(n) || (src.key^salt[x])!=dest.key)continue;
                if(i<L[x] || i>H[x] || src.output+O[x]!=dest.output)continue;
                if(!src.size)continue;
                double high=-1e100;
                int parent=0;
                for(int j=0;j<src.size;j++) {
                    const Cell& c=src.cell[j];
                    double z=c.value;
                    if(!feeOnly)z+=S[c.last][x]-rho*R[c.last][x];
                    if(z>high)high=z,parent=c.id;
                }
                high-=mu*src.output*P[x];
                if(used>=MaxTrace){size=0;return false;}
                trace[used]={parent,x};
                dest.cell[dest.size++]={used++,x,high};
            }
        }
        prevCount=nextCount;
    }
    size=0;
    State& finish=layer[n&1][0];
    if(!finish.size)return false;
    int k=0;
    for(int i=1;i<finish.size;i++)
        if(finish.cell[i].value>finish.cell[k].value)k=i;
    int at=finish.cell[k].id;
    Route t{};
    for(int i=n;i>=1;i--) {
        if(!at)return false;
        t.a[i]=trace[at].x;
        at=trace[at].prev;
    }
    t.count();
    if(!legal(t))return false;
    double old=record;
    ll minCost=cheap.c;
    keep(t);
    return feeOnly?cheap.c<minCost:record>old;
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
            if(!(j&7) && seconds()>=end)return;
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

namespace Interleave {
// 搜索状态只保存背景任务的排列。另选一条短链作为隐变量，
// 每次背景移动都重新求出整条链的最优嵌入位置。
// 因而一次接受可以同时改变许多相隔很远的先后关系。
// 正反向动态规划缓存未变区间，拒绝移动时不需要重建缓存。
constexpr int MaxChain=11;
constexpr float Bad=-1e15f;

struct Row {
    float bg[MaxChain+1],chain[MaxChain+1];
};

struct Job {
    float cross[MaxChain+1];
    float enter[MaxChain+2],leave[MaxChain+2];
    int low,high;
};

Job job[N];
Row prefix[N],suffix[N];
int bg[N],chain[MaxChain+2];
int base,width,len,k,validLeft,validRight;
int pivot,origin,destination;
float link[MaxChain+2];
float bonus[N][MaxChain+2];
float temperature;
double weight;

/** 根据传递约简后的链结构分配时间，避免稠密图承担额外开销。 */
double fraction() {
    if(n<32 || n-fixedCount<18)return 0;
    if(repair)return .37;
    int degIn[N]={},degOut[N]={},depth[N]={};
    int links=0,longest=0;
    for(int x:topo) {
        depth[x]=max(1,depth[x]);
        longest=max(longest,depth[x]);
        for(int y:out[x])if((after[x]&before[y]).none()) {
            ++degIn[y];++degOut[x];++links;
            depth[y]=max(depth[y],depth[x]+1);
        }
    }
    int serial=0,inside=0,branch=0;
    for(int i=1;i<=n;i++) {
        if(degIn[i]<=1 && degOut[i]<=1) {
            serial+=degIn[i]+degOut[i]>0;
            inside+=degIn[i] && degOut[i];
        } else ++branch;
    }
    if(serial*2>=n && inside*6>=n && branch*5<n)return .60;
    if(serial*3>=n && longest>=5 && links<2*n)return .39;
    if(longest>=8 && branch*3<n && links>=n/2)return .28;
    return 0;
}

/** 用费用逆序的累计收益提名链段，允许携带跨越区间内的后继或前驱。 */
void choose() {
    width=min(n,pick(5)?38+pick(74):100+pick(96));
    base=pick(n-width+1);
    const int *a=cur.a;
    int far=0,dir=1;
    float high=NEG;
    origin=base+1+pick(width);
    destination=origin;
    pivot=a[origin];
    bool directed=pick(5)!=0;
    if(directed)for(int trial=0;trial<36;trial++) {
        int p=base+1+pick(width);
        int x=a[p],d=pick(2)?1:-1;
        int room=d>0?H[x]-p:p-L[x];
        if(room<3)continue;
        ll u=O[x],v=P[x],saving=0;
        int carried=1,skipped=0;
        for(int j=p+d;j>base && j<=base+width;j+=d) {
            int y=a[j];
            if(d>0?after[x][y]:before[x][y]) {
                if(++carried>MaxChain)break;
                u+=O[y];v+=P[y];
                continue;
            }
            if(++skipped>room)break;
            saving+=d*(u*P[y]-v*O[y]);
            if(skipped<3)continue;
            float z=float(clamp(saving*weight,-5.,10.))
                   -.105f*carried+.025f*min(skipped,22)
                   +.28f*gumbel();
            if(z>high) {
                high=z;origin=p;pivot=x;dir=d;far=j;
                destination=p+d*skipped;
            }
        }
    }

    bool hidden[N]={};
    hidden[pivot]=true;
    int count=1;
    if(far) {
        for(int j=origin+dir;j!=far+dir;j+=dir) {
            int y=a[j];
            if(dir>0?after[pivot][y]:before[pivot][y]) {
                hidden[y]=true;++count;
            }
        }
        // 在移动方向的外侧扩展链，保留解开原有接缝的自由度。
        int want=min(MaxChain,count+pick(4));
        for(int r=1;r<=width && count<want;r++) {
            int i=origin-r*dir;
            if(i>base && i<=base+width) {
                int y=a[i];
                if(!hidden[y] && (before[pivot][y] || after[pivot][y]))
                    hidden[y]=true,++count;
            }
            i=far+r*dir;
            if(i>base && i<=base+width && count<want) {
                int y=a[i];
                if(!hidden[y] && (before[pivot][y] || after[pivot][y]))
                    hidden[y]=true,++count;
            }
        }
    } else {
        int want=3+pick(7);
        for(int r=1;r<=width && count<want;r++)for(int d:{-1,1}) {
            int i=origin+d*r;
            if(i<=base || i>base+width || count>=want)continue;
            int y=a[i];
            if(before[pivot][y] || after[pivot][y])
                hidden[y]=true,++count;
        }
        for(int i=0;i<12 && count<want;i++) {
            int y=a[base+1+pick(width)];
            if(!hidden[y] && L[y]<H[y])hidden[y]=true,++count;
        }
    }
    len=k=0;
    bg[0]=a[base];
    for(int i=base+1;i<=base+width;i++) {
        int x=a[i];
        if(hidden[x])chain[++k]=x;
        else bg[++len]=x;
    }
    bg[len+1]=a[base+width+1];
    chain[0]=chain[k+1]=0;
}

/** 把前景和背景的交叉费用转换成每个背景任务的一元代价。 */
void prepare() {
    for(int j=1;j<=k;j++)
        link[j]=-original[chain[j-1]][chain[j]];
    link[1]=link[k+1]=0;
    for(int i=0;i<=len+1;i++) {
        int x=bg[i];
        Job& z=job[x];
        z.low=0;z.high=k;
        z.cross[0]=0;
        z.enter[0]=z.leave[0]=0;
        ll u=0,v=0;
        for(int j=1;j<=k;j++) {
            int y=chain[j];
            u+=O[y];v+=P[y];
            z.cross[j]=float((v*O[x]-u*P[x])*weight);
            z.enter[j]=-original[y][x];
            z.leave[j]=-original[x][y];
            if(before[x][y])z.low=j;
            if(after[x][y])z.high=min(z.high,j-1);
        }
        z.enter[k+1]=z.leave[k+1]=0;
    }
}

/** 用短暂的位置势推动高费用链段越过原来的局部屏障。 */
void setPressure(float force) {
    for(int i=1;i<=width;i++)for(int j=1;j<=k;j++) {
        int p=base+i,x=chain[j];
        float value=0;
        if(p<L[x] || p>H[x])value=Bad;
        else if(x==pivot && destination!=origin) {
            float progress=float(p-origin)/(destination-origin);
            value=-force*clamp(1.f-progress,0.f,1.f);
        }
        bonus[i][j]=value;
    }
}

/** 从刚放下的背景任务继续接入任意长度的前景链。 */
template<int D>
[[gnu::always_inline]] inline void extend(Row& r,int x,int i) {
    const Job& z=job[x];
    if constexpr(D==1) {
        r.chain[0]=Bad;
        for(int j=1;j<=k;j++)
            r.chain[j]=max(r.bg[j-1]+z.leave[j],
                           r.chain[j-1]+link[j])+bonus[i+j][j];
    } else {
        r.chain[k]=Bad;
        for(int j=k-1;j>=0;j--)
            r.chain[j]=max(r.bg[j+1]+z.enter[j+1],
                           r.chain[j+1]+link[j+2])+bonus[i+j][j+1];
    }
}

/** 加入一个背景任务，状态区分最后执行的是哪条序列的任务。 */
template<int D>
[[gnu::always_inline]] inline void step(const Row& u,Row& v,int last,int x,int i) {
    const Job& z=job[x];
    int low=max(z.low,L[x]-base-i);
    int high=min(z.high,H[x]-base-i);
    float same=D==1?-original[last][x]:-original[x][last];
    for(int j=0;j<=k;j++) {
        float edge=D==1?z.enter[j]:z.leave[j+1];
        v.bg[j]=j<low || j>high?Bad:
            max(u.bg[j]+same,u.chain[j]+edge)+z.cross[j];
    }
    extend<D>(v,x,i);
}

/** 在未修改的背景任务处接合两侧最优值，接缝只计一次。 */
template<int D>
[[gnu::always_inline]] inline float join(const Row& u,int last,int x,const Row& v) {
    const Job& z=job[x];
    float same=D==1?-original[last][x]:-original[x][last];
    float ans=Bad;
    for(int j=0;j<=k;j++) {
        float edge=D==1?z.enter[j]:z.leave[j+1];
        ans=max(ans,max(u.bg[j]+same,u.chain[j]+edge)+v.bg[j]);
    }
    return ans;
}

/** 初始化两个区间外的哨兵，允许链任务出现在首尾。 */
void reset() {
    validLeft=0;validRight=len+1;
    Row& a=prefix[0];
    Row& b=suffix[len+1];
    for(int j=0;j<=k;j++)a.bg[j]=b.bg[j]=Bad;
    a.bg[0]=b.bg[k]=0;
    extend<1>(a,bg[0],0);
    extend<-1>(b,bg[len+1],len+1);
}

/** 按需扩展前后缀，已接受移动只会使其覆盖的部分失效。 */
inline void ensure(int l,int r) {
    while(validLeft<l) {
        int i=++validLeft;
        step<1>(prefix[i-1],prefix[i],bg[i-1],bg[i],i);
    }
    while(validRight>r) {
        int i=--validRight;
        step<-1>(suffix[i+1],suffix[i],bg[i+1],bg[i],i);
    }
}

/** 回溯当前背景排列的全局最优嵌入，并用整数原目标验收。 */
bool publish() {
    ensure(len,len+1);
    Route t=cur;
    int i=len,j=k;
    int last=bg[len+1];
    bool fromChain=prefix[i].chain[j]+job[last].enter[j]>
                   prefix[i].bg[j]-original[bg[i]][last];
    while(i || j) {
        int pos=base+i+j;
        if(fromChain) {
            if(!j)return false;
            t.a[pos]=chain[j];
            fromChain=j>1 && prefix[i].chain[j-1]+link[j]>
                              prefix[i].bg[j-1]+job[bg[i]].leave[j];
            --j;
        } else {
            if(!i)return false;
            t.a[pos]=bg[i];
            fromChain=j>0 && prefix[i-1].chain[j]+job[bg[i]].enter[j]>
                              prefix[i-1].bg[j]-original[bg[i-1]][bg[i]];
            --i;
        }
    }
    t.count();
    if(!legal(t))return false;
    keep(t);
    cur=t;
    return true;
}

/** 扫描一个背景块的所有单向落点，每个落点都可重新嵌入整条前景链。 */
template<int D>
float slide(int p,int block,int distance) {
    int q=p+D*(block-1);
    distance=min(distance,D==1?len-q:q-1);
    if(distance<=0)return 0;
    ensure(min(p,q)-1,max(p,q)+1);
    Row *forward=D==1?prefix:suffix;
    Row *backward=D==1?suffix:prefix;
    Row travel[2],trial[2];
    const Row *partial=&forward[p-D];
    int previous=bg[p-D];
    ll sumO=0,sumP=0;
    for(int h=0;h<block;h++) {
        int x=bg[p+D*h];
        sumO+=O[x];sumP+=P[x];
    }
    ll saving=0;
    float old=Bad,high=Bad,gain=0;
    int chosen=0;
    for(int r=0;r<=distance;r++) {
        if(r) {
            int y=bg[q+D*r];
            bool blocked=false;
            for(int h=0;h<block;h++) {
                int x=bg[p+D*h];
                if(D==1?before[y][x]:after[y][x]) {
                    blocked=true;break;
                }
            }
            if(blocked)break;
            saving+=D*(sumO*P[y]-sumP*O[y]);
            Row& next=travel[r&1];
            step<D>(*partial,next,previous,y,p+D*(r-1));
            partial=&next;previous=y;
        }
        const Row *at=partial;
        int last=previous;
        for(int h=0;h<block;h++) {
            int x=bg[p+D*h];
            Row& next=trial[h&1];
            step<D>(*at,next,last,x,p+D*(r+h));
            at=&next;last=x;
        }
        int cut=q+D*(r+1);
        float score=join<D>(*at,last,bg[cut],backward[cut])
                   +float(saving*weight);
        if(!r)old=score;
        if(score<Bad*.5f)continue;
        float key=score+temperature*gumbel();
        if(key>high)high=key,chosen=r,gain=score-old;
    }
    if(!chosen || old<Bad*.5f)return 0;
    int l,r;
    if constexpr(D==1) {
        l=p;r=q+chosen;
        rotate(bg+p,bg+q+1,bg+r+1);
    } else {
        l=q-chosen;r=p;
        rotate(bg+l,bg+q,bg+p+1);
    }
    validLeft=min(validLeft,l-1);
    validRight=max(validRight,r+1);
    return gain;
}

/** 交换不连续的背景槽，同时重新优化前景，绕过被窗口钉住的中间任务。 */
float exchange(int l,int r) {
    if(l>=r)return 0;
    int x=bg[l],y=bg[r];
    if(after[x][y])return 0;
    ll u=0,v=0;
    for(int i=l+1;i<r;i++) {
        int z=bg[i];
        if(after[x][z] || before[y][z])return 0;
        u+=O[z];v+=P[z];
    }
    if(base+r>H[x] || base+l+k<L[y])return 0;
    ensure(l-1,r+1);
    float old=join<1>(prefix[l-1],bg[l-1],x,
                      [&]() -> const Row& {
                          ensure(l-1,l);
                          return suffix[l];
                      }());
    Row work[2];
    const Row *last=&prefix[l-1];
    int prev=bg[l-1];
    for(int i=l;i<=r;i++) {
        int z=i==l?y:i==r?x:bg[i];
        Row& next=work[i&1];
        step<1>(*last,next,prev,z,i);
        last=&next;prev=z;
    }
    ll saving=O[x]*(v+P[y])-P[x]*(u+O[y])+u*P[y]-v*O[y];
    float value=join<1>(*last,x,bg[r+1],suffix[r+1])+float(saving*weight);
    float gain=value-old;
    if(value<Bad*.5f || old<Bad*.5f || gain<=temperature*logf(uniform01()))return 0;
    swap(bg[l],bg[r]);
    validLeft=min(validLeft,l-1);
    validRight=max(validRight,r+1);
    return gain;
}

/** 在未显式确定链位置的空间中退火，后半段撤除位置势并恢复真实目标。 */
void walk(double end) {
    weight=price;
    choose();
    if(k<1 || k>MaxChain || len<3)return;
    prepare();
    float force=0;
    if(destination!=origin && pick(5))
        force=repair?.8f:1.35f+.35f*min(k,5)+1.6f*uniform01();
    setPressure(force);
    reset();
    if(!publish())return;

    int rounds=min(5600,max(900,width*(23+pick(23))));
    int release=force>0?rounds*(27+pick(16))/100:-1;
    double value=0,peak=0;
    float bias=0;
    int accepted=0;
    for(int iter=0;iter<rounds;iter++) {
        if(!(iter&31) && (seconds()>=end || (repair && record>=0)))return;
        if(iter==release) {
            setPressure(0);
            reset();
            if(!publish())return;
            peak=value=0;
        }
        float progress=float(iter)/rounds;
        temperature=(repair?.88f:.38f)*expf(bias-2.85f*progress);
        float delta;
        if((pinned || repair) && !pick(6)) {
            int l=1+pick(len-1);
            int r=l+1+pick(min(len-l,4+pick(35)));
            delta=exchange(l,r);
        } else {
            int z=pick(16);
            int block=z<8?1:z<12?2:z<15?3+pick(3):6+pick(6);
            block=min(block,len-1);
            bool right=pick(2);
            int l=1+pick(len-block+1);
            if(!repair && pick(3)) {
                float high=NEG;
                for(int t=0;t<3;t++) {
                    int a=1+pick(len-block+1);
                    float score=original[bg[a-1]][bg[a]]
                               +original[bg[a+block-1]][bg[a+block]]
                               +.58f*gumbel();
                    if(score>high)high=score,l=a;
                }
            }
            int span=pick(5)?5+pick(19):len;
            delta=right?slide<1>(l,block,span):
                        slide<-1>(l+block-1,block,span);
        }

        accepted+=delta!=0;
        value+=delta;
        if(value>peak+.0001) {
            peak=value;
            if(!publish())return;
        }
        if((iter&127)==127) {
            float goal=.15f*expf(-3.1f*progress)+.008f;
            bias=clamp(bias+.76f*(goal-accepted/128.f),-.62f,.76f);
            accepted=0;
        }
    }
    if(value>peak-.24 || repair)publish();
}

/** 显式恢复排列后，集中修复被改变区间的边界和内部接缝。 */
void refine(double end) {
    if(repair || seconds()>=end)return;
    hot=false;
    int rounds=min(220,45+width);
    for(int i=0;i<rounds;i++) {
        if(!(i&7)) {
            if(seconds()>=end)return;
            double over=(double(cur.c)-B)/max(1.,double(B-cheap.c));
            price=slope*clamp(mult*exp(clamp(over*.6,-.15,.4)),1.,2048.);
        }
        float progress=float(i)/rounds;
        int h=base+pick(width+1);
        float high=NEG;
        for(int j=0;j<5;j++) {
            int a=clamp(base+pick(width+13)-6,0,n);
            float z=original[cur.a[a]][cur.a[a+1]]+.24f*gumbel();
            if(z>high)high=z,h=a;
        }
        heat=.078f*expf(-3.65f*progress);
        radius=pick(3)?10:17;
        thin=!pick(10)?2:0;
        band=pinned && pick(2)?13:0;
        farStep=pick(10)<(wide?4:2);
        splitRate=38;
        credit=.89f+.125f*uniform01();
        tree(h,8+int(10*progress));
    }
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
    double share=Interleave::fraction(),spent=0;
    double launch=begin+(end-begin)*(repair?.075:.30);
    while(seconds()<end) {
        double now=seconds();
        double f=(now-begin)/(end-begin);
        // 按实际耗时交替两种搜索，第一轮退火仍有完整的初始探索时间。
        if(share>0 && now>launch && spent<share*(now-launch) && now+.005<end) {
            Route saved=cur;
            cur=repair?cheap:best;
            if(!repair && now-update>.19 && end-now>.055) {
                market(cur);update=seconds();
            }
            price=slope*(repair?1.:max(1.,mult));
            Interleave::walk(end);
            if(repair && record>=0)return;
            if(seconds()<end)Interleave::refine(end);
            spent+=seconds()-now;
            if(repair)cur=cheap;
            else if(f<.655 && pick(3))cur=saved;
            else cur=best;
            continue;
        }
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
        if(collect) {
            Mosaic::size=0;
            Mosaic::sample(cur);
        }
        for(int i=0;i<=n;i++) {
            int x=cur.a[i];
            previous[x]=cur.a[i+1];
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
            int depth=hot?(k<3 && !repair?5:1):burst?8+int(phase*15):9+int(f*14);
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
            if(epoch%30==0)cur=cheap;
        }
    }
}

/** 先确保费用可行，再将剩余时间全部投入真实目标。 */
int run() {
    input();
    Mosaic::init();
    construct(false,1);
    if(n<=10) {
        exact(1,c0,0,{});
    } else {
        pathPricing(true);pathPricing(false);
        for(int i=0;i<8;i++)for(int r=0;r<2;r++)construct(r,i);
        if(record<0 && n<=20)minimumDP();
        if(fixedCount<n && cheap.c!=LLONG_MAX) {
            double end=deadline-.003;
            if(record<0)Fee::improve(min(end,seconds()+.06));
            if(record<0)Fee::slots(min(end,seconds()+.10));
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