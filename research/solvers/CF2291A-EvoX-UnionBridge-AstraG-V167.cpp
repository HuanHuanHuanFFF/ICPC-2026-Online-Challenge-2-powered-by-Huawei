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
using ll=long long;
using U64=uint64_t;
using Clock=chrono::steady_clock;
const auto started=Clock::now();
constexpr double deadline=SEARCH_MS*.001;
constexpr int N=504;
constexpr float NEG=-1e20f;

/** 从启动时刻计时，读入和预处理均占用搜索预算。 */
inline double seconds() {
    return chrono::duration<double>(Clock::now()-started).count();
}

int n,m,Q,L[N],H[N],O[N],P[N],S[N][N],R[N][N];
ll B,c0;
vector<int> in[N],out[N],topo;
bitset<N> before[N],after[N];
int fixedCount,openWindows;
bool wide,pinned,repair,chainGraph;

unsigned seed=172944199;
inline unsigned rnd() {
    seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;
    return seed;
}
inline int pick(int k) {return (U64(rnd())*k)>>32;}
inline float uniform01() {return (rnd()+1.)*2.3283064365386963e-10;}
float noise[65536];
unsigned short noiseIndex;
inline float gumbel() {return noise[++noiseIndex];}

struct Input {
    char buf[1<<16];
    int k=0,s=0;
    inline int get() {
        if(k==s)k=0,s=int(fread(buf,1,sizeof buf,stdin));
        return k<s?buf[k++]:-1;
    }

    /** 把输入实数精确转换成千分单位。 */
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

    /** 重建发生变化的区间及其前缀量。 */
    inline void rebuild(int l,int r) {
        for(int i=l;i<=r;i++) {
            int x=a[i];
            pos[x]=i;
            u[i]=u[i-1]+O[x];
            v[i]=v[i-1]+P[x];
        }
    }

    /** 由完整排列精确重算费用、收益和风险。 */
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
} cur,best,cheap;

double record=-1;

/** 分别保存最低费用解和预算内真实得分最高解。 */
inline void keep(const Route& t) {
    if(t.c<cheap.c)cheap=t;
    if(t.c<=B) {
        double z=t.value();
        if(z>record)best=t,record=z;
    }
}

/** 检查排列、依赖、时间窗及所有增量字段。 */
bool legal(const Route& t) {
    int p[N]={};
    for(int i=1;i<=n;i++) {
        int x=t.a[i];
        if(x<1 || x>n || p[x] || i<L[x] || i>H[x])return false;
        p[x]=i;
    }
    for(int i=1;i<=n;i++)for(int y:out[i])if(p[i]>=p[y])return false;
    Route r=t;r.count();
    return r.c==t.c && r.g==t.g && r.e==t.e;
}

/** 传递约简后统计链的长度和分叉比例。 */
void classify() {
    int di[N]={},de[N]={},depth[N]={};
    int longest=0,links=0,serial=0,branch=0,inside=0;
    for(int x:topo) {
        depth[x]=max(depth[x],1);
        longest=max(longest,depth[x]);
        for(int y:out[x])if((after[x]&before[y]).none()) {
            ++di[y];++de[x];++links;
            depth[y]=max(depth[y],depth[x]+1);
        }
    }
    for(int i=1;i<=n;i++) {
        if(di[i]<=1 && de[i]<=1) {
            serial+=di[i]+de[i]>0;
            inside+=di[i] && de[i];
        } else ++branch;
    }
    chainGraph=n>=35 && n-fixedCount>=24 && longest>=4 &&
        ((serial*2>=n && branch*4<n && inside*7>=n) ||
         (serial*3>=n && longest>=8 && links*2<3*n && branch*3<n));
}

/** 计算依赖闭包，并用祖先和后继的可调度位置收紧窗口。 */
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
    for(int x=1;x<=n;x++) {
        L[x]=int(io.read());H[x]=int(io.read());
        openWindows+=H[x]-L[x]==n-1;
        deg[x]=int(in[x].size());
        if(!deg[x])topo.push_back(x);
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
    classify();
    cheap.c=LLONG_MAX;
    for(float& x:noise)x=-logf(-logf(min(uniform01(),.9999999f)));
}

double priorityPath[2][N];

/** 参数化最长路估计从每个任务出发的最高密度链段。 */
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

/** 在最早饱和的截止日前按多种优先级正向或反向调度。 */
void construct(bool rev,int mode) {
    int lb[N],ub[N],cnt[N]={},deg[N];
    bool used[N]={};
    Route t{};
    for(int x=1;x<=n;x++) {
        lb[x]=rev?n+1-H[x]:L[x];
        ub[x]=rev?n+1-L[x]:H[x];
        ++cnt[ub[x]];
        deg[x]=int(rev?out[x].size():in[x].size());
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

/** 小规模实例枚举所有满足约束的拓扑序。 */
void exact(int k,ll c,int len,bitset<N> used) {
    if(c>B || exactExpired)return;
    if(!(++exactVisits&16383) && seconds()>=deadline-.003) {
        exactExpired=true;return;
    }
    if(k>n) {cur.count();keep(cur);return;}
    for(int i=1;i<=n;i++)if(!used[i] && L[i]<=k && H[i]>=k &&
                              (before[i]&~used).none()) {
        cur.a[k]=i;used[i]=1;
        exact(k+1,c+1LL*len*P[i],len+O[i],used);
        used[i]=0;
    }
}

/** 子集动态规划寻找小规模预算内首解。 */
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
        int mask=size-1;
        for(int i=n;i>0;--i) {
            int x=parent[mask];
            cur.a[i]=x;mask^=1<<(x-1);
        }
        cur.count();keep(cur);
    }
}

constexpr int K=24;
struct List {int size,to[K];};
List go[N],backTo[N];
float loss[N][N],original[N][N];
double scale,slope,mult=1,price;
int quality;

/** 行列减价估计端口机会成本，并生成两个方向的候选弧。 */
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

// 将区间内 A B C 变成 C B A。B 为空时退化为三切口旋转。
struct Move {
    int a,b,c,d;

    /** 前缀向量的叉积给出三段全部交叉费用增量。 */
    inline ll charge(const Route& t) const {
        return 1LL*(t.u[d]-t.u[b])*(t.v[c]-t.v[a])
              -1LL*(t.v[d]-t.v[b])*(t.u[c]-t.u[a]);
    }

    /** 按各段统一偏移检查时间窗和跨段依赖。 */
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

    /** 枚举本次移动替换的所有接缝。 */
    template<class F> inline void arcs(F f) const {
        f(a,c);f(b,d);f(d,b==c?a:b);
        if(b!=c)f(c,a);
    }

    /** 执行块重排，并精确维护三个目标。 */
    void play(Route& t) const {
        t.c+=charge(t);
        arcs([&](int i,int j) {
            int x=t.a[i],y=t.a[i+1],z=t.a[j+1];
            t.g+=S[x][z]-S[x][y];
            t.e+=R[x][z]-R[x][y];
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
int winner,splitRate;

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

    /** 缓存切口与根切口之间的价格和前缀差。 */
    inline Side& use(int i) {
        if(!(ready[i]&1)) {
            ready[i]|=1;
            side[i]={old(i),loss[t.a[h]][t.a[i+1]],loss[t.a[i]][t.a[h+1]],
                     t.u[i]-t.u[h],t.v[i]-t.v[h]};
        }
        return side[i];
    }

    /** 连续扫描时以覆盖区间代替逐项初始化标记。 */
    inline const Side& nearby(int i) {
        if(i<low || i>high) {
            if(i<low)low=i;else high=i;
            side[i]={old(i),loss[t.a[h]][t.a[i+1]],loss[t.a[i]][t.a[h+1]],
                     t.u[i]-t.u[h],t.v[i]-t.v[h]};
        }
        return side[i];
    }

    /** 每个结点保留少量最有希望继续修复的接缝。 */
    inline void store(Move move,float key,float gain,int port) {
        auto a=state.next;
        int k=min(count,Width-1);
        while(k && a[k-1].key<key)a[k]=a[k-1],--k;
        a[k]={move,key,gain,port};
        if(count<Width)++count;
        if(count==Width)threshold=a[Width-1].key;
    }

    /** 三切口旋转同时估算立即收束和继续修复的收益。 */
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

    /** 计算任意长度的四切口交换及最值得修复的新弧。 */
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

    /** 等长块可以越过固定位置。 */
    inline void bridge(int a,int c,int len) {
        int b=a+len,d=c+len;
        if(a<0 || d>n || b>=c)return;
        if(H[t.a[a+1]]<=c || L[t.a[c+1]]>a+1)return;
        four<false>(a,b,c,d);
    }

    /** 连续扩张旋转区间，遇到不可跨越的约束立即停止。 */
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

    /** 缓存中间切口两侧任务可到达的位置范围。 */
    inline bool possible(int a,int b,int c) {
        if(!(ready[b]&2)) {
            int x=t.a[b],y=t.a[b+1],l=L[y]-1,r=H[x];
            for(int z:in[y])l=max(l,t.pos[z]);
            for(int z:out[x])r=min(r,t.pos[z]-1);
            lo[b]=short(l);hi[b]=short(r);ready[b]|=2;
        }
        return a>=lo[b] && c<=hi[b];
    }

    /** 检查远端两个切口是否能与根构成有向旋转。 */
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

    /** 从候选表挑选扣除原接缝代价后最便宜的切口。 */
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

    /** 从两个方向延伸候选弧，补充远距离旋转。 */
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

    /** 固定分离子环的两个切口，联合求解其余两个重接切口。 */
    template<bool rev> void split(int a,int c) {
        int w=c-a;
        if(w<2 || c>=n)return;
        auto task=[&](int i){return t.a[rev?n+1-i:i];};
        auto pos=[&](int x){return rev?n+1-t.pos[x]:t.pos[x];};
        auto early=[&](int i,int x){return rev?H[x]-(n+1-i):i-L[x];};
        auto late=[&](int i,int x){return rev?n+1-i-L[x]:H[x]-i;};
        int ext=min({n-c,5+190/w,active?20:35});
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
            if(first<=b)continue;
            int l=max(1,b-a-leftSlack);
            int r=min({right,slack[b]-(c-b),b-a+rightSlack});
            for(int z=l;z<=r;z++) {
                int d=c+z;
                if constexpr(rev)four<true>(n-d,n-c,n-b,n-a);
                else four<true>(a,b,c,d);
            }
        }
    }

    /** 按两条候选重接弧的联合价格提名子环。 */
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

    /** 组合三切口、四切口和固定槽交换三个邻域。 */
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

/** 最佳优先接续搜索，各分支以位掩码继承自己的禁忌弧。 */
bool tree(int h,int depth) {
    cap=depth;
    // 根结点直接引用当前排列，只有实际展开的分支才复制。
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

namespace Frontier {
// 新机制：搜索一个区间内的二分顺序。
// 携带集合沿依赖闭包增长，另一个集合提前执行，两边均保持原相对次序。
// 随机粘合优质接缝，允许整组任务跨越多个彼此分离的链段。
// 接缝暂时按修复后的估价付款，费用则始终按真实交叉项计算。
// 选中的逆序作为暂时依赖，让新次序有时间重建相邻关系。

int age[N],epoch;
int leftBound,rightBound;
int forceU,forceV;
float ceiling,tail,temperature,bond,high;
double feeWeight;
int minSpan,minArea;
bool feeMode;
int candidate[N],saved[N];
int savedStart,savedEnd,savedDir;
float savedGain;
int savedU,savedV;

/** 限制坏接缝的暂时损失，保留好接缝之间的真实差异。 */
inline float clipped(float x) {
    return x<=ceiling?x:ceiling+(x-ceiling)*tail;
}

/** 按扫描方向读取有向接缝。 */
template<int D>
inline float link(int x,int y) {
    return clipped(D==1?original[x][y]:original[y][x]);
}

/** 从一个端点出发，在线枚举闭包稳定二分的全部可行终点。 */
template<int D>
void scan(int start,int span) {
    int limit=min(span,D==1?n-start+1:start);
    if(limit<minSpan)return;
    const int *a=cur.a;
    auto at=[&](int k){return a[start+D*k];};
    bitset<N> required;
    int carried=0,advanced=0,room=n+1;
    int lastA=at(-1),lastC=0,first=at(0);
    int runs=0,area=0;
    ll sumO=0,sumP=0,saving=0;
    float delta=0;
    bool lastWasCarry=false;
    int blockLimit=2+pick(7);
    float glue=bond*(.65f+.7f*uniform01());

    for(int i=0;i<limit;) {
        int j=i;
        bool carry=i==0 || required[at(i)];
        // 形成短刚性块。块内任一任务被闭包要求，整块一起携带。
        while(j+1<limit && j-i+1<blockLimit) {
            int x=at(j),y=at(j+1);
            float w=D==1?original[x][y]:original[y][x];
            float p=feeMode?.12f:clamp((ceiling-w)*glue,0.f,.91f);
            if(uniform01()>=p)break;
            ++j;
            carry|=required[at(j)];
        }

        int count=j-i+1;
        int x=at(i),y=at(j),old=at(i-1);
        if(carry) {
            if(!lastWasCarry && ++runs>9)break;
            delta+=link<D>(old,x);
            if(lastC)delta-=link<D>(lastC,x);
            for(int q=i;q<=j;q++) {
                int u=at(q),p=start+D*q;
                candidate[q]=1;
                required|=D==1?after[u]:before[u];
                int slack=D==1?H[u]-p:p-L[u];
                room=min(room,advanced+slack);
                sumO+=O[u];sumP+=P[u];
            }
            carried+=count;
            lastC=y;
            lastWasCarry=true;
        } else {
            if(advanced+count>room)break;
            ll go=0,gp=0;
            for(int q=i;q<=j;q++) {
                int u=at(q),p=start+D*q;
                if((D==1?p-L[u]:H[u]-p)<carried)return;
                candidate[q]=0;
                go+=O[u];gp+=P[u];
            }
            // 每个提前块恰好跨越当前全部携带任务。
            saving+=D*(sumO*gp-sumP*go);
            area+=carried*count;
            advanced+=count;
            delta+=link<D>(old,x)-link<D>(lastA,x);
            lastA=y;
            lastWasCarry=false;

            if(j+1>=minSpan && area>=minArea && (feeMode || advanced>=3)) {
                int next=at(j+1);
                float seam=delta+link<D>(y,next)-link<D>(y,first)-link<D>(lastC,next);
                float gain=seam+float(saving*feeWeight);
                if(feeMode && saving<=0) {
                    i=j+1;continue;
                }
                int u=D==1?y:first,v=D==1?first:y;
                float key=gain;
                if(!feeMode) {
                    // 面积是本次真正改变的任务对数，鼓励跨越局部障碍。
                    key/=.95f+.065f*runs;
                    key+=.074f*logf(float(1+area))+.055f*min(runs,4);
                    key-=.105f*max(0,7-(epoch-age[u]));
                    key-=.105f*max(0,7-(epoch-age[v]));
                    key+=temperature*gumbel();
                }
                if(key>high) {
                    high=key;savedGain=gain;
                    savedStart=start;savedEnd=start+D*j;savedDir=D;
                    savedU=u;savedV=v;
                    memcpy(saved,candidate,(j+1)*sizeof(int));
                }
            }
        }
        i=j+1;
    }
}

/** 在多种粘合强度下寻找能改变大量相对次序的闭包移动。 */
bool propose(double end,bool feeOnly) {
    if(n<12 || seconds()>=end)return false;
    feeMode=feeOnly;
    ++epoch;
    high=NEG;savedStart=0;
    float l[N];
    for(int i=0;i<=n;i++)l[i]=original[cur.a[i]][cur.a[i+1]];
    int quantile=(n+1)*(48+pick(36))/100;
    nth_element(l,l+quantile,l+n+1);
    ceiling=feeOnly?0:l[quantile]+.045f+.16f*uniform01();
    tail=feeOnly?0:.025f+.13f*uniform01();
    temperature=.09f+.12f*uniform01();
    bond=1.6f+3.2f*uniform01();
    feeWeight=feeOnly?price:price*(1.05+.72*uniform01());
    minSpan=feeOnly?3:min(n/3,8+pick(30));
    minArea=feeOnly?1:12+pick(68);

    int trials=feeOnly?min(640,2*n):min(420,110+n);
    int span=min(n,40+pick(155));
    if(!pick(5))span=n;
    for(int s=0;s<trials;s++) {
        if(!(s&31) && seconds()>=end)return false;
        bool right=pick(2);
        int pos=1+pick(n);
        if(feeOnly && s<2*n)pos=1+s/2,right=(s&1);
        else if(!feeOnly && pick(3)) {
            float top=NEG;
            for(int j=0;j<4;j++) {
                int p=1+pick(n);
                int cut=right?p-1:p;
                float z=original[cur.a[cut]][cur.a[cut+1]]+.38f*gumbel();
                if(z>top)top=z,pos=p;
            }
        }
        if(right)scan<1>(pos,span);
        else scan<-1>(pos,span);
    }
    if(!savedStart || (!feeOnly && savedGain< -4.5f))return false;
    Route t=cur;
    int k=0,len=abs(savedEnd-savedStart)+1;
    for(int type=0;type<2;type++)
        for(int i=0;i<len;i++)if(saved[i]==type)
            t.a[savedStart+savedDir*k++]=cur.a[savedStart+savedDir*i];
    t.count();
    if(!legal(t) || (feeOnly && t.c>=cur.c))return false;
    cur=t;keep(cur);
    leftBound=min(savedStart,savedEnd);
    rightBound=max(savedStart,savedEnd);
    forceU=savedU;forceV=savedV;
    age[forceU]=age[forceV]=epoch;
    return true;
}

/** 临时固定一个已经实现的逆序，允许其余任务自由重排。 */
struct Gate {
    int u=0,v=0;
    void lock() {
        if(!forceU || !forceV || cur.pos[forceU]>=cur.pos[forceV])return;
        u=forceU;v=forceV;
        out[u].push_back(v);
        in[v].push_back(u);
    }
    void release() {
        if(!u)return;
        out[u].pop_back();in[v].pop_back();
        u=v=0;
    }
    ~Gate() {release();}
};
}

#ifndef MOSAIC_BRIDGES
#define MOSAIC_BRIDGES 2
#endif
#ifndef MOSAIC_LABELS
#define MOSAIC_LABELS 6
#endif

namespace Mosaic {
// 父代为 910.120 的 Frontier / Mosaic。
// 新机制：两条轨迹的前缀并集形成分层图，反向扫描则产生交集。
// 相同位置的任务单独固定，允许不同自由槽之间跨越固定任务重组。
// 另一类桥将弱接缝附近的任务抽成短序列，枚举它与背景的交织。
// 后缀费用和收益界用于支配判断，标签容量限制可能损失预算边界解。
// 两个开关分别控制桥的数量和每个集合末任务的标签容量。
// 降费救援完全独立，实验图的结果必须重新验证后才可提交。
constexpr int W=18,Pool=W+1;
constexpr int Band=6,Front=2*Band+2;
constexpr int Bridges=MOSAIC_BRIDGES,Cap=MOSAIC_LABELS;
static_assert(Bridges>=0 && Bridges<=2);
static_assert(Cap>=1 && Cap<=12);
constexpr int MaxV=N*(Pool+2*Front)+8;
constexpr int MaxE=N*(Pool*Pool+4*Front)+8;
constexpr ll INF=1LL<<60;
constexpr double Bad=-1e100;

struct Vertex {
    U64 key;
    int sum,total,first,head;
    ll low,high;
};
struct Edge {
    int to,x,next,minGain,maxGain;
    ll fee,plan;
    double upper;
};
struct Label {
    ll c;
    double key;
    int g,e,x,parent,link;
};

Vertex vertex[MaxV];
Edge edge[MaxE];
Label label[MaxE*Cap+2];
Route pool[Pool],history[4];
int size,turn,nv,ne,layerStart,indexTable[128];
U64 salt[N];
bool rev;
double unit,rho,mu,threshold;

/** 独立生成任务指纹，正反方向共用同一集合索引。 */
void init() {
    for(int i=1;i<=n;i++) {
        U64 z=U64(i)*0x9e3779b97f4a7c15ULL;
        z=(z^(z>>30))*0xbf58476d1ce4e5b9ULL;
        z=(z^(z>>27))*0x94d049bb133111ebULL;
        salt[i]=z^(z>>31);
    }
}

/** 保留本轮轨迹，末尾两个位置供最优解及历史解使用。 */
inline void sample(const Route& t) {
    if(size<W-1)pool[size++]=t;
}

/** 反向构图时交换产出和单价，交叉费用保持不变。 */
inline int amount(int x) {return rev?P[x]:O[x];}
inline int payment(int x) {return rev?O[x]:P[x];}
inline int gain(int x,int y) {return rev?S[y][x]:S[x][y];}
inline int risk(int x,int y) {return rev?R[y][x]:R[x][y];}
inline int position(int k) {return rev?n+1-k:k;}

/** 以层首编号作为时间戳，在开放寻址表中合并相同的前缀。 */
inline int extend(int from,int x) {
    const Vertex& u=vertex[from];
    U64 key=u.key^salt[x];
    int sum=u.sum+x,total=u.total+amount(x);
    int h=int(key&127);
    while(indexTable[h]>=layerStart) {
        int id=indexTable[h];
        const Vertex& v=vertex[id];
        if(v.key==key && v.sum==sum && v.total==total)return id;
        h=(h+1)&127;
    }
    indexTable[h]=nv;
    vertex[nv]={key,sum,total,-1,-1,INF,-INF};
    return nv++;
}

/** 每条转移只支付当前任务和已经执行集合之间的费用。 */
inline void connect(int from,int to,int x,bool unique) {
    Vertex& u=vertex[from];
    if(unique)for(int j=u.first;j>=0;j=edge[j].next)
        if(edge[j].to==to)return;
    Edge& e=edge[ne];
    e.to=to;e.x=x;e.next=u.first;
    e.fee=1LL*u.total*payment(x);
    u.first=ne++;
}

struct Bridge {
    // i,j 分别为两条序列中尚未执行的首项。
    // 对前缀并集，已执行数量和 i 唯一确定整个集合。
    struct State {int i,j,id;};
    State state[Front];
    int a[N],b[N],pa[N],pb[N],na,nb,count,taken;
    int stamp[N],destination[N];
    bool weave;

    /** 删去两个亲本的同位任务，按各自原次序建立自由任务索引。 */
    void parents(const Route& donor) {
        na=nb=taken=0;weave=false;
        for(int k=1;k<=n;k++) {
            int p=position(k),x=best.a[p],y=donor.a[p];
            if(x==y)pa[x]=pb[x]=-1;
            else {
                a[na]=x;pa[x]=na++;
                b[nb]=y;pb[y]=nb++;
            }
        }
        count=na>=2;
        state[0]={0,0,0};
        fill(stamp,stamp+n+1,0);
    }

    /** 抽出容易拆除的任务，保留一条背景序列和一条短序列。 */
    void strands(const Route& donor) {
        pair<float,int> rank[N];
        int k=0;
        int center=1+pick(n),span=15+pick(max(1,n));
        for(int p=1;p<=n;p++) {
            int x=best.a[p];
            if(L[x]==H[x])continue;
            int l=best.a[p-1],r=best.a[p+1];
            float z=original[l][x]+original[x][r]
                   -.58f*min(1.4f,original[l][r]);
            if(donor.a[donor.pos[x]+1]!=r)z+=.20f;
            z+=.30f*gumbel()-.36f*abs(p-center)/span;
            rank[k++]={-z,x};
        }
        int len=min(k,6+pick(Front-6));
        count=0;
        if(len<2)return;
        if(len<k)nth_element(rank,rank+len,rank+k);
        bool chosen[N]={};
        for(int i=0;i<len;i++)chosen[rank[i].second]=true;
        na=nb=taken=0;weave=true;
        fill(pa,pa+n+1,n+1);
        fill(pb,pb+n+1,n+1);
        const Route& order=pick(3)?best:donor;
        for(int i=1;i<=n;i++) {
            int p=position(i),x=order.a[p],y=best.a[p];
            if(chosen[x])a[na]=x,pa[x]=na++;
            if(!chosen[y])b[nb]=y,pb[y]=nb++;
        }
        count=1;state[0]={0,0,0};
        fill(stamp,stamp+n+1,0);
    }

    /** 检查窗口和所有直接前驱，固定任务按照原来的实际槽位判定。 */
    inline bool allowed(int x,int p,int i,int j) const {
        if(p<L[x] || p>H[x])return false;
        for(int y:rev?out[x]:in[x]) {
            if(pa[y]<0) {
                if(rev?best.pos[y]<p:best.pos[y]>p)return false;
            } else if(pa[y]>=i && pb[y]>=j)return false;
        }
        return true;
    }

    /** 枚举两个首项，跳过已由另一序列执行的元素并合并等价状态。 */
    void advance(int p) {
        if(!count)return;
        State next[Front];
        int nc=0;
        int anchor=best.a[p];
        bool fixed=pa[anchor]<0;
        if(!fixed)++taken;
        for(int k=0;k<count;k++) {
            auto [i,j,id]=state[k];
            if(fixed) {
                if(!allowed(anchor,p,i,j))continue;
                int to=extend(id,anchor);
                connect(id,to,anchor,true);
                next[nc++]={i,j,to};
                continue;
            }
            int left=i<na?a[i]:0,right=j<nb?b[j]:0;
            for(int h=0;h<2;h++) {
                int x=h?right:left;
                if(!x || (h && x==left) || !allowed(x,p,i,j))continue;
                int ni=i,nj=j;
                if(x==left) {
                    ++ni;
                    while(ni<na && pb[a[ni]]<j)++ni;
                }
                if(x==right) {
                    ++nj;
                    while(nj<nb && pa[b[nj]]<i)++nj;
                }
                // 限制相对于至少一个亲本的额外任务数。
                if(!weave && max(ni,nj)+Band<taken)continue;
                if(stamp[ni]!=p) {
                    if(nc>=Front)continue;
                    stamp[ni]=p;
                    destination[ni]=extend(id,x);
                    next[nc++]={ni,nj,destination[ni]};
                }
                connect(id,destination[ni],x,true);
            }
        }
        count=nc;
        memcpy(state,next,nc*sizeof(State));
    }
} bridge[2];

/** 合并原始轨迹支持和新增的并集桥，所有转移都沿层次前进。 */
bool build(double end,int count,int extra) {
    nv=1;ne=0;
    vertex[0]={0,0,0,-1,-1,INF,-INF};
    memset(indexTable,0,sizeof indexTable);
    int at[Pool]={},first=0,last=1;
    for(int k=1;k<=n;k++) {
        if(!(k&15) && seconds()>=end)return false;
        int p=position(k);
        layerStart=nv;
        for(int i=0;i<count;i++)at[i]=extend(at[i],pool[i].a[p]);
        int nativeEnd=nv;
        for(int u=first;u<last;u++) {
            const Vertex& a=vertex[u];
            for(int v=layerStart;v<nativeEnd;v++) {
                const Vertex& b=vertex[v];
                int x=b.sum-a.sum;
                if(unsigned(x-1)>=unsigned(n) || (a.key^salt[x])!=b.key)continue;
                if(a.total+amount(x)!=b.total || p<L[x] || p>H[x])continue;
                connect(u,v,x,false);
            }
        }
        for(int i=0;i<extra;i++)bridge[i].advance(p);
        first=layerStart;last=nativeEnd;
    }
    return nv==layerStart+1 && ne>0;
}

/** 反向求后缀费用范围、收益区间和给定价格的最优后缀费用。 */
bool bounds(double end,double lambda,double& gap,ll& predicted) {
    mu=unit*lambda;
    threshold=best.g-rho*best.e-unit*best.c-(mu-unit)*B;
    int finish=nv-1;
    vertex[finish].low=vertex[finish].high=0;
    for(int i=finish-1;i>=0;--i) {
        if(!(i&255) && seconds()>=end)return false;
        Vertex& u=vertex[i];
        u.low=INF;u.high=-INF;
        for(int j=u.first;j>=0;j=edge[j].next) {
            Edge& e=edge[j];
            const Vertex& v=vertex[e.to];
            e.upper=Bad;
            if(v.low==INF)continue;
            double high=Bad;
            int lo=INT_MAX,hi=INT_MIN;
            ll plan=0;
            if(e.to==finish)high=0,lo=hi=0;
            else for(int k=v.first;k>=0;k=edge[k].next) {
                const Edge& f=edge[k];
                if(f.upper<Bad/2)continue;
                int g=gain(e.x,f.x);
                double z=f.upper+g-rho*risk(e.x,f.x);
                if(z>high)high=z,plan=f.fee+f.plan;
                lo=min(lo,g+f.minGain);
                hi=max(hi,g+f.maxGain);
            }
            if(high<Bad/2)continue;
            e.minGain=lo;e.maxGain=hi;e.plan=plan;
            e.upper=high-mu*e.fee;
            u.low=min(u.low,e.fee+v.low);
            u.high=max(u.high,e.fee+v.high);
        }
    }
    if(vertex[0].low==INF || vertex[0].low+c0>B)return false;
    double high=Bad;
    predicted=c0;
    for(int j=vertex[0].first;j>=0;j=edge[j].next) {
        const Edge& e=edge[j];
        if(e.upper>high)high=e.upper,predicted=c0+e.fee+e.plan;
    }
    gap=Q-mu*c0+high-threshold;
    return high>Bad/2;
}

/** 两条指数加权直线的差为线性函数，只需检查最不利的后缀收益。 */
inline bool dominates(const Label& a,const Label& b,const Edge& e) {
    if(a.c>b.c && a.c+vertex[e.to].high>B)return false;
    if(a.g>=b.g && a.e<=b.e && a.c<=b.c)return true;
    double d=double(a.c-b.c)/B+.000002*(a.e-b.e);
    int tail=d>=0?e.maxGain:e.minGain;
    double ratio;
    // 小指数的保守上界，数值临界时保留两个标签。
    if(abs(d)<.25)ratio=d+d*d*(d<0?.5:.55);
    else ratio=expm1(d);
    return double(a.g-b.g)>(b.g+double(tail))*ratio+1e-7;
}

/** 容量不足时保护最低费用、最高切线收益和能接上预测后缀的标签。 */
inline void reduce(Label* a,int& count,ll allowance) {
    int cheapest=0,highest=0,fit=-1;
    double fitValue=Bad;
    for(int i=0;i<count;i++) {
        if(a[i].c<a[cheapest].c)cheapest=i;
        if(a[i].key>a[highest].key)highest=i;
        if(a[i].c<=allowance) {
            double z=a[i].key+(mu-unit)*a[i].c;
            if(z>fitValue)fitValue=z,fit=i;
        }
    }
    int drop=-1;
    double worst=1e100;
    for(int i=0;i<count;i++) {
        if(i==cheapest || i==highest || (Cap>=3 && i==fit))continue;
        // 估计删除该标签后，较便宜的标签可以替代多少收益。
        double value=a[i].key+(mu-unit)*a[i].c;
        double replacement=Bad;
        for(int j=0;j<count;j++)if(j!=i && a[j].c<=a[i].c)
            replacement=max(replacement,a[j].key+(mu-unit)*a[j].c);
        double regret=replacement<Bad/2?1e20:max(0.,value-replacement);
        double merit=regret+.15*(a[i].key-a[highest].key)
                     -.08*mu*max(0LL,a[i].c-allowance);
        if(merit<worst)worst=merit,drop=i;
    }
    if(drop<0)drop=highest?0:1;
    a[drop]=a[--count];
}

/** 对同一集合与末任务的候选维护有界未来目标包络。 */
inline void insert(Label* a,int& count,const Label& t,const Edge& e) {
    if constexpr(Cap==1) {
        if(!count || t.key>a[0].key)a[0]=t;
        count=1;
        return;
    }
    for(int i=0;i<count;) {
        if(dominates(a[i],t,e))return;
        if(dominates(t,a[i],e))a[i]=a[--count];
        else ++i;
    }
    a[count++]=t;
    if(count>Cap)reduce(a,count,B-e.plan);
}

/** 先用切线证明无改进的分支，再对余下标签按整数三目标转移。 */
bool optimize(double end,double lambda) {
    unit=double(best.g)/B;
    rho=.000002*best.g;
    double gap;
    ll predicted;
    if(!bounds(end,1.,gap,predicted) || gap<=1e-7)return false;
    if(predicted>B && unit>0 && seconds()+.0003<end) {
        // 超支后缀与当前合法解的割线给出新的费用价格。
        double d=gap/(unit*max(1LL,predicted-best.c));
        double price2=1.+clamp(.94*d,0.,max(4.,2.*lambda));
        if(price2>1.00001 &&
           (!bounds(end,price2,gap,predicted) || gap<=1e-7))return false;
    }
    label[0]={c0,Q-mu*c0,Q,0,0,-1,-1};
    vertex[0].head=0;
    int used=1,finish=nv-1;
    double high=record;
    Label winner{};
    bool found=false;
    for(int i=0;i<finish;i++) {
        if(!(i&127) && seconds()>=end)return false;
        const Vertex& u=vertex[i];
        if(u.head<0)continue;
        for(int j=u.first;j>=0;j=edge[j].next) {
            const Edge& e=edge[j];
            if(e.upper<Bad/2)continue;
            Vertex& v=vertex[e.to];
            Label candidate[Cap+1];
            int count=0;
            for(int p=u.head;p>=0;p=label[p].link) {
                const Label& a=label[p];
                ll cost=a.c+e.fee;
                if(cost+v.low>B)continue;
                int g=gain(a.x,e.x),r=risk(a.x,e.x);
                double seam=g-rho*r;
                if(a.key+seam+e.upper<threshold-1e-6)continue;
                Label t{cost,a.key+seam-mu*e.fee,a.g+g,a.e+r,e.x,p,-1};
                if(e.to==finish) {
                    double z=t.g*exp(-double(cost)/B-.000002*t.e);
                    if(z>high)high=z,winner=t,found=true;
                } else insert(candidate,count,t,e);
            }
            for(int k=0;k<count;k++) {
                candidate[k].link=v.head;
                label[used]=candidate[k];
                v.head=used++;
            }
        }
    }
    if(!found)return false;
    Route t{};
    Label a=winner;
    for(int k=n;k>=1;k--) {
        if(a.x<1 || a.x>n || a.parent<0)return false;
        t.a[position(k)]=a.x;
        a=label[a.parent];
    }
    t.count();
    if(t.c!=winner.c || t.g!=winner.g || t.e!=winner.e ||
       t.c>B || !legal(t))return false;
    double old=record;
    keep(t);
    return record>old;
}

/** 交替使用正反方向、历史冷却终点及短序列交织扩张支持图。 */
bool fuse(double end,double lambda,bool expand) {
    if(size<2 || seconds()>=end)return false;
    int count=size,extra=expand?Bridges:0;
    size=0;
    int donor=count-1;
    if(!memcmp(pool[donor].a+1,best.a+1,n*sizeof(int)))donor=count*2/3;
    pool[count++]=best;
    rev=(turn&1);
    if(extra)bridge[0].parents(pool[donor]);
    if(extra>=2) {
        if(turn && turn%3) {
            int age=min(turn,1+int((unsigned(turn)*2654435761u)>>30));
            pool[count]=history[(turn-age)&3];
            bridge[1].parents(pool[count++]);
            if(!bridge[1].count)bridge[1].strands(pool[donor]);
        } else bridge[1].strands(pool[donor]);
    }
    history[turn&3]=cur;
    ++turn;
    if(!build(end,count,extra))return false;
    return optimize(end,lambda);
}
}

namespace Fee {
Route t;

/** 沿单调方向移动一个任务，用最短路选择被依次腾出的槽位。 */
template<int D>
void path(int l) {
    int *a=t.a,*p=t.pos,*u=t.u,*v=t.v;
    int x=a[l],last=D==1?H[x]:L[x];
    for(int y:D==1?out[x]:in[x])
        if(D*(p[y]-last)<=0)last=p[y]-D;
    if(D*(last-l)<1)return;
    ll dist[N];int parent[N];
    dist[l]=0;
    int bestAt=l;
    for(int j=l+D;j!=last+D;j+=D) {
        int y=a[j],first=D==1?max(l,L[y]):min(l,H[y]);
        for(int z:D==1?in[y]:out[y])if(D*(p[z]-first)>0)first=p[z];
        ll dx=P[x]-P[y],dy=O[y]-O[x];
        int q=D==1?j-1:j;
        ll base=dx*u[q]+dy*v[q]+D*(1LL*O[y]*P[x]-1LL*O[x]*P[y]);
        ll value=1LL<<58;
        int at=l;
        for(int i=first;i!=j;i+=D) {
            int k=D==1?i:i-1;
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

/** 正反两向搜索槽位路径，完成一轮后验证全解。 */
void improve(double end) {
    t=cheap;
    for(int pass=0;pass<4 && record<0;pass++) {
        ll old=t.c;
        for(int j=1;j<=n;j++) {
            // 中断时也提交已完成的合法降费路径。
            if(!(j&7) && (seconds()>=end || t.c<=B)) {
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

/** 固定背景任务，把交叉费用化为一元项，精确优化一组自由槽。 */
void slots(double end) {
    constexpr int W=13;
    static ll dp[1<<W];
    static int sum[1<<W],from[1<<W];
    int place[N],cnt=0;
    for(int i=1;i<=n;i++)if(L[cheap.a[i]]<H[cheap.a[i]])place[cnt++]=i;
    for(int start=0;start<cnt && seconds()<end && record<0;start+=W/2) {
        int k=min(W,cnt-start);
        if(k<2)break;
        int id[N]={},x[W],need[W]={},allow[W]={};
        ll unary[W][W];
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

/** 交替使用闭包搬移和槽位路径，消除跨链的大范围费用逆序。 */
void closure(double end) {
    double mean=double(cheap.u[n])*cheap.v[n]/n/n;
    price=1/max(1.,mean);
    cur=cheap;
    for(int pass=0;pass<16 && record<0 && seconds()<end;pass++) {
        if(!Frontier::propose(end,true))break;
        if(pass%4==3 && record<0) {
            improve(end);cur=cheap;
        }
    }
}
}

/** 用预算偏差更新费用乘子，最终验收始终使用原始目标。 */
inline void updatePrice() {
    if(!repair) {
        double over=(double(cur.c)-B)/max(1.,double(B-cheap.c));
        mult=clamp(mult*exp(clamp(.15*over,-.055,.06)),1.,2048.);
    }
    price=mult*slope;
}

/** 在退火、接缝搜索和次序翻转之间分配剩余时间。 */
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
    int macroAttempts=0,macroHits=0;
    double macroStartScore=record;
    // 按实际耗时给扩张图分配额度，低命中率时优先保留接缝搜索。
    double mosaicBudget=.003;
    int mosaicTries=0,mosaicHits=0;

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

        for(int i=0;i<=n;i++) {
            int x=cur.a[i];
            previous[x]=cur.a[i+1];
        }

        Frontier::Gate gate;
        bool flipped=false;
        // 仅链结构明显时采用次序障碍搜索，普通实例继续使用原接缝邻域。
        if(chainGraph && !hot && f>.255 && seconds()+.012<end) {
            int chance=burst?49:28;
            if(macroAttempts>=8 && !macroHits)chance=burst?27:15;
            if(macroHits*4>macroAttempts && macroAttempts>=4)chance+=10;
            if(pick(100)<chance) {
                updatePrice();
                macroStartScore=record;
                flipped=Frontier::propose(end,false);
                if(flipped) {
                    ++macroAttempts;
                    gate.lock();
                    int l=Frontier::leftBound,r=Frontier::rightBound;
                    root=(l+r)/2;
                    width=min(n,(r-l)/2+12);
                    rounds=min(760,240+3*(r-l)+pick(110));
                    goal=min(.25f*n,float(11+pick(24)));
                    sweep=false;
                }
            }
        }

        int sampleStep=max(20,rounds/(Mosaic::W-3));
        bool collect=!repair && !hot && (burst || f>.32 || flipped);
        if(collect) {
            Mosaic::size=0;
            Mosaic::sample(cur);
        }

        for(int z=0;z<rounds;z++) {
            float phase=float(z)/rounds;
            if(!(z&7)) {
                if(seconds()>=end || (repair && record>=0))return;
                // 新次序的接缝恢复后撤去临时约束，允许搜索自行选择最终方向。
                if(flipped && phase>.62f)gate.release();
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
                    if(flipped)rent=.12f*max(0.f,1.f-2.1f*phase);
                    for(int i=0;i<=n;i++) {
                        int y=previous[i];
                        loss[i][y]=original[i][y]+rent;
                    }
                }
            }
            int h=pick(n+1);
            if(!hot) {
                float top=NEG;
                bool local=(burst || flipped) && nd && pick(10)<(flipped?7:8);
                int center=sweep?(root+n+1+direction*int(phase*(n+1)))%(n+1):root;
                for(int i=0;i<5;i++) {
                    int a;
                    if(local)a=clamp(cur.pos[changed[pick(nd)]]+pick(5)-2,0,n);
                    else if((burst || sweep || flipped) && pick(4))
                        a=clamp(center+pick(2*width+1)-width,0,n);
                    else a=pick(n+1);
                    float value=loss[cur.a[a]][cur.a[a+1]]+.245f*gumbel();
                    if(value>top)top=value,h=a;
                }
            }

            if(hot)heat=repair?float(.72*exp(-5*f)):float(.42*exp(-12*f+bias));
            else if(flipped)
                heat=.175f*expf(-4.8f*max(0.f,phase-.25f));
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
            if(flipped)depth=9+int(phase*13);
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

        gate.release();
        for(int i=0;i<=n;i++)loss[i][previous[i]]=original[i][previous[i]];
        if(collect) {
            double now=seconds();
            double share=mosaicTries<10?.135:
                         mosaicHits*5>=mosaicTries?.19:
                         mosaicHits*15>=mosaicTries?.115:.058;
            if(mult>1.05)share+=.035;
            mosaicBudget=min(.014,mosaicBudget+(now-cycleStart)*share);
            if(now+.001<end && mosaicBudget>-.0015) {
                Mosaic::sample(cur);
                bool expand=mosaicBudget>0;
                double stop=min(end,now+max(.003,mosaicBudget+.005));
                bool improved=Mosaic::fuse(stop,mult,expand);
                mosaicBudget-=seconds()-now;
                if(expand) {
                    ++mosaicTries;
                    mosaicHits+=improved;
                    if(mosaicTries>=64)mosaicTries/=2,mosaicHits/=2;
                }
                if(improved && !burst && !pick(2))cur=best;
            }
        }
        if(flipped) {
            macroHits+=record>macroStartScore;
            if(!burst && cur.value()<record*.993)cur=best;
            if(macroAttempts>=24) {
                macroAttempts/=2;macroHits/=2;
            }
        }
        if(repair && epoch%10==0 && seconds()+.008<end) {
            Fee::improve(min(end,seconds()+.018));
            if(record>=0)return;
            if(epoch%30==0) {
                cur=cheap;
                if(m && seconds()+.012<end) {
                    Fee::closure(min(end,seconds()+.026));
                    if(record>=0)return;
                }
                cur=cheap;
            }
        }
    }
}

/** 优先确保预算可行，再用全部剩余时间优化真实得分。 */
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
            if(record<0 && m)Fee::closure(min(end,seconds()+.085));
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