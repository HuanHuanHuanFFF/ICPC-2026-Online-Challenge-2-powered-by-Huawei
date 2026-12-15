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

/** 小规模实例直接枚举可行拓扑序，超时后停止全部递归。 */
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
    node[0].root=cur.a[h];
    node[0].gain=0;
    target=heat*(hot?gumbel():logf(uniform01()));
    answer.key=target;
    noiseIndex=static_cast<unsigned short>(rnd());
    int undoX[4*Limit],undoY[4*Limit],size=0;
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

#ifndef MOSAIC_LABELS
#define MOSAIC_LABELS 8
#endif
#ifndef MOSAIC_CHAINS
#define MOSAIC_CHAINS 1
#endif
#ifndef MOSAIC_RESCUE
#define MOSAIC_RESCUE 1
#endif

namespace Mosaic {
// 从 V163 回到轻量轨迹池，取消耗时较高的随机区间染色。
// 新支持来自连续旋转的动态规划。相邻旋转共同选择接缝，
// 中间步骤允许亏损，完整路径再交给有界目标包络重新组合。
// 风险为切口采样和价格近似可能漏解。降费搜索保持独立。
constexpr int W=18,Pool=W;
constexpr int MaxV=N*W+2,MaxE=N*84;
constexpr int Cap=MOSAIC_LABELS;
static_assert(Cap>=1 && Cap<=10);
constexpr ll INF=1LL<<60;
constexpr double Bad=-1e90;

struct Sample {int a[N];};
Sample pool[Pool];
int size;
U64 salt[N];

// 顶点对应一个已选集合，费用增量由其累计产出决定。
struct Vertex {
    ll low,high;
    int begin,head,output;
};
struct Step {
    int to,x;
    ll fee,plan;
    double upper;
    int minGain,maxGain;
};
// 同一条边的标签具有相同前缀集合与末任务，能够共用后续选择。
struct Label {
    ll c;
    double key;
    int g,e,x,parent,link;
};
Vertex vertex[MaxV+2];
Step edge[MaxE+2];
Label label[MaxE*Cap+4];
int nv,ne;
double unit,rho,mu,threshold;

/** 独立生成集合指纹，保留主搜索的随机序列。 */
void init() {
    for(int i=1;i<=n;i++) {
        U64 z=U64(i)*0x9e3779b97f4a7c15ULL;
        z=(z^(z>>30))*0xbf58476d1ce4e5b9ULL;
        z=(z^(z>>27))*0x94d049bb133111ebULL;
        salt[i]=z^(z>>31);
    }
}

/** 保存不同的轨迹截面，始终为当前最优解保留一个位置。 */
inline void sample(const Route& t) {
    if(size>=W-1)return;
    if(size && !memcmp(pool[size-1].a+1,t.a+1,n*sizeof(int)))return;
    memcpy(pool[size++].a,t.a,(n+2)*sizeof(int));
}

/** 加入一条执行任务 x 的前缀转移。 */
inline void connect(int from,int to,int x) {
    Step& a=edge[ne++];
    a.to=to;a.x=x;
    a.fee=1LL*vertex[from].output*P[x];
}

/** 按对数目标在当前最优收益处的切线估算接缝收益。 */
inline double reward(int x,int y) {
    return S[x][y]-rho*R[x][y];
}

/** 反向动态规划求真实费用界、后续收益界及拉格朗日上界。 */
bool backward(double end,double lambda,double& gap,ll& predicted) {
    mu=lambda*unit;
    threshold=best.g-rho*best.e-unit*best.c-(lambda-1)*max(1,best.g);
    if(!best.g)threshold=Bad/2;
    const int finish=nv-1;
    vertex[finish].low=vertex[finish].high=0;
    vertex[finish].begin=ne;
    vertex[finish].head=-1;
    for(int i=finish-1;i>=0;i--) {
        if(!(i&255) && seconds()>=end)return false;
        Vertex& u=vertex[i];
        u.low=INF;u.high=-INF;u.head=-1;
        for(int j=u.begin;j<vertex[i+1].begin;j++) {
            Step& a=edge[j];
            const Vertex& v=vertex[a.to];
            a.upper=Bad;
            if(v.low==INF)continue;
            int x=a.x;
            double high=Bad;
            int loG=INT_MAX,hiG=INT_MIN;
            ll plan=0;
            if(a.to==finish) {
                high=0;
                loG=hiG=0;
            } else {
                for(int k=v.begin;k<vertex[a.to+1].begin;k++) {
                    const Step& b=edge[k];
                    if(b.upper<Bad/2)continue;
                    int y=b.x;
                    double z=b.upper+reward(x,y);
                    if(z>high)high=z,plan=b.fee+b.plan;
                    loG=min(loG,S[x][y]+b.minGain);
                    hiG=max(hiG,S[x][y]+b.maxGain);
                }
            }
            if(high<Bad/2)continue;
            a.upper=high-mu*a.fee;
            a.minGain=loG;a.maxGain=hiG;a.plan=plan;
            u.low=min(u.low,a.fee+v.low);
            u.high=max(u.high,a.fee+v.high);
        }
    }
    if(vertex[0].low==INF || vertex[0].low+c0>B)return false;
    double high=Bad;
    predicted=c0;
    for(int j=0;j<vertex[1].begin;j++) {
        const Step& a=edge[j];
        if(a.upper>high)high=a.upper,predicted=c0+a.fee+a.plan;
    }
    gap=high+Q-mu*c0-threshold;
    return high>Bad/2;
}

/** 对共同后缀收益区间判定两条指数加权直线的支配关系。 */
inline bool dominates(const Label& a,const Label& b,const Step& s) {
    if(a.c>b.c && a.c+vertex[s.to].high>B)return false;
    if(a.c==b.c && a.e==b.e)return a.g>=b.g;
    if(a.g>=b.g && a.c<=b.c && a.e<=b.e)return true;
    double d=double(a.c-b.c)/B+.000002*(a.e-b.e);
    int tail=d>=0?s.maxGain:s.minGain;
    // 对小指数使用保守上界，临界情况保留两个标签。
    double ratio=abs(d)<.4?d+d*d*(d<0?.5:.65):expm1(d);
    return double(a.g-b.g)>(double(b.g)+tail)*ratio+1e-7;
}

/** 超容量时保护最低费用、最高切线收益及能支付预测后缀的最佳标签。 */
inline void trim(Label* a,int& count,ll allowance) {
    int cheapId=0,top=0,fit=-1;
    double fitValue=Bad;
    for(int i=0;i<count;i++) {
        if(a[i].c<a[cheapId].c)cheapId=i;
        if(a[i].key>a[top].key)top=i;
        if(a[i].c<=allowance) {
            double z=a[i].key+(mu-unit)*a[i].c;
            if(z>fitValue)fitValue=z,fit=i;
        }
    }
    if constexpr(Cap==1) {
        a[0]=a[top];count=1;return;
    }
    int drop=-1;
    double worst=1e100;
    for(int i=0;i<count;i++) {
        if(i==cheapId || i==top || (Cap>=3 && i==fit))continue;
        ll nearest=INF;
        for(int j=0;j<count;j++)if(i!=j)
            nearest=min(nearest,abs(a[i].c-a[j].c));
        double z=a[i].key-.18*mu*max(0LL,a[i].c-allowance)
                 +.11*mu*min(nearest,B/100);
        if(z<worst)worst=z,drop=i;
    }
    if(drop<0)drop=top==0?1:0;
    a[drop]=a[--count];
}

/** 在同一集合和端点上维护有限容量的未来目标包络。 */
inline void insert(Label* a,int& count,const Label& candidate,const Step& s) {
    if constexpr(Cap==1) {
        if(!count || candidate.key>a[0].key)a[0]=candidate;
        count=1;
        return;
    }
    for(int i=0;i<count;) {
        if(dominates(a[i],candidate,s))return;
        if(dominates(candidate,a[i],s))a[i]=a[--count];
        else ++i;
    }
    a[count++]=candidate;
    if(count>Cap)trim(a,count,B-s.plan);
}

/** 利用反向界剪枝，按原始整数目标比较所有到达终点的标签。 */
bool optimize(double end,double lambda) {
    if(nv<2 || !ne || seconds()>=end)return false;
    unit=double(max(1,best.g))/B;
    rho=max(1,best.g)*.000002;
    double gap;
    ll predicted;
    if(!backward(end,1.,gap,predicted) || gap<=1e-7)return false;

    // 若切线最优路径超支，用当前解与预测解之间的斜率收紧上界。
    if(predicted>B && best.g && seconds()+.0003<end) {
        double delta=gap/(unit*max(1LL,predicted-best.c));
        double next=1.+clamp(.89*delta,0.,max(3.,lambda*1.6));
        if(next>1.0001) {
            if(!backward(end,next,gap,predicted) || gap<=1e-7)return false;
        }
    }

    label[0]={c0,Q-mu*c0,Q,0,0,-1,-1};
    vertex[0].head=0;
    int used=1,finish=nv-1;
    double high=record;
    Label winner{};
    bool found=false;
    for(int i=0;i<finish;i++) {
        if(!(i&63) && seconds()>=end)return false;
        const Vertex& u=vertex[i];
        if(u.head<0)continue;
        for(int j=u.begin;j<vertex[i+1].begin;j++) {
            const Step& s=edge[j];
            if(s.upper<Bad/2)continue;
            Vertex& v=vertex[s.to];
            Label candidates[Cap+1];
            int count=0;
            for(int p=u.head;p>=0;p=label[p].link) {
                const Label& a=label[p];
                ll cost=a.c+s.fee;
                if(cost+v.low>B)continue;
                int gain=S[a.x][s.x],risk=R[a.x][s.x];
                double seam=gain-rho*risk;
                if(a.key+seam+s.upper<threshold-1e-6)continue;
                Label t{cost,a.key+seam-mu*s.fee,
                        a.g+gain,a.e+risk,s.x,p,-1};
                if(s.to==finish) {
                    double z=t.g*exp(-double(cost)/B-.000002*t.e);
                    if(z>high)high=z,winner=t,found=true;
                } else insert(candidates,count,t,s);
            }
            for(int k=0;k<count;k++) {
                candidates[k].link=v.head;
                label[used]=candidates[k];
                v.head=used++;
            }
        }
    }
    if(!found)return false;

    Route result{};
    int pos=n;
    for(Label t=winner;t.x;t=label[t.parent]) {
        if(!pos)return false;
        result.a[pos--]=t.x;
    }
    if(pos)return false;
    result.count();
    if(result.c!=winner.c || result.g!=winner.g || result.e!=winner.e ||
       result.c>B || !legal(result))return false;
    double old=record;
    keep(result);
    return record>old;
}

/** 合并搜索轨迹和旋转链产生的前缀，枚举同层之间的全部接续。 */
bool fuse(double end,double lambda) {
    if(!size)return false;
    if(size==1 && !memcmp(pool[0].a+1,best.a+1,n*sizeof(int))) {
        size=0;
        return false;
    }
    memcpy(pool[size++].a,best.a,(n+2)*sizeof(int));
    int count=size;
    size=0;
    nv=1;ne=0;
    vertex[0]={0,0,0,-1,0};

    struct Prefix {U64 key;int sum,id;};
    Prefix layer[2][Pool];
    layer[0][0]={0,0,0};
    U64 keys[Pool]={};
    int sums[Pool]={},outputs[Pool]={},prevCount=1;
    for(int i=1;i<=n;i++) {
        if(!(i&31) && seconds()>=end)return false;
        Prefix *prev=layer[(i-1)&1],*next=layer[i&1];
        int nextCount=0;
        for(int k=0;k<count;k++) {
            int x=pool[k].a[i];
            keys[k]^=salt[x];sums[k]+=x;outputs[k]+=O[x];
            int j=0;
            while(j<nextCount &&
                  (next[j].key!=keys[k] || next[j].sum!=sums[k]))++j;
            if(j==nextCount) {
                if(nv>=MaxV)return false;
                next[nextCount++]={keys[k],sums[k],nv};
                vertex[nv++]={0,0,0,-1,outputs[k]};
            }
        }
        for(int a=0;a<prevCount;a++) {
            int from=prev[a].id;
            vertex[from].begin=ne;
            for(int b=0;b<nextCount;b++) {
                int x=next[b].sum-prev[a].sum;
                if(unsigned(x-1)>=unsigned(n) ||
                   (prev[a].key^salt[x])!=next[b].key)continue;
                int to=next[b].id;
                if(i<L[x] || i>H[x] ||
                   vertex[from].output+O[x]!=vertex[to].output)continue;
                if(ne>=MaxE)return false;
                connect(from,to,x);
            }
        }
        prevCount=nextCount;
    }
    return prevCount==1 && optimize(end,lambda);
}

#if MOSAIC_CHAINS
// 将排列划成若干连续区间，每个区间保序、旋转或交换首尾块。
// 相邻区间共用一处接缝，因此不能分别按独立移动的收益选取。
// F[i][d] 表示前 i 块已排好，末任务来自第 i-d 块。
// 固定下个旋转中心后，最佳前驱与旋转右端无关，故总复杂度为 O(nw²)。
constexpr int Reach=40;
struct Parent {
    short start;
    unsigned char gap,kind;
};
float dp[N][Reach+1];
Parent trace[N][Reach+1];

/** 产生稠密或稀疏切口，联合优化整条旋转链并提交真实目标。 */
bool chain(Route& t,int center,int mode,double end) {
    if(seconds()>=end)return false;
    int span=mode==2?n:min(n,mode==0?64+pick(85):94+pick(123));
    int left=clamp(center-span/2,0,n-span),right=left+span;
    bool compact=mode==2?pick(4)!=0:pick(4)==0;
    int width=mode==2?16+pick(20):13+pick(18);
    float density=.26f+uniform01()*.31f;
    float shake=mode==0?.105f+uniform01()*.125f:0.f;
    double rate=mult;
    if(mode==2 && mult>1.04) {
        if(pick(2))rate=1.+(mult-1.)*(.32+.46*uniform01());
        else rate=mult*(1.08+.39*uniform01());
    }
    double costPrice=slope*rate;
    int cut[N],group[N]={},head[N],tail[N],early[N],late[N];
    int pred[N],succ[N],blocked[N]={},reach[N]={};
    float old[N];
    int k=0;
    cut[0]=left;
    for(int i=left+1;i<=right;i++) {
        int x=t.a[i],y=t.a[i+1];
        if(compact && i<right) {
            float chance=density+.32f*original[x][y];
            if(best.a[best.pos[x]+1]!=y)chance+=.38f;
            if(uniform01()>clamp(chance,.13f,.97f))continue;
        }
        cut[++k]=i;
    }
    if(k<2)return false;
    width=min(width,k);
    for(int i=0;i<=k;i++) {
        tail[i]=t.a[cut[i]];
        head[i]=t.a[cut[i]+1];
        old[i]=original[tail[i]][head[i]];
        if(shake)old[i]+=shake*(gumbel()+.18f);
        fill(dp[i],dp[i]+width+1,NEG);
        if(!i)continue;
        early[i]=late[i]=n;
        pred[i]=0;succ[i]=n+1;
        for(int p=cut[i-1]+1;p<=cut[i];p++) {
            int x=t.a[p];
            group[x]=i;
            early[i]=min(early[i],p-L[x]);
            late[i]=min(late[i],H[x]-p);
            for(int y:in[x])if(t.pos[y]<=cut[i-1])
                pred[i]=max(pred[i],t.pos[y]);
            for(int y:out[x])if(t.pos[y]>cut[i])
                succ[i]=min(succ[i],t.pos[y]);
        }
    }
    dp[0][0]=0;
    int finalGap=0;
    float finalValue=0;
    for(int a=0;a<=k;a++) {
        if(!(a&15) && seconds()>=end)return false;
        const float* row=dp[a];
        int last=reach[a];

        // 保持下一块原样，同时结清上一个区间的末端接缝。
        float keepValue=row[0];
        int from=0;
        for(int d=1;d<=last;d++) {
            float z=row[d]+old[a]-original[tail[a-d]][head[a]];
            if(z>keepValue)keepValue=z,from=d;
        }
        if(a==k) {
            finalGap=from;finalValue=keepValue;
            break;
        }
        dp[a+1][0]=keepValue;
        trace[a+1][0]={short(a),(unsigned char)from,0};
        int limit=n,midEarly=n,midLate=n;
        for(int b=a+1;b<=min(k-1,a+width);b++) {
            if(b>a+1) {
                midEarly=min(midEarly,early[b]);
                midLate=min(midLate,late[b]);
            }
            if(limit) {
                limit=min(limit,late[b]);
                if(limit)for(int p=cut[b-1]+1;p<=cut[b];p++)
                    for(int y:out[t.a[p]])blocked[group[y]]=a+1;
            }
            int len=cut[b]-cut[a];
            bool rotateOK=limit>=cut[b+1]-cut[b] &&
                          early[b+1]>=len && blocked[b+1]!=a+1;
            int shift=(cut[b+1]-cut[b])-(cut[a+1]-cut[a]);
            bool exchange=b>a+1 &&
                late[a+1]>=cut[b+1]-cut[a+1] &&
                early[b+1]>=len &&
                pred[b+1]<=cut[a] && succ[a+1]>cut[b+1] &&
                shift>=-midEarly && shift<=midLate;
            if(!rotateOK && !exchange) {
                if(!limit && late[a+1]<cut[b+1]-cut[a+1])break;
                continue;
            }

            // 接入 b 后的任务，所有可能的右端复用这一前驱。
            float entry=NEG;
            int prev=0;
            for(int d=0;d<=last;d++) {
                float z=row[d]-original[tail[a-d]][head[b]];
                if(z>entry)entry=z,prev=d;
            }
            entry+=old[a]+old[b];
            if(exchange) {
                int c=b+1,d=b-a;
                Move move{cut[a],cut[a+1],cut[b],cut[c]};
                float z=entry+old[a+1]
                       -original[tail[b]][head[a]]
                       -original[tail[c]][head[a+1]]
                       -float(costPrice*move.charge(t));
                if(z>dp[c][d]) {
                    dp[c][d]=z;
                    trace[c][d]={short(a),(unsigned char)prev,2};
                    reach[c]=max(reach[c],d);
                }
            }
            if(!rotateOK)continue;
            int u=t.u[cut[b]]-t.u[cut[a]];
            int v=t.v[cut[b]]-t.v[cut[a]];
            for(int c=b+1;c<=min(k,b+width);c++) {
                if(cut[c]-cut[b]>limit || early[c]<len ||
                   blocked[c]==a+1)break;
                ll fee=1LL*(t.u[cut[c]]-t.u[cut[b]])*v
                      -1LL*(t.v[cut[c]]-t.v[cut[b]])*u;
                float z=entry-original[tail[c]][head[a]]
                       -float(costPrice*fee);
                int d=c-b;
                if(z>dp[c][d]) {
                    dp[c][d]=z;
                    trace[c][d]={short(a),(unsigned char)prev,1};
                    reach[c]=max(reach[c],d);
                }
            }
        }
    }
    if(finalValue<=.00001f)return false;

    // 从右向左应用互不重叠的区间，所有位置与原始切口一致。
    Route result=t;
    int count=0;
    for(int i=k,d=finalGap;i;) {
        Parent p=trace[i][d];
        if(p.kind) {
            int b=i-d;
            Move move{cut[p.start],cut[b],cut[p.kind==2?i-1:b],cut[i]};
            if(!move.ok(result))return false;
            move.play(result);
            ++count;
        }
        i=p.start;d=p.gap;
    }
    if(!count || !legal(result))return false;
    keep(result);
    sample(result);
    if(mode!=2)t=result;
    return true;
}
#endif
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
                // 即使本轮被中断，也保存已经完成的降费结果。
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

#if MOSAIC_RESCUE
namespace Rescue {
// 只在尚无预算内排列时启用。抽出若干可动任务，背景保持相对顺序，
// 对所有插入位置和抽出任务的排列联合求最低费用。
constexpr int K=8,M=1<<K;
int slots[N],total;
unsigned char route[N][M];
ll dp[2][M];
double logTable[65536];

/** 对选出的任务做全局再插入，依赖拆成背景前缀下界和子集要求。 */
void reinsert(double end) {
    int k=min(K,total);
    int id[N]={},x[K],fixed[N],rank[N]={},need[N]={},low[N]={};
    int anchor=pick(total);
    int radius=pick(3)?8+pick(41):total;
    for(int i=0;i<k;i++) {
        int y=0;
        for(int trial=0;trial<24 && !y;trial++) {
            int j=clamp(anchor+pick(2*radius+1)-radius,0,total-1);
            int z=cheap.a[slots[j]];
            if(i && trial<5 && pick(2)) {
                int v=x[pick(i)];
                const auto& adj=pick(2)?in[v]:out[v];
                if(!adj.empty())z=adj[pick(int(adj.size()))];
            }
            if(!id[z] && L[z]<H[z])y=z;
        }
        if(!y) {
            int a=pick(total);
            for(int j=0;j<total;j++) {
                int z=cheap.a[slots[(a+j)%total]];
                if(!id[z]){y=z;break;}
            }
        }
        if(!y)return;
        x[i]=y;id[y]=1<<i;
    }
    int len=0,prefix[N]={};
    for(int i=1;i<=n;i++) {
        int y=cheap.a[i];
        if(!id[y]) {
            fixed[++len]=y;
            rank[y]=len;
            prefix[len]=prefix[len-1]+O[y];
        }
    }
    for(int y=1;y<=n;y++)for(int z:in[y]) {
        if(id[z])need[y]|=id[z];
        else low[y]=max(low[y],rank[z]);
    }
    int full=(1<<k)-1,sum[M]={},bits[M]={};
    for(int s=1;s<=full;s++) {
        int p=s&(s-1);
        sum[s]=sum[p]+O[x[__builtin_ctz(unsigned(s))]];
        bits[s]=bits[p]+1;
    }
    fill(dp[0],dp[0]+full+1,LLONG_MAX);
    dp[0][0]=c0;
    for(int i=0;i<=len;i++) {
        if(!(i&15) && seconds()>=end)return;
        ll* row=dp[i&1];
        ll* next=dp[(i&1)^1];
        fill(next,next+full+1,LLONG_MAX);
        for(int s=0;s<=full;s++)if(row[s]!=LLONG_MAX) {
            int pos=i+bits[s]+1;
            ll output=prefix[i]+sum[s];
            if(i<len) {
                int y=fixed[i+1];
                if(pos>=L[y] && pos<=H[y] && !(need[y]&~s)) {
                    ll v=row[s]+output*P[y];
                    if(v<next[s])next[s]=v,route[i+1][s]=0;
                }
            }
            for(int rem=full^s;rem;rem&=rem-1) {
                int j=__builtin_ctz(unsigned(rem)),y=x[j];
                if(pos<L[y] || pos>H[y] || low[y]>i || (need[y]&~s))continue;
                int to=s|(1<<j);
                ll v=row[s]+output*P[y];
                if(v<row[to])row[to]=v,route[i][to]=(unsigned char)(j+1);
            }
        }
    }
    if(dp[len&1][full]>=cheap.c)return;
    Route ans{};
    int i=len,s=full;
    for(int p=n;p>=1;p--) {
        int j=route[i][s];
        if(j)ans.a[p]=x[j-1],s^=1<<(j-1);
        else {
            if(!i)return;
            ans.a[p]=fixed[i--];
        }
    }
    ans.count();
    if(ans.c==dp[len&1][full] && legal(ans))keep(ans);
}

/** 选择自由槽上的旋转或块交换，以费用温度允许暂时退步。 */
inline void perturb(Route& t,double temperature) {
    int f=pick(total),mode=pick(16);
    int reach=mode<4?2:mode<9?7:mode<13?24:mode<15?70:total-1;
    int g=(f+1+pick(min(reach,total-1)))%total;
    if(f>g)swap(f,g);
    int l=slots[f],r=slots[g],length=r-l+1;
    int shape=pick(16);
    Move move{l-1,l,r-1,r};
    if(shape>=6) {
        int len=pick(10)<6?1:2+pick(5);
        if(shape<13) {
            len=min(len,length-1);
            int pivot=pick(2)?l-1+len:r-len;
            move={l-1,pivot,pivot,r};
        } else {
            int a=min(len+1,length/2);
            int b=shape==15?min(1+pick(5),length-a):a;
            move={l-1,l-1+a,r-b,r};
        }
    }
    ll diff=move.charge(t);
    if(diff>0 && diff>temperature*logTable[rnd()&65535])return;
    if(move.ok(t))move.play(t);
}

/** 交替进行费用退火、单调换槽和任意位置再插入，保存独立最低费用解。 */
void search(double end) {
    total=0;
    for(int i=1;i<=n;i++)if(L[cheap.a[i]]<H[cheap.a[i]])slots[total++]=i;
    if(total<2)return;
    for(int i=0;i<65536;i++)logTable[i]=-log((i+.5)/65536.);
    double mean=max(1.,double(cheap.u[n])*cheap.v[n]/n/n);
    Route initial=cheap;
    for(int run=0;record<0 && seconds()<end;run++) {
        Route t=(run>=3 && run%4==3)?initial:cheap;
        double start=run==0?5.5:run%4==3?5.+uniform01()*9:
                     .28+uniform01()*2.4;
        int batches=(run==0?11:run%4==3?13:5)*n;
        for(int b=0;b<batches;b++) {
            if(seconds()>=end)return;
            double temp=mean*start*exp(-7.7*b/batches);
            for(int j=0;j<384;j++) {
                perturb(t,temp);
                if(t.c<=B) {
                    t.count();
                    if(legal(t))keep(t);
                    return;
                }
            }
            if(t.c<cheap.c) {
                t.count();
                if(!legal(t))break;
                keep(t);
            }
        }
        Fee::improve(end);
        if(record<0)Fee::slots(end);
        for(int i=0;i<(run?32:64) && record<0 && seconds()<end;i++)
            reinsert(end);
        if(record<0)Fee::improve(end);
    }
}
}
#endif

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
    double chainBudget=.001;
    int chainTries=0,chainHits=0;
    while(seconds()<end) {
        double cycleStart=seconds();
        double f=(cycleStart-begin)/(end-begin);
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
        int sampleStep=max(16,rounds/(Mosaic::W-7));
        bool collect=!repair && !hot && (burst || f>.30);
        if(collect) {
            Mosaic::size=0;
            Mosaic::sample(cur);
        }
        for(int i=0;i<=n;i++) {
            int x=cur.a[i];
            previous[x]=cur.a[i+1];
        }
#if MOSAIC_CHAINS
        // 使用本轮实际耗时控制动态规划的投入，失败时减少调用频率。
        double spent=0;
        auto enrich=[&](int center,int mode) {
            if(!collect || chainBudget<=0 || seconds()+.0006>=end)return;
            double start=seconds(),old=record;
            Mosaic::sample(cur);
            bool moved=Mosaic::chain(cur,center,mode,end);
            double elapsed=seconds()-start;
            spent+=elapsed;
            chainBudget-=elapsed;
            if(mode) {
                ++chainTries;
                chainHits+=record>old || (moved && mode==1);
                if(chainTries>=48)chainTries/=2,chainHits/=2;
            }
        };
        if(collect && burst && !pick(4))enrich(root,0);
#endif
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
#if MOSAIC_CHAINS
            // 扰动结束时联合修复相邻区间，之后继续接缝搜索。
            if(collect && z==rounds*5/8) {
                int at=nd?cur.pos[changed[pick(nd)]]:root;
                enrich(at,1);
            }
#endif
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
        if(collect && seconds()+.001<end) {
            Mosaic::sample(cur);
#if MOSAIC_CHAINS
            // 全程稀疏切口允许完整长段参与重排，产物只进入轨迹池。
            if(chainBudget>0)enrich(root,2);
            double share=chainTries<10?.11:
                         chainHits*3>=chainTries?.145:
                         chainHits*9>=chainTries?.095:.045;
            chainBudget=min(.005,chainBudget+
                max(0.,seconds()-cycleStart-spent)*share);
#endif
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
        if(record<0)minimumDP();
        exact(1,c0,0,{});
    } else {
        pathPricing(true);pathPricing(false);
        for(int i=0;i<8;i++)for(int r=0;r<2;r++)construct(r,i);
        if(record<0 && n<=20)minimumDP();
        if(fixedCount<n && cheap.c!=LLONG_MAX) {
            double end=deadline-.003;
            if(record<0)Fee::improve(min(end,seconds()+.06));
            if(record<0)Fee::slots(min(end,seconds()+.10));
#if MOSAIC_RESCUE
            if(record<0 && seconds()+.01<end) {
                double now=seconds();
                Rescue::search(now+.83*(end-now));
            }
#endif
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