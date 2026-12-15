// CF2291A · https://codeforces.com/contest/2291/problem/A
// 预算内首解与评分分开。只有初始构造超支时才尝试固定槽子集和多轨迹降费。
#pragma GCC optimize("O3,unroll-loops")
#include <algorithm>
#include <array>
#include <bitset>
#include <chrono>
#include <cmath>
#include <climits>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <utility>
#include <vector>

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif

namespace routing {
using namespace std;
using ll = long long;
using Clock = chrono::steady_clock;
const auto startTime = Clock::now();
constexpr double deadline=SEARCH_MS*.000998;
inline double seconds() {return chrono::duration<double>(Clock::now()-startTime).count();}
constexpr int N=504;
constexpr float neg=-1e20f;
int n, m, Q, L[N], H[N], O[N], P[N], S[N][N], R[N][N];
ll B, c0;
vector<int> out[N], in[N], topo;
bitset<N> before[N], after[N];
unsigned seed=172944199;
inline unsigned rnd() {
    seed^=seed<<13; seed^=seed>>17; seed^=seed<<5;
    return seed;
}
inline int pick(int k) {return (uint64_t(rnd())*k)>>32;}
inline float uniform01() { return (rnd()+1.)*2.3283064365386963e-10; }
float noise[65536];
unsigned short indexNoise;
inline float gumbel() {return noise[++indexNoise];}

struct Input {
    char buf[1<<16];
    int k=0,s=0;
    inline int get() {
        if(k==s) k=0,s=fread(buf,1,sizeof buf,stdin);
        return k<s?buf[k++]:-1;
    }
    ll read(bool real=false) {
        int c=get();
        while(c<=32 && c!=-1) c=get();
        ll v=0;
        while(c>='0' && c<='9') v=v*10+c-48,c=get();
        if(!real) return v;
        int d=1000;
        if(c=='.') {
            c=get();
            while(c>='0' && c<='9') v=v*10+c-48,d/=10,c=get();
        }
        return v*d;
    }
} io;

struct Route {
    ll c;
    int g, e;
    int a[N], pos[N], u[N], v[N];
    void rebuild(int l,int r) {
        for(int i=l;i<=r;i++) {
            int x=a[i];
            pos[x]=i;
            u[i]=u[i-1]+O[x];
            v[i]=v[i-1]+P[x];
        }
    }
    void count() {
        c=c0; g=Q; e=0;
        rebuild(1,n);
        for(int i=1;i<=n;i++) {
            int x=a[i-1], y=a[i];
            c+=1LL*u[i-1]*P[y]; g+=S[x][y]; e+=R[x][y];
        }
    }
    double value() const {return g*exp(-double(c)/B-.000002*e);}
} best, cheap, cur;
double record=-1;
void keep(const Route& t) {
    if(t.c<cheap.c) cheap=t;
    if(t.c<=B && t.value()>record) best=t,record=t.value();
}

int fixedCount, openWindows;
void input() {
    n=io.read();
    ll len=io.read(); B=io.read();
    for(int x=1;x<=n;x++) {
        Q+=io.read(true);
        O[x]=io.read(); P[x]=io.read();
        c0+=len*P[x]+io.read()*O[x];
    }
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) S[i][j]=io.read(true);
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) R[i][j]=io.read(true);
    m=io.read();
    for(int i=0;i<m;i++) {
        int x=io.read(),y=io.read();
        out[x].push_back(y);
        in[y].push_back(x);
    }
    int deg[N]={};
    for(int i=1;i<=n;i++) {
        L[i]=io.read(); H[i]=io.read();
        openWindows+=H[i]-L[i]==n-1;
        deg[i]=in[i].size();
        if(!deg[i]) topo.push_back(i);
    }
    for(int i=0;i<n;i++) {
        int x=topo[i];
        vector<int> d;
        for(int y:in[x]) before[x]|=before[y], before[x].set(y);
        for(int y=1;y<=n;y++) if(before[x][y]) d.push_back(L[y]);
        sort(d.begin(),d.end());
        int t=0;
        for(int j:d) t=max(t+1,j);
        L[x]=max(L[x],t+1);
        for(int y:out[x]) if(!--deg[y]) topo.push_back(y);
    }
    for(int i=n-1;i>=0;i--) {
        int x=topo[i];
        vector<int> d;
        for(int y:out[x]) after[x]|=after[y], after[x].set(y);
        for(int y=1;y<=n;y++) if(after[x][y]) d.push_back(H[y]);
        sort(d.rbegin(),d.rend());
        int t=n+1;
        for(int j:d) t=min(t-1,j);
        H[x]=min(H[x],t-1);
        fixedCount+=H[x]==L[x];
    }
    cheap.c=LLONG_MAX;
    for(float& x:noise) x=-logf(-logf(min(uniform01(),.9999999f)));
}

// 剥掉分叉后，各链的最高密度前缀可作调度优先级。用参数 DP 同时试所有有向路径。
// 固定密度 p，路径权和为正当且仅当路径密度大于 p。反向调度交换输出与单价。
double priorityPath[2][N];
void pathPricing(bool rev) {
    for(int k=0;k<=512;k++) {
        double f[N]={};
        for(int i=0;i<n;i++) {
            int x=topo[rev?i:n-1-i];
            double r=0;
            for(int y:rev?in[x]:out[x]) r=max(r,f[y]);
            double a=rev?O[x]:5.*P[x], b=rev?5.*P[x]:O[x];
            f[x]=r+512*a-k*(a+b);
            if(f[x]>=0) priorityPath[rev][x]=k/512.;
        }
    }
}

// 正反向调度。最早饱和的截止日前只能从该组中选点。
void construct(bool rev,int mode) {
    int lb[N],ub[N],cnt[N]={},deg[N];
    bool used[N]={};
    Route t{};
    for(int i=1;i<=n;i++) {
        lb[i]=rev?n+1-H[i]:L[i]; ub[i]=rev?n+1-L[i]:H[i];
        ++cnt[ub[i]];
        deg[i]=rev?out[i].size():in[i].size();
    }
    int last=0;
    for(int k=1;k<=n;k++) {
        int end=k, space=1;
        while(end<n && (space-=cnt[end])>0) ++end, ++space;
        int x=0;
        double top=-1e100;
        for(int y=1;y<=n;y++) if(!used[y] && !deg[y] && lb[y]<=k && ub[y]<=end) {
            int i=rev?y:last, j=rev?last:y;
            double ratio=double(P[y])/(P[y]+O[y]*.2)*(rev?-1:1);
            double edge=(S[i][j]-.000002*(Q+85000.*n)*R[i][j])*1e-5;
            double val;
            if(mode==0) val=ratio;
            else if(mode==1) val=-ub[y]+.5*ratio;
            else if(mode==2) val=edge+ratio*1.45;
            else if(mode==3) val=edge;
            else if(mode==4) val=rev?y:-y;
            else if(mode==5) val=priorityPath[rev][y]+.001*ratio;
            else val=priorityPath[rev][y]+edge*(mode==6?.075:.37);
            if(val>top) top=val,x=y;
        }
        if(!x) return;
        t.a[rev?n+1-k:k]=last=x;
        used[x]=true; --cnt[ub[x]];
        for(int y:(rev?in[x]:out[x])) --deg[y];
    }
    t.count(); keep(t);
}
unsigned visits;
bool stopped;

/** 小规模直接遍历合法拓扑序，按累计费用剪枝。 */
void exact(int k,ll c,int len,bitset<N> used) {
    if(c>B || stopped) return;
    if(!(++visits&16383) && seconds()>=deadline) {
        stopped=true;
        return;
    }
    if(k>n) {cur.count(); keep(cur); return;}
    for(int i=1;i<=n;i++) if(!used[i] && L[i]<=k && H[i]>=k && (before[i]&~used).none()) {
        cur.a[k]=i;
        used[i]=1;
        exact(k+1,c+1LL*len*P[i],len+O[i],used);
        used[i]=0;
    }
}

bool legal(const Route& s) {
    int p[N]={};
    for(int i=1;i<=n;i++) {
        int x=s.a[i];
        if(x<1 || x>n || p[x] || i<L[x] || i>H[x]) return false;
        p[x]=i;
    }
    for(int i=1;i<=n;i++) for(int x:out[i]) if(p[i]>=p[x]) return false;
    Route t=s;
    t.count();
    return s.c==t.c && s.g==t.g && s.e==t.e;
}


// 尚无预算内首解时，只对连续的一小批自由槽求最低费用。
// 固定背景与槽内任务的交叉费是一元项。其余逆序费由已选集合的总产出决定。
void rescueSlots(double until){
    constexpr int K=13;
    static ll dp[1<<K];
    static int sum[1<<K],from[1<<K];
    int place[N],cnt=0;
    for(int i=1;i<=n;i++)if(L[cheap.a[i]]!=H[cheap.a[i]])place[cnt++]=i;
    for(int start=0;start<cnt && seconds()<until && record<0;start+=K/2){
        int m=min(K,cnt-start);
        if(m<2)break;
        int id[N]={},x[K],need[K]={},allow[K]={};
        ll unary[K][K];
        auto slots=place+start;
        int pre=0,post=0;
        for(int i=0;i<m;i++){
            x[i]=cheap.a[slots[i]];
            id[x[i]]=1<<i;
            post+=P[x[i]];
        }
        for(int i=0;i<m;i++){
            int v=x[i],l=L[v],r=H[v];
            for(int u:in[v]) {
                if(id[u])need[i]|=id[u];
                else l=max(l,cheap.pos[u]+1);
            }
            for(int u:out[v])if(!id[u])r=min(r,cheap.pos[u]-1);
            for(int t=0;t<m;t++)if(l<=slots[t] && slots[t]<=r)allow[t]|=1<<i;
        }
        for(int i=0;i<m;i++){
            int p=slots[i];post-=P[x[i]];
            for(int j=0;j<m;j++)
                unary[i][j]=1LL*P[x[j]]*(cheap.u[p-1]-pre)+1LL*O[x[j]]*(cheap.v[n]-cheap.v[p]-post);
            pre+=O[x[i]];
        }
        int full=(1<<m)-1;
        fill(dp+1,dp+full+1,LLONG_MAX);
        for(int s=0;s<full;s++)if(dp[s]!=LLONG_MAX){
            int t=__builtin_popcount(s);
            for(int rem=allow[t]&~s;rem;rem&=rem-1){
                int j=__builtin_ctz(rem);
                if(need[j]&~s)continue;
                int u=s|(1<<j);
                ll cost=dp[s]+unary[t][j]+1LL*sum[s]*P[x[j]];
                if(cost<dp[u]){
                    dp[u]=cost;from[u]=j;sum[u]=sum[s]+O[x[j]];
                }
            }
        }
        if(dp[full]!=LLONG_MAX){
            Route t=cheap;
            int s=full;
            for(int i=m-1;i>=0;i--){
                int j=from[s];s^=1<<j;t.a[slots[i]]=x[j];
            }
            t.count();
            if(legal(t))keep(t);
        }
        if(start+m==cnt)break;
    }
}

void minimumDP() {
    int size=1<<n;
    vector<ll> d(size,LLONG_MAX);
    vector<int> parent(size), sum(size);
    d[0]=c0;
    for (int s=1; s<size; ++s) sum[s]=sum[s&(s-1)]+O[1+__builtin_ctz(s)];
    int need[N]{};
    for (int i=1; i<=n; ++i) need[i]=before[i].to_ulong()>>1;
    for (int s=0; s<size; ++s) if (d[s]<=B) {
        int k=__builtin_popcount(s)+1;
        for (int rem=(size-1)^s; rem; rem&=rem-1) {
            int i=__builtin_ctz(rem)+1;
            if ((need[i]&~s) || k<L[i] || k>H[i]) continue;
            int t=s|(1<<(i-1));
            ll z=d[s]+ll(sum[s])*P[i];
            if (z<d[t]) d[t]=z,parent[t]=i;
        }
    }
    if (d.back()<=B) {
        int t=size-1;
        for (int i=n; i>0; --i) cur.a[i]=parent[t],t^=1<<(parent[t]-1);
        cur.count(); keep(cur);
    }
}

// 把一条弧的机会成本分到它的两端。每个完整排列恰用一次各个端口，
// 所以行列减价不影响真实增量，开口续步却可以直接比较释放的端口价值。
constexpr int K=24;
struct List {int size,to[K];};
List go[N], backTo[N];
float loss[N][N], original[N][N];
double scale,slope,mult=1,price;
bool wide, pinned;
int quality;
void market(const Route& t) {
    static float kernel[N][N], score[N][N];
    int cnt=0;
    double sum=0,sq=0;
    quality=max(1,t.g);
    for(int i=0;i<=n;i++) for(int j=0;j<=n;j++) {
        bool ok=!i ? j && L[j]==1 : !j ? H[i]==n :
            i!=j && L[i]+1<=H[j] && H[i]+1>=L[j] && !before[i][j] && (after[i]&before[j]).none();
        float w=S[i][j]-.000002*quality*R[i][j];
        score[i][j]=ok?w:neg;
        if(ok && i && j) ++cnt,sum+=w,sq+=double(w)*w;
    }
    cnt=max(1,cnt);
    double mean=double(t.u[n])*t.v[n]/n/n;
    scale=max({10.,sqrt(max(0.,sq/cnt-pow(sum/cnt,2))),quality*mean*3/B});
    slope=quality/scale/B;
    // 把两个端点单独搬至同一个间隙，比较两端和中间三个会合点的费用。
    // 若原来顺序相反，另计两任务本身的逆序费。这一步仅用来选候选。
    float row[N]={},col[N]={},maxRow[N]={};
    for(int i=0;i<=n;i++) {
        float high=neg;
        for(int j=0;j<=n;j++) if(score[i][j]>neg/2) {
            float cost=0;
            if(i && j) {
                int a=t.pos[i], b=t.pos[j], l=min(a,b),r=max(a,b)-1;
                auto delta=[&](int h) {
                    ll u=t.u[h],v=t.v[h];
                    return (u-t.u[a])*P[i]-(v-t.v[a])*O[i]+(u-t.u[b])*P[j]-(v-t.v[b])*O[j];
                };
                ll d=min({delta(l),delta(r),delta((l+r)/2)});
                if(a>b) d+=1LL*O[i]*P[j]-1LL*O[j]*P[i];
                cost=clamp(d*slope,-.18,1.65)+(wide?.0016f:.005f)*abs(b-a-1);
            }
            score[i][j]=score[i][j]/scale-cost;
            high=max(high,score[i][j]);
        }
        maxRow[i]=high;
        for(int j=0;j<=n;j++) {
            float d=(score[i][j]-high)*8;
            kernel[i][j]=d<-30 ? 0:expf(d);
        }
        col[i]=1;
    }
    for(int k=0;k<10;k++) {
        float tmp[N]={};
        for(int i=0;i<=n;i++) {
            float z=0;
            for(int j=0;j<=n;j++) z+=kernel[i][j]*col[j];
            row[i]=1/max(z,1e-19f);
            for(int j=0;j<=n;j++) tmp[j]+=kernel[i][j]*row[i];
        }
        for(int j=0;j<=n;j++) col[j]=1/max(tmp[j],1e-19f);
    }
    for(int i=0;i<=n;i++) {
        row[i]=maxRow[i]-.125f*logf(row[i]);
        col[i]=-.125f*logf(col[i]);
    }
    for(int i=0;i<=n;i++) for(int j=0;j<=n;j++) {
        loss[i][j]=original[i][j]=row[i]+col[j]-(S[i][j]-.000002*quality*R[i][j])/scale;
        score[i][j]-=row[i]+col[j];
    }
    for(int x=0;x<=n;x++) for(int rev=0;rev<2;rev++) {
        pair<float,int> rank[N];
        List& list=rev ? backTo[x] : go[x];
        int k=0;
        for(int y=0;y<=n;y++) {
            float z=rev?score[y][x]:score[x][y];
            if(z>neg/2) rank[k++]={-z,y};
        }
        list.size=min(k,K);
        partial_sort(rank,rank+list.size,rank+k);
        for(int i=0;i<list.size;i++) list.to[i]=rank[i].second;
    }
}

inline ll cross(const Route &s,int i,int j,int k) {
    return 1LL*(s.u[k]-s.u[j])*(s.v[j]-s.v[i])-1LL*(s.v[k]-s.v[j])*(s.u[j]-s.u[i]);
}
// (a,b] M (c,d] -> (c,d] M (a,b]。b=c 是普通旋转，其余只交换等长块。
struct Move {
    int a,b,c,d;
    inline ll charge(const Route& t) const {
        return cross(t,a,c,d)+(b==c?0:cross(t,a,b,c));
    }
    bool ok(const Route& t) const {
        if(b==c) {
            bool left=b-a<=d-c;
            if(left || openWindows!=n)
                for(int i=a+1;i<=b;i++) {
                    int x=t.a[i];
                    if(H[x]<i+d-c) return false;
                    if(left) for(int y:out[x]) if(t.pos[y]>b && t.pos[y]<=d) return false;
                }
            if(!left || openWindows!=n)
                for(int i=c+1;i<=d;i++) {
                    int x=t.a[i];
                    if(L[x]>i-b+a) return false;
                    if(!left) for(int y:in[x]) if(t.pos[y]>a && t.pos[y]<=c) return false;
                }
        } else {
            for(int i=a+1;i<=b;i++) {
                int x=t.a[i];
                if(H[x]<i+d-b) return false;
                for(int y:out[x]) if(t.pos[y]>b && t.pos[y]<=d) return false;
            }
            for(int i=c+1;i<=d;i++) {
                int x=t.a[i];
                if(L[x]>i-c+a) return false;
                for(int y:in[x]) if(t.pos[y]>a && t.pos[y]<=c) return false;
            }
        }
        return true;
    }
    template<class F> void arcs(F f) const {
        f(a,c); f(b,d); f(d,b==c?a:b);
        if(b!=c) f(c,a);
    }
    void play(Route& t) const {
        t.c+=charge(t);
        arcs([&](int i,int j) {
            int x=t.a[i],y=t.a[i+1],z=t.a[j+1];
            t.g+=S[x][z]-S[x][y]; t.e+=R[x][z]-R[x][y];
        });
        if(b==c) rotate(t.a+a+1,t.a+b+1,t.a+d+1);
        else swap_ranges(t.a+a+1,t.a+b+1,t.a+c+1);
        t.rebuild(a+1,d);
#ifdef CHECK
        if(!legal(t)) abort();
#endif
    }
};
constexpr int Width=4,Limit=32;
struct Arc {
    Move m;
    float key,gain;
    int port;
};
struct Node {
    Route t;
    Arc next[Width];
    int root;
    float gain;
} node[Limit];
// 每个分支继承自己的禁忌集合，掩码第 i 位表示在第 i 个展开结点禁止复原。
unsigned removed[N][N],lineage[Limit];
int previous[N], oldPos[N];
float heat,credit;
int radius,band,thin,cap,active;
bool farStep, hot;
float target;
Arc answer;
int winner;
struct Search {
    const Route& t;
    Node& state;
    int h;
    Search(const Route& t,Node& state,int h):t(t),state(state),h(h) {}
    struct Side { float prev,to,from; int u,v; };
    Side side[N];
    int low,high;
    unsigned char ready[N];
    short lo[N],hi[N];
    int count=0;
    float base,threshold=neg,amp=.033f+.58f*heat;
    unsigned mask;
    inline float old(int i) {return loss[t.a[i]][t.a[i+1]];}
    inline Side& use(int i) {
        if(!(ready[i]&1)) {
            ready[i]|=1;
            side[i]={old(i),loss[t.a[h]][t.a[i+1]],loss[t.a[i]][t.a[h+1]],
                     t.u[i]-t.u[h],t.v[i]-t.v[h]};
        }
        return side[i];
    }
    // 局部扫描经过的切口向两侧连续扩展，只有遇到新的端点才需要读价格表。
    inline const Side& nearby(int i) {
        if(i<low || i>high) {
            if(i<low) low=i; else high=i;
            side[i]={old(i),loss[t.a[h]][t.a[i+1]],loss[t.a[i]][t.a[h+1]],
                     t.u[i]-t.u[h],t.v[i]-t.v[h]};
        }
        return side[i];
    }
    inline void store(Move m,float key,float gain,int port) {
        auto a=state.next;
        int k=min(count,Width-1);
        while(k && a[k-1].key<key) a[k]=a[k-1],--k;
        a[k]={m,key,gain,port};
        if(count<Width) ++count;
        if(count==Width) threshold=a[Width-1].key;
    }
    // 三个切口 h,i,j 按环序排列。相对 h 的两个前缀向量的叉积就是费用增量。
    // 保留前两条边，最后一条暂缓付款。哪个端口暂缓由三个方向的估价联合决定。
    template<bool checked>
    [[gnu::always_inline]] inline void triangle(int i,int j,const Side& u,const Side& v) {
        float x=u.to,y=loss[t.a[i]][t.a[j+1]],z=v.from;
        ll dc=1LL*v.u*u.v-1LL*v.v*u.u;
        float gain=base+u.prev+v.prev-x-y-z-float(dc*price);
        float close=gain+(hot?heat*gumbel():0);
        float worst=max({0.f,x,y,z});
        float key=gain+credit*worst+amp*gumbel();
        if(close<=answer.key && key<=threshold) return;
        int a=t.a[h],b=t.a[i],c=t.a[j];
        bool undo=(removed[a][t.a[i+1]] | removed[b][t.a[j+1]] | removed[c][t.a[h+1]]) & mask;
        if(undo && (gain<=.00001f || close<=answer.key)) return;
        Move m=h<i ? (i<j?Move{h,i,i,j}:Move{j,h,h,i}) : Move{i,j,j,h};
        if(!checked && !m.ok(t)) return;
        if(close>answer.key) {
            winner=active; answer={m,close,gain,0};
            threshold=-neg;
        }
        if(!undo && key>threshold)
            store(m,key,gain,x==worst?a:y==worst?b:c);
    }
    void bridge(int a,int c,int len) {
        int b=a+len,d=c+len;
        if(a<0 || d>n || b>=c) return;
        // 等长交换要求两个首任务都能跨到对侧的起点。失败时仍消耗原有随机数。
        if(H[t.a[a+1]]<=c || L[t.a[c+1]]>a+1) {
            indexNoise+=1+hot;
            return;
        }
        int x=t.a[a], y=t.a[b], u=t.a[c], v=t.a[d];
        float w[4]={loss[x][t.a[c+1]],loss[y][t.a[d+1]],loss[u][t.a[a+1]],loss[v][t.a[b+1]]};
        int z=max_element(w,w+4)-w;
        Move m{a,b,c,d};
        float gain=state.gain+old(a)+old(b)+old(c)+old(d)-w[0]-w[1]-w[2]-w[3]-float(m.charge(t)*price);
        float close=gain+(hot?heat*gumbel():0);
        float key=gain+credit*max(0.f,w[z])+(.033f+.58f*heat)*gumbel();
        if(close<=answer.key && key<=threshold) return;
        bool undo=false;
        m.arcs([&](int i,int j){undo|=bool(removed[t.a[i]][t.a[j+1]]&mask);});
        if((undo && (gain<=.00001f || close<=answer.key)) || !m.ok(t)) return;
        if(close>answer.key) {
            winner=active; answer={m,close,gain,0};
            threshold=-neg;
        }
        if(!undo && key>threshold) {
            int p[]={x,y,u,v};
            store(m,key,gain,p[z]);
        }
    }
    // 从根向左、向右或向两侧展开，遇到第一个不可跨越的依赖或时间窗就停。
    template<bool rev,bool center> void local() {
        static int stamp,blocked[N];
        int bound=n;
        ++stamp;
        int size=(rev || center)?h:n-h;
        for(int q=1;q<=size;q++) {
            int k=(rev || center)?h-q+1:h+q;
            int x=t.a[k];
            bound=min(bound,rev?k-L[x]:H[x]-k);
            if(!bound) break;
            for(int y:rev?in[x]:out[x]) blocked[y]=stamp;
            int range=center?n-h:size-q;
            range=min({range,bound,q<=thin?n:q<=radius?radius:thin});
            int fixed=rev || center ? h-q:h+q;
            const Side& e=nearby(fixed);
            for(int r=1;r<=range;r++) {
                int j=center?h+r:rev?h-q-r+1:h+q+r;
                int y=t.a[j];
                if((rev?H[y]-j:j-L[y])<q || blocked[y]==stamp) break;
                int other=rev?j-1:j;
                const Side& f=nearby(other);
                if(rev || center) triangle<true>(other,fixed,f,e);
                else triangle<true>(fixed,other,e,f);
            }
            if(q>=radius && thin==0) break;
        }
    }
    inline int cut(int y) const {return y ? t.pos[y]-1:n;}
    // 旋转 [a+1,b] [b+1,c] 后，原 b 改在 c，原 b+1 改在 a+1。
    // 它们跨过的另一段不能含自己的直接后继、前驱。每个中切口只求一次这对界。
    inline bool possible(int a,int b,int c) {
        if(!(ready[b]&2)) {
            int x=t.a[b],y=t.a[b+1],l=L[y]-1,r=H[x];
            for(int z:in[y]) l=max(l,t.pos[z]);
            for(int z:out[x]) r=min(r,t.pos[z]-1);
            lo[b]=l; hi[b]=r;
            ready[b]|=2;
        }
        return a>=lo[b] && c<=hi[b];
    }
    inline void extra(int i,int j) {
        if(unsigned(i)>unsigned(n) || unsigned(j)>unsigned(n)) return;
        if(abs(i-h)<=radius && abs(j-h)<=radius) return;
        int a,b,c;
        if(i>h && j>i) a=h,b=i,c=j;
        else if(j<h && i>h) a=j,b=h,c=i;
        else if(i<j && j<h) a=i,b=j,c=h;
        else return;
        if(m*3>=n && !possible(a,b,c)) {
            indexNoise+=1+hot;
            return;
        }
        triangle<false>(i,j,use(i),use(j));
    }
    // 先从动态位置表挑选删除原接边后最便宜的两翼，再向下一弧延伸。
    // 新接缝为 h→i, i→j, j→h，选择两端的任意组合即可提名。
    template<bool rev> int wing(int *v,int k) {
        List& p=rev?backTo[t.a[h+1]]:go[t.a[h]];
        pair<float,int> q[K];
        int last=0;
        for(int j=0;j<p.size;j++) {
            int x=p.to[j],i=rev?t.pos[x]:cut(x);
            if(i==h) continue;
            Side &a=use(i);
            float d=(rev?a.from:a.to)-a.prev*.68f+.0018f*abs(i-h)+.01f*j;
            q[last++]={d,i};
        }
        k=min(k,last);
        if(last>k) nth_element(q,q+k,q+last);
        for(int i=0;i<k;i++) v[i]=q[i].second;
        return k;
    }
    void remote() {
        int l[K],r[K];
        int k=active?5:7;
        int nl=wing<false>(l,k),nr=wing<true>(r,k);
        for(int a=0;a<nl;a++) {
            int i=l[a];
            for(int b=0;b<nr;b++) extra(i,r[b]);
            List& adj=go[t.a[i]];
            for(int b=0;b<min(9,adj.size);b++) extra(i,cut(adj.to[b]));
            for(int z=1;z<=5;z++) {
                extra(i,i+z); extra(i,h-z);
            }
        }
        for(int b=0;b<nr;b++) {
            int j=r[b];
            List& adj=backTo[t.a[j+1]];
            for(int a=0;a<min(9,adj.size);a++) extra(t.pos[adj.to[a]],j);
            for(int z=1;z<=5;z++) {
                extra(j-z,j); extra(h+z,j);
            }
        }
    }
    void enumerate() {
        for(Arc& a:state.next) a.key=neg;
        threshold=active+1<cap ? nextafterf(-.93f-heat*8,neg): -neg;
        low=high=h;
        mask=lineage[active];
        base=state.gain+old(h);
        local<false,false>(); local<true,false>(); local<false,true>();
        if(farStep) {
            memset(ready,0,n+1);
            memset(ready+low,1,high-low+1);
            remote();
        }
        if(band) {
            int size=pinned && !active?3:2;
            for(int i=max(0,h-band);i<=min(n,h+band);i++) {
                int a=min(h,i),c=max(h,i);
                for(int len=1;len<=size;len++) bridge(a,c,len),bridge(a-len,c-len,len);
            }
            List& p=go[t.a[h]];
            for(int i=0;i<min(8,p.size);i++) {
                int j=cut(p.to[i]),a=min(h,j),c=max(h,j);
                bridge(a,c,1); bridge(a-1,c-1,1);
            }
        }
    }
};
/** 从一个接缝展开搜索，允许继承尚未收回的上一步代价。 */
bool tree(int h,int depth,float pending=0) {
    cap=depth;
    node[0].t=cur;
    node[0].root=cur.a[h];
    node[0].gain=pending;
    target=heat*(hot?gumbel():logf(uniform01()));
    // 只有净值超过接受线的收束才会被执行。续步也必须达到树队列的最低展开分。
    answer.key=target;
    indexNoise=rnd();
    int undoX[4*Limit],undoY[4*Limit],size=0;
    for(active=0;active<cap;active++) {
        Node& u=node[active];
        Search s{u.t,u,u.t.pos[u.root]};
        s.enumerate();
        if(answer.key>target || active+1==cap) break;
        float priority=neg;
        int parent=-1;
        for(int i=0;i<=active;i++) if(node[i].next[0].key>priority)
            priority=node[i].next[0].key,parent=i;
        if(parent<0 || priority<-.93f-heat*8) break;
        Node& p=node[parent];
        Arc v=p.next[0];
        for(int i=1;i<Width;i++) p.next[i-1]=p.next[i];
        p.next[Width-1].key=neg;
        Node& child=node[active+1];
        child.t=p.t; child.root=v.port; child.gain=v.gain;
        unsigned bit=1u<<(active+1);
        lineage[active+1]=lineage[parent]|bit;
        v.m.arcs([&](int i,int) {
            int x=p.t.a[i],y=p.t.a[i+1];
            removed[x][y]|=bit;
            undoX[size]=x; undoY[size]=y; ++size;
        });
        v.m.play(child.t);
        keep(child.t);
    }
    for(int i=0;i<size;i++) removed[undoX[i]][undoY[i]]=0;
    if(answer.key<=target) return false;
    cur=node[winner].t;
    answer.m.play(cur);
    keep(cur);
    return true;
}


// 把两份不相邻的任务抽走，合并成一条有向边，插到第三处。
// 费用先分别算两次单点移动，再修正两个活动任务间的一对。
bool joinPair(int root) {
    const int *a=cur.a;
    int bx=0,by=0,bh=0,port=0;
    float high=neg;
    auto d=[&](int x,int h) {
        int p=cur.pos[x];
        return 1LL*(cur.u[h]-cur.u[p])*P[x]-1LL*(cur.v[h]-cur.v[p])*O[x];
    };
    auto trial=[&](int x,int y) {
        if(!x || !y)return;
        int i=cur.pos[x],j=cur.pos[y];
        if(abs(i-j)<2)return;
        int l=a[i-1],r=a[i+1],u=a[j-1],v=a[j+1];
        float base=loss[l][x]+loss[x][r]+loss[u][y]+loss[y][v]-loss[l][r]-loss[u][v]-loss[x][y];
        ll fix=1LL*O[x]*P[y]-1LL*O[y]*P[x];
        auto insert=[&](int h) {
            if(h==i || h==j || h+1==i || h+1==j)return;
            int q=h+1-(h>=i)-(h>=j);
            if(q<L[x] || q>H[x] || q+1<L[y] || q+1>H[y])return;
            int b=a[h],c=a[h+1];
            ll dc=d(x,h)+d(y,h)+fix*(1+(i<j)-(h<j)-(h>=i));
            float gain=base+loss[b][c]-loss[b][x]-loss[y][c]-float(dc*price);
            int p=l;
            float bad=loss[l][r];
            if(loss[u][v]>bad)p=u,bad=loss[u][v];
            if(loss[b][x]>bad)p=b,bad=loss[b][x];
            if(loss[y][c]>bad)p=y,bad=loss[y][c];
            float key=gain+.82f*max(0.f,bad)+(.019f+.5f*heat)*gumbel();
            if(key<=high)return;
            auto where=[&](int z) {
                if(z==x)return q;
                if(z==y)return q+1;
                int k=cur.pos[z];
                return k-(k>i)-(k>j)+2*(k>h);
            };
            for(int z:in[x])if(where(z)>=q)return;
            for(int z:out[x])if(where(z)<=q)return;
            for(int z:in[y])if(where(z)>=q+1)return;
            for(int z:out[y])if(where(z)<=q+1)return;
            if(openWindows<n)for(int k=min({i,j,h+1});k<=max({i,j,h});k++){
                int z=a[k],t=where(z);
                if(t<L[z] || t>H[z])return;
            }
            high=key;bx=x;by=y;bh=h;port=p;
        };
        for(int t=0;t<min(10,go[y].size);t++){
            int z=go[y].to[t];
            insert(z?cur.pos[z]-1:n);
        }
        for(int t=0;t<min(10,backTo[x].size);t++)insert(cur.pos[backTo[x].to[t]]);
        for(int r=0;r<5;r++)insert(clamp((i+j)/2+pick(21)-10,0,n));
    };
    int x=a[root],y=a[root+1];
    for(int i=0;i<min(14,go[x].size);i++)trial(x,go[x].to[i]);
    for(int i=0;i<min(14,backTo[y].size);i++)trial(backTo[y].to[i],y);
    if(!bx || high<-.65f-heat*8)return false;
    Route start=cur;
    auto costStart=start.c;
    double floor=heat*log(uniform01());
    double prior=0;
    for(int i=0;i<=n;i++)prior-=loss[cur.a[i]][cur.a[i+1]];
    int count=0;
    for(int i=0;i<=n;i++){
        int z=start.a[i];
        if(i && z!=bx && z!=by)cur.a[++count]=z;
        if(i==bh)cur.a[++count]=bx,cur.a[++count]=by;
    }
    cur.count();
#ifdef CHECK
    if(count!=n || !legal(cur))abort();
#endif
    keep(cur);
    tree(cur.pos[port],12);
    double value=(costStart-cur.c)*price;
    for(int i=0;i<=n;i++)value-=loss[cur.a[i]][cur.a[i+1]];
    if(value-prior<=floor){cur=start;return false;}
    return true;
}

// 仅在费用超支时启用。交换 A B C -> C B A，A、C 等长时可跳过任意固定槽。
namespace Fee {
Route t;
int *a=t.a,*u=t.u,*v=t.v,*p=t.pos;
double table[65536];
int freeCount, slot[N];
void save() {
    if(t.c>=cheap.c) return;
    t.count();
    #ifdef CHECK
    if(!legal(t)) abort();
    #endif
    if(legal(t)) keep(t);
}
inline bool check(int l,int i,int j,int r) {
    for(int k=l;k<i;k++) {
        int x=a[k];
        if(H[x]-k<r-i+1) return false;
        for(int y:out[x]) if(p[y]<=r && p[y]>=i) return false;
    }
    for(int k=j;k<=r;k++) {
        int x=a[k];
        if(k-L[x]<j-l) return false;
        for(int y:in[x]) if(p[y]>=l && p[y]<j) return false;
    }
    int diff=r-j+1-(i-l);
    if(diff>0) {
        for(int k=i;k<j;k++) if(k+diff>H[a[k]]) return false;
    } else if(diff<0) {
        for(int k=i;k<j;k++) if(k+diff<L[a[k]]) return false;
    }
    return true;
}
inline ll delta(int l,int i,int j,int r) {
    ll oa=u[i-1]-u[l-1], ob=u[j-1]-u[i-1], oc=u[r]-u[j-1];
    ll pa=v[i-1]-v[l-1], pb=v[j-1]-v[i-1], pc=v[r]-v[j-1];
    return pa*(ob+oc)-oa*(pb+pc)+oc*pb-ob*pc;
}
inline void apply(int l,int i,int j,int r,ll d) {
    int b[40];
    int ka=i-l,kc=r-j+1;
    for(int k=0;k<ka;k++) b[k]=a[l+k];
    for(int k=0;k<kc;k++) b[ka+k]=a[j+k];
    if(kc!=ka) memmove(a+l+kc,a+i,(j-i)*sizeof(int));
    for(int k=0;k<ka;k++) a[r-ka+1+k]=b[k];
    for(int k=0;k<kc;k++) a[l+k]=b[ka+k];
    t.rebuild(l,r); t.c+=d;
    #ifdef CHECK
    Route cp=t; cp.count(); if(!legal(cp)||cp.c!=t.c) abort();
    #endif
}
int mark[N],shadow[N],where[N],tick;
// 顺次将一项向右推，碰到它仍在窗内的后继就一起携带。
// 扫到的其他任务可以不动，或填入前方任意合法空位。反向时交换先后关系。
template<int d>
void drag(int l,int len,double temp){
    constexpr int Max=7;
    int queue[Max]={a[l]},hole[Max]={0},k=1;
    mark[a[l]]=++tick;
    int extra=pick(5)?0:1+pick(2);
    int jump=pick(4)?0:1+pick(3);
    int skip=pick(16);
    if(skip>5) skip=0;
    int end=0;
    for(int s=1;s<len;s++) {
        int p0=l+d*s, x=a[p0];
        int low=d==1 ? L[x]-l:l-H[x];
        bool wait=s<=extra;
        for(int y:(d==1?in[x]:out[x])) {
            if(mark[y]==tick) {wait=true; break;}
            int pos=d*(p[y]-l);
            if(pos>=0) low=max(low,where[y]+1);
        }
        if(wait) {
            if(k==Max)break;
            queue[k]=x;hole[k++]=s;
            mark[x]=tick;
        } else {
            int z=0;
            while(z<k && hole[z]<low) ++z;
            if(z<k && (!skip || pick(8)>=skip)){
                if(jump && z+1<k) z+=pick(k-z);
                where[x]=hole[z]; shadow[hole[z]]=x;
                for(int h=z+1;h<k;h++) hole[h-1]=hole[h];
                hole[k-1]=s;
            } else where[x]=s,shadow[s]=x;
        }
        for(int h=0;h<k;h++){
            int q=l+d*hole[h];
            if(q<L[queue[h]] || q>H[queue[h]])return;
        }
        end=s;
    }
    if(!hole[0]) return;
    for(int h=0;h<k;h++) shadow[hole[h]]=queue[h];
    int r=l+d*end,lo=min(l,r),hi=max(l,r);
    ll diff=0,sz=0;
    for(int i=lo;i<=hi;i++) {
        int x=shadow[(i-l)*d];
        diff+=sz*P[x]-1LL*(u[i-1]-u[lo-1])*P[a[i]]; sz+=O[x];
    }
    if(diff>0 && diff>temp*table[rnd()&65535]) return;
    for(int h=0;h<=end;h++) a[l+d*h]=shadow[h];
    t.rebuild(lo,hi); t.c+=diff;
    #ifdef CHECK
    Route cp=t; cp.count(); if(!legal(cp)||cp.c!=t.c)abort();
    #endif
}

// 固定一路向右移动的 x，先跨至 i 再跨至 j，费用增量只与 i,j 有关。
// 原本在 i 的任务已被挪到更左，因此 y 在 i 的原前驱可以保留。
template<int d>
void path(int l) {
    int x=a[l],last=d==1?H[x]:L[x];
    for(int y:(d==1?out[x]:in[x]))
        if(d*(p[y]-last)<=0) last=p[y]-d;
    if(d*(last-l)<1)return;
    ll dist[N];int parent[N];
    dist[l]=0;
    int best=l;
    for(int j=l+d;j!=last+d;j+=d) {
        int y=a[j],first=d==1?max(l,L[y]):min(l,H[y]);
        for(int z:(d==1?in[y]:out[y])) if(d*(p[z]-first)>0) first=p[z];
        ll dx=(P[x]-P[y]),dy=(O[y]-O[x]);
        int io=d==1?j-1:j;
        ll base=dx*u[io]+dy*v[io]+d*(1LL*O[y]*P[x]-1LL*O[x]*P[y]);
        ll value=1LL<<58;
        int at=l;
        for(int i=first;i!=j;i+=d){
            int k=d==1?i:i-1;
            ll z=dist[i]-dx*u[k]-dy*v[k];
            if(z<value) value=z,at=i;
        }
        dist[j]=value+base;parent[j]=at;
        if(dist[j]<dist[best])best=j;
    }
    if(best==l)return;
    int y=x;
    for(int i=best;i!=l;i=parent[i])swap(a[i],y);
    a[l]=y;
    t.rebuild(min(l,best),max(l,best));
    t.c+=dist[best];
    #ifdef CHECK
    Route cp=t;cp.count();if(cp.c!=t.c||!legal(cp))abort();
    #endif
}
void paths(double end){
    Route init=cheap;
    for(int run=0;run<4;run++){
        ll c=t.c;
        for(int i=1;i<=n;i++){
            if(i%8==0 && seconds()>=end)return;
            if(run%2) path<-1>(i); else path<1>(n+1-i);
        }
        save();
        if(record>=0 || (run%2 && c==t.c))break;
    }
}


// 将区间按受窗限制程度和紧邻的依赖簇分成四条子序列，保留各子序列的相对顺序。
// 只需限制三条子序列相对原前缀的数量偏移，第四条由总长度决定。
void merge4(int lo,int hi,int mode) {
    constexpr int D=4, W=2*D+1, stride[]={W*W,W,1,0},M=W*W*W;
    static ll dp[2][M];
    static unsigned char from[N][M];
    int color[N],idx[N],len[4]={},q[4][N],s[4][N]={},req[N][4]={};
    int div=pick(8)+3,gap=pick(11)+2,slack=pick(4);
    for(int i=lo;i<=hi;i++) {
        int x=a[i],c=pick(div);
        if(mode==0) c=c<2?c:min(i-L[x],H[x]-i)<=slack?2:3;
        if(mode==1) c=c<2?c:2+pick(2);
        if(mode==2) c=c<2?c:2+(L[x]+H[x]>2*i);
        if(mode==3) c=pick(4);
        if(mode!=3) for(int y:in[x]) if(p[y]>=lo && i-p[y]<=gap && (color[y]<2 || !pick(2))) c=color[y];
        color[x]=c;
        idx[x]=++len[c];q[c][len[c]]=x;s[c][len[c]]=s[c][len[c]-1]+O[x];
        for(int y:in[x])if(p[y]>=lo)req[x][color[y]]=max(req[x][color[y]],idx[y]);
    }
    int goal=M/2,at[4]={};
    fill(dp[0],dp[0]+M,LLONG_MAX);
    dp[0][goal]=0;
    for(int j=lo;j<=hi;j++) {
        int t0=(j-lo)&1,ori=color[a[j]];
        auto old=dp[t0],cur=dp[t0^1];
        fill(cur,cur+M,LLONG_MAX);
        for(int z=0;z<M;z++)if(old[z]!=LLONG_MAX){
            int h[4]={z/(W*W)-D,z/W%W-D,z%W-D,0};
            int count[4]={at[0]+h[0],at[1]+h[1],at[2]+h[2],at[3]-h[0]-h[1]-h[2]};
            int sum=s[0][count[0]]+s[1][count[1]]+s[2][count[2]]+s[3][count[3]];
            for(int c=0;c<4;c++){
                if(count[c]==len[c] || (c!=ori&&(h[c]==D||h[ori]==-D)))continue;
                int x=q[c][count[c]+1];
                if(j<L[x] || j>H[x])continue;
                int *r=req[x];
                if(r[0]>count[0]||r[1]>count[1]||r[2]>count[2]||r[3]>count[3])continue;
                int id=z+stride[c]-stride[ori];
                ll val=old[z]+1LL*sum*P[x];
                if(val<cur[id])cur[id]=val,from[j][id]=c;
            }
        }
        ++at[ori];
    }
    ll old=0;
    for(int j=lo;j<=hi;j++) old+=1LL*(u[j-1]-u[lo-1])*P[a[j]];
    ll newC=dp[(hi-lo+1)&1][goal];
    if(newC>=old)return;
    int z=goal;
    for(int j=hi;j>=lo;j--) {
        int c=from[j][z];
        z+=stride[color[a[j]]]-stride[c];
        a[j]=q[c][at[c]--];
    }
    t.rebuild(lo,hi); t.c+=newC-old;
    #ifdef CHECK
    Route cp=t;cp.count();if(cp.c!=t.c||!legal(cp))abort();
    #endif
    save();
}
void localDP(int tries,double end) {
    for(int j=0;j<tries && record<0 && seconds()<end;j++) {
        int width=min(n,64+pick(168)),l=1+pick(n-width+1);
        int mode=pick(10);
        merge4(l,l+width-1,mode<5?0:mode<7?1:mode<9?2:3);
    }
}

// 两个局部解即使有任务相差上百个位置，每条前缀上的集合差仍可能很小。
// 取两位置的包络窗，给相交的窗分配不同颜色。状态只记已到达、尚未执行的颜色。
// 常数项和已选总长度由状态确定，故每种状态只需保存费用最低的一条前缀。
void fuse(const Route& x,const Route& y,double end) {
    constexpr int W=16, M=1<<W;
    static int list[2][M],sum[2][M],who[N][W],req[N][W];
    static ll dp[2][M];
    static unsigned char way[N][M];
    int L0[N],H0[N],color[N],enter[N],leave[N];
    for(int ext=2;ext>=0;ext--) {
        int cnt[N]={};
        for(int i=1;i<=n;i++){
            L0[i]=max(L[i],min(x.pos[i],y.pos[i])-ext);
            H0[i]=min(H[i],max(x.pos[i],y.pos[i])+ext);
            ++cnt[L0[i]];--cnt[H0[i]+1];
        }
        int peak=0;
        for(int i=1;i<=n;i++) peak=max(peak,cnt[i]+=cnt[i-1]);
        if(peak<=W)break;
        if(!ext)return;
    }
    fill(leave,leave+n+1,0);
    int free=M-1;
    for(int i=1;i<=n;i++){
        free|=leave[i-1];enter[i]=0;
        for(int j=1;j<=n;j++) if(L0[j]==i) {
            int c=color[j]=__builtin_ctz(free);
            enter[i]|=1<<c;leave[H0[j]]|=1<<c;
            free^=1<<c;
            for(int k=i;k<=H0[j];k++) who[k][c]=j,req[k][c]=0;
        }
    }
    for(int i=1;i<=n;i++) for(int j:in[i])
        for(int k=L0[i];k<=H0[j];k++)req[k][color[i]]|=1<<color[j];
    fill(dp[0],dp[0]+M,LLONG_MAX);
    fill(dp[1],dp[1]+M,LLONG_MAX);
    int size=1;
    dp[0][0]=c0; list[0][0]=sum[0][0]=0;
    for(int i=1;i<=n;i++){
        if((i%4==0 || size>1000) && seconds()>=end)return;
        int a=(i-1)&1,b=a^1,ns=0;
        for(int k=0;k<size;k++) {
            int m=list[a][k],live=m|enter[i],due=live&leave[i];
            ll val=dp[a][m];
            dp[a][m]=LLONG_MAX;
            if(due&(due-1))continue;
            for(int rem=due?due:live;rem;rem&=rem-1) {
                int c=__builtin_ctz(rem);
                if(live&req[i][c]) continue;
                int u=who[i][c],next=live^(1<<c);
                ll z=val+1LL*sum[a][m]*P[u];
                if(z>=dp[b][next])continue;
                if(dp[b][next]==LLONG_MAX)list[b][ns++]=next;
                dp[b][next]=z;way[i][next]=c;sum[b][next]=sum[a][m]+O[u];
            }
        }
        size=ns;
    }
    if(dp[n&1][0]>=cheap.c)return;
    Route ans{};
    int m=0;
    for(int i=n;i>0;i--){
        int c=way[i][m];
        ans.a[i]=who[i][c];
        m=(m|(1<<c))&~enter[i];
    }
    ans.count();
    #ifdef CHECK
    if(ans.c!=dp[n&1][0] || !legal(ans))abort();
    #endif
    if(legal(ans))keep(ans);
}

inline void step(double temp) {
    int f=pick(freeCount), e=pick(16);
    int k=e<4?2:e<9?7:e<13?24:e<15?67:freeCount-1;
    int g=f+1+pick(min(k,freeCount-1));
    if(g>=freeCount) g-=freeCount;
    if(!pick(32)){
        int z=slot[f],hop=pick(2)?33:n;
        if(rnd()&1) drag<1>(z,1+pick(min(n-z,hop)+1),temp);
        else drag<-1>(z,1+pick(min(z-1,hop)+1),temp);
        return;
    }
    if(f>g) swap(f,g);
    int l=slot[f],r=slot[g],len=r-l+1;
    int ka=1,kc=1,mode=pick(16);
    if(mode>=6) {
        int b=pick(10)<6?1:2+pick(5);
        if(mode<13) {
            b=min(b,len-1);
            if(rnd()&1) ka=b,kc=0; else kc=b,ka=0;
        } else if(mode<15) {
            ka=kc=min(b+1,len/2);
        } else {
            ka=min(b,len/2);kc=min(1+pick(5),len-ka);
        }
    }
    int i=l+ka,j=r-kc+1;
    if((ka && H[a[l]]<l+len-ka) || (kc && L[a[r]]>r+kc-len))return;
    ll d=delta(l,i,j,r);
    if(d>0 && d>temp*table[rnd()&65535]) return;
    if(!check(l,i,j,r))return;
    apply(l,i,j,r,d);
}
}
void cheapSearch(double end) {
    using namespace Fee; seed=487312721;
    for(int i=1;i<=n;i++) if(L[cheap.a[i]]<H[cheap.a[i]]) slot[freeCount++]=i;
    if(freeCount<2) return;
    for(int i=0;i<65536;i++) table[i]=-log((i+.5)/65536.);
    double mean=double(cheap.u[n])*cheap.v[n]/(n*n);
    Route init=cheap;
    for(int run=0;seconds()<end && record<0;run++){
        Route elite=cheap;
        bool fresh=run>=4 && run%3;
        if(fresh) cheap=init;
        t=cheap;
        int batches=(run==0?14:fresh?18:6)*n;
        double high=run==0?5.5:fresh?4.5+uniform01()*9:.35+uniform01()*2;
        for(int z=0;z<batches;z++) {
            if(seconds()>=end) {keep(elite);return;}
            double temp=high*mean*exp(-7.8*z/batches);
            for(int r=0;r<512;r++) step(temp);
            save();
            if(record>=0) return;
        }
        t=cheap;
        paths(end);
        if(record<0) rescueSlots(end);
        t=cheap;
        localDP(run==0?160:72,end);
        Route local=cheap;
        keep(elite);
        if(record<0 && seconds()<end) {
            fuse(elite,local,end);
            t=cheap;
            paths(end);
        }
    }
}

// 两个亲本共同的有向段收成块。只保留它们一致的块间次序。
// 所有原始依赖均保留，但不同意的次序可以在一次 DP 中联合翻转。
namespace Ideal {
using Set=bitset<N>;
using U=unsigned long long;
struct Block {int start,x,y,len,lo,hi,o,p,rank; U salt;} b[N];
constexpr int Max=3000, Hcap=8192, Width=11;
struct Choice {int item,next,side; double val;};
struct State {Set used; Choice opt[Width]; int size;};
State state[Max];
int table[Hcap],stamp[Hcap],epoch,size,m;
double mu,rho,stop;
bool expired;
int visit(const Set& used,U key,int count,int taken,int sum) {
    int h=key&(Hcap-1);
    while(stamp[h]==epoch) {
        if(state[table[h]].used==used) return table[h];
        h=(h+1)&(Hcap-1);
    }
    if(size==Max || (!(size&255) && seconds()>=stop)) {
        expired=true; return 0;
    }
    int id=size++;
    stamp[h]=epoch;table[h]=id;
    auto& z=state[id];
    z.used=used; z.size=0;
    // 依次扫描未排块，第二亲本中的名次创前缀新低，恰好等价于没有未排的共同前驱。
    int low=m,branches=0;
    for(int i=0;i<m;i++) if(!used[i] && b[i].rank<low) {
        auto& v=b[i];
        low=v.rank;
        if(++branches>Width){expired=true;return 0;}
        if(taken<v.lo || taken>v.hi)continue;
        double cost=mu*sum*v.p;
        if(count+1==m) {
            z.opt[z.size++]={i,-1,0,-cost};
            break;
        }
        Set path=used;path.set(i);
        int next=visit(path,key^v.salt,count+1,taken+v.len,sum+v.o);
        if(expired)return 0;
        auto& r=state[next];
        double high=-1e100; int side=-1;
        for(int j=0;j<r.size;j++) {
            auto& c=r.opt[j];
            int x=b[c.item].x;
            double gain=c.val+S[v.y][x]-rho*R[v.y][x];
            if(gain>high) high=gain,side=j;
        }
        if(side>=0) z.opt[z.size++]={i,next,side,high-cost};
    }
    return id;
}
void blend(double deadline) {
    m=0;
    int where[N],paths[N],ways=1;
    for(int i=1;i<=n;) {
        auto& v=b[m];
        v={};v.start=i;v.x=best.a[i];v.hi=n;
        do {
            v.y=best.a[i++];
            ++v.len; v.o+=O[v.y];v.p+=P[v.y];
            v.lo=max(v.lo,L[v.y]-v.len);
            v.hi=min(v.hi,H[v.y]-v.len);
        } while(i<=n && cur.pos[best.a[i]]==cur.pos[v.y]+1);
        U a=v.x*0x9e3779b97f4a7c15ULL;
        v.salt=(a^(a>>29))*0xbf58476d1ce4e5b9ULL;
        where[v.x]=m++;
    }
    if(m<2)return;
    for(int i=0,p=1;i<m;i++) {
        auto& v=b[where[cur.a[p]]];
        v.rank=i; p+=v.len;
    }
    // 每个下闭集合由极大元唯一决定，反链正好是第二名次的严格下降子序列。
    // 先算状态总数，规模过大则放弃这次重组。
    for(int i=0;i<m;i++) {
        paths[i]=1;
        for(int j=0;j<i;j++) if(b[j].rank>b[i].rank) paths[i]+=paths[j];
        ways+=paths[i];
        if(ways>Max+1)return;
    }
    stop=deadline; expired=false;size=0;++epoch;
    mu=double(max(best.g,1))/B;
    rho=max(best.g,1)*.000002;
    int id=visit({},0,0,0,0);
    if(expired || !state[id].size)return;
    int side=0;
    for(int j=1;j<state[id].size;j++)
        if(state[id].opt[j].val>state[id].opt[side].val)side=j;
    Route r{};
    int p=0;
    while(id!=-1) {
        auto& c=state[id].opt[side];
        auto& v=b[c.item];
        for(int j=0;j<v.len;j++)r.a[++p]=best.a[v.start+j];
        side=c.side;id=c.next;
    }
    r.count();
    if(p==n && r.c<=B && r.value()>record && legal(r)) keep(r);
}
}

namespace Braid {
// 新状态是一对尚未接合的有序子序列。
// 从一个任务出发，将后续任务逐个分流到前队或延迟队。
// 延迟任务的后继也可以留在延迟队，因而可整体迁移一串依赖，
// 同时允许无关任务穿过这串依赖。分流次数和最终块数均不固定。
constexpr int Words=3, MaxSpan=Words*64, Beam=10;
using Word=uint64_t;
int mode,level=-1;
float opening;
bool cheapOnly;

/** 删除传递边后估计链状依赖的覆盖率，控制新搜索的时间比例。 */
void classify() {
    int din[N]={},dout[N]={},next[N]={};
    int freedom=0;
    for(int x=1;x<=n;x++) {
        freedom+=H[x]-L[x];
        for(int y:out[x])if((after[x]&before[y]).none()) {
            ++din[y];++dout[x];next[x]=y;
        }
    }
    int links=0,branch=0;
    for(int x=1;x<=n;x++) {
        if(dout[x]==1 && din[next[x]]==1)++links;
        branch+=din[x]>1 || dout[x]>1;
    }
    if(n<36 || freedom<7*n || fixedCount*5>n)return;
    if(links*3>=n && branch*3<=n)mode=2;
    else if(links*7>=n && branch*2<=n)mode=1;
}

/** 按当前优解的接缝损失分位数估计暂时断开一条边的代价。 */
float quantile(const Route& t,float fraction) {
    float w[N];
    for(int i=0;i<=n;i++)w[i]=original[t.a[i]][t.a[i+1]];
    int k=clamp(int(n*fraction),0,n);
    nth_element(w,w+k,w+n+1);
    return w[k];
}

/** 升温初期将昂贵接缝视作开放端口，再逐步恢复全部实际代价。 */
void release(int k) {
    if(k==level)return;
    level=k;
    if(k>=9) {
        memcpy(loss,original,sizeof loss);
        return;
    }
    float f=k/9.f;
    float limit=quantile(best,.30f+.59f*f);
    float tail=.23f+.77f*f*f;
    for(int i=0;i<=n;i++)for(int j=0;j<=n;j++) {
        float w=original[i][j];
        loss[i][j]=w<=limit?w:limit+tail*(w-limit);
    }
}

// 延迟队的成员集合决定依赖可行性，其产出和单价决定下一次穿越费用。
// 两个队尾决定下一条边。room 是全部延迟任务剩余的共同顺移空间。
struct Label {
    Word held[Words];
    int front,back,len,room,o,p;
    int port;
    float gain,debt,key;
};

struct Result {
    Label label;
    int step,port;
    float score,gain;
};

/** 统一正反方向的边收益，并在宏观扰动中软化尚未确定的接缝。 */
template<int D,bool force>
inline float edge(int x,int y) {
    float w=D==1?loss[x][y]:loss[y][x];
    if constexpr(force)w=min(w,opening)+.22f*max(0.f,w-opening);
    return w;
}

/** 保存新接缝中最值得继续修复的一条。 */
template<int D>
inline void debt(Label& s,int x,int y,float value) {
    if(value>s.debt) {
        s.debt=value;
        s.port=D==1?x:y;
    }
}

/** 按两队的成员位图直接生成最终排列，所有中间分流均无需改动原排列。 */
template<int D>
void write(const Route& start,int first,const Result& res) {
    int u=0,v=res.step+1-res.label.len;
    for(int k=0;k<=res.step;k++) {
        bool second=(res.label.held[k>>6]>>(k&63))&1;
        int j=second?v++:u++;
        cur.a[first+D*j]=start.a[first+D*k];
    }
    cur.count();
#ifdef CHECK
    if(!legal(cur))abort();
#endif
    keep(cur);
}

/**
 * 枚举二路稳定分流，扫描中的每个前缀都可立即接合成完整排列。
 * 新任务进入前队时，恰好越过延迟队的所有任务，费用用一次叉积结算。
 * 同队续接保留原边，换队产生新接缝。按换队方向和延迟量保留不同分支。
 */
template<int D,bool force>
bool scan(int first,int span,int minimum,int depth) {
    int length=min({span,MaxSpan-1,D==1?n-first:first-1});
    if(length<1 || minimum>length)return false;
    const int *a=cur.a;
    int x=a[first],prev=a[first-D];
    int maxShift=D==1?H[x]-first:first-L[x];
    if(maxShift<max(1,minimum))return false;
    Label live[Beam+4];
    live[0]={};
    live[0].held[0]=1;
    live[0].front=prev;
    live[0].back=x;
    live[0].len=1;
    live[0].room=maxShift;
    live[0].o=O[x];live[0].p=P[x];
    live[0].gain=edge<D,force>(prev,x);
    live[0].key=1000;
    int count=1;
    int width=force?Beam:cheapOnly?8:6+pick(5);
    float jitter=force?.115f:cheapOnly?.012f:.028f+.36f*heat;
    float line=force?neg:cheapOnly?0.f:
               heat*(hot?gumbel():logf(uniform01()));
    float openLine=-.93f-7.f*heat;
    Result closed{},open{};
    closed.score=line;open.score=openLine;
    bool got=false,partial=false;

    for(int step=1;step<=length && count;step++) {
        int pos=first+D*step,z=a[pos];
        int last=a[pos-D],next=a[pos+D];
        int earlier=D==1?pos-L[z]:H[z]-pos;
        int later=D==1?H[z]-pos:pos-L[z];
        Word need[Words]={};
        for(int y:(D==1?in[z]:out[z])) {
            int k=D*(cur.pos[y]-first);
            if(unsigned(k)<unsigned(step))need[k>>6]|=Word(1)<<(k&63);
        }
        float old=edge<D,force>(last,z);
        float suffix=edge<D,force>(z,next);
        float join=edge<D,force>(z,x);
        int kept=0;
        Label fresh[4];
        float high[4]={neg,neg,neg,neg};

        // 同队续接不增加断边。换队分支按队尾方向和负载分组竞争。
        auto offer=[&](Label& v,bool changed,bool second) {
            if(!v.room)return;
            int moved=step+1-v.len;
            float key=v.gain+.53f*v.debt+jitter*gumbel();
            if constexpr(force)key+=.065f*min(moved,minimum);
            if(!moved)key=1000;
            v.key=key;
            if(!changed)live[kept++]=v;
            else {
                int group=2*int(second)+int(3*v.len>step+3);
                if(key>high[group])high[group]=key,fresh[group]=v;
            }
        };

        for(int j=0;j<count;j++) {
            Label s=live[j];
            bool fromBack=s.back==last;
            bool blocked=((s.held[0]&need[0]) |
                          (s.held[1]&need[1]) |
                          (s.held[2]&need[2]))!=0;
            if(!blocked && s.room>0 && earlier>=s.len) {
                Label v=s;
                --v.room;
                ll dc=1LL*O[z]*s.p-1LL*P[z]*s.o;
                v.gain-=float(D*dc*price);
                if(fromBack) {
                    float w=edge<D,force>(s.front,z);
                    v.gain+=old-w;
                    debt<D>(v,s.front,z,w);
                }
                v.front=z;
                int moved=step+1-v.len;
                if(moved>=minimum) {
                    float tail=edge<D,force>(s.back,next);
                    float gain=v.gain+suffix-join-tail;
                    float score=gain;
                    if constexpr(force)score+=.104f*gumbel();
                    else if(hot)score+=heat*gumbel();
                    if(score>closed.score) {
                        closed={v,step,0,score,gain};
                        got=true;
                    } else if(!force && !got && depth && !hot && !cheapOnly) {
                        float bad=max({v.debt,join,tail});
                        float key=gain+credit*bad+jitter*gumbel();
                        if(key>open.score) {
                            int port=v.port;
                            if(bad==join)port=D==1?z:x;
                            else if(bad==tail)port=D==1?s.back:next;
                            open={v,step,port,key,gain};
                            partial=true;
                        }
                    }
                }
                offer(v,fromBack,false);
            }

            // 进入延迟队时，任务随后的额外位移仍为零。
            // 其前驱无论在哪一队，最终都会排在它之前。
            if(later>0 && s.room>0) {
                Label v=s;
                if(!fromBack) {
                    float w=edge<D,force>(s.back,z);
                    v.gain+=old-w;
                    debt<D>(v,s.back,z,w);
                }
                v.back=z;
                ++v.len;
                v.o+=O[z];v.p+=P[z];
                v.room=min(s.room,later);
                v.held[step>>6]|=Word(1)<<(step&63);
                offer(v,!fromBack,true);
            }
        }

        for(int j=0;j<4;j++)if(high[j]>neg/2)live[kept++]=fresh[j];
        while(kept>width) {
            int worst=0;
            for(int j=1;j<kept;j++)if(live[j].key<live[worst].key)worst=j;
            live[worst]=live[--kept];
        }
        count=kept;
    }
    if(!got && !partial)return false;
    Route start=cur;
    if(got) {
        write<D>(start,first,closed);
        return true;
    }

    // 将整次分流的欠账交给接缝树。禁止子分支简单撤销已断开的旧边。
    write<D>(start,first,open);
    int l=min(first,first+D*open.step)-1;
    int r=max(first,first+D*open.step);
    for(int i=l;i<=r;i++) {
        int u=start.a[i],v=start.a[i+1];
        if(cur.a[cur.pos[u]+1]!=v)removed[u][v]|=1u;
    }
    lineage[0]=1;
    bool ok=tree(cur.pos[open.port],depth,open.gain);
    lineage[0]=0;
    for(int i=l;i<=r;i++)removed[start.a[i]][start.a[i+1]]=0;
    if(!ok)cur=start;
    return ok;
}

/** 以当前昂贵接缝为起点，尝试让任意数量的相关任务共同跨越该区间。 */
bool step(int h,int depth) {
    bool forward=h==0 || (h<n && pick(2));
    int span=hot?25+pick(42):pick(5)?35+pick(54):100+pick(92);
    if(forward)return scan<1,false>(h+1,span,1,depth);
    return scan<-1,false>(h,span,1,depth);
}

/**
 * 强制改变一段依赖链的相对进度，随后在新位置重新退火。
 * 低费用排列只用于提名迁移方向，不固定任何非必需的先后关系。
 * 部分提名要求越过第一个相关后继，使普通单点移动无法完成该扰动。
 */
bool shock(int& root,int& width) {
    opening=quantile(cur,.43f);
    bool follow=pick(5)<3;
    for(int trial=0;trial<3;trial++) {
        float high=neg;
        int pivot=0,direction=1,shift=0;
        for(int j=0;j<14;j++) {
            int i=1+pick(n),x=cur.a[i];
            int delta=cheap.pos[x]-i;
            int d=follow && delta?(delta>0?1:-1):(pick(2)?1:-1);
            int space=d==1?H[x]-i:i-L[x];
            if(space<4)continue;
            int target=min(space,5+pick(29));
            int near=n+1;
            for(int y:(d==1?out[x]:in[x]))near=min(near,d*(cur.pos[y]-i));
            bool carry=near+2<=min(space,53) && pick(5);
            if(carry)target=max(target,min(space,near+2+pick(9)));
            if(follow && d*delta>0 && !carry)
                target=min(target,max(4,abs(delta)));
            int k=i+d*target;
            ll cost=1LL*(cur.u[k]-cur.u[i])*P[x]
                   -1LL*(cur.v[k]-cur.v[i])*O[x];
            if(d<0)cost+=1LL*O[x]*P[cur.a[k]]-1LL*P[x]*O[cur.a[k]];
            float merit=float(clamp(-price*cost,-1.5,1.5))
                       +.69f*carry+.49f*gumbel();
            if(follow)merit+=.021f*min(46,max(0,d*delta));
            if(merit>high)high=merit,pivot=i,direction=d,shift=target;
        }
        if(!pivot)break;
        int span=min(MaxSpan-1,shift+30+pick(62));
        bool ok=direction==1?scan<1,true>(pivot,span,shift,0)
                            :scan<-1,true>(pivot,span,shift,0);
        if(ok) {
            root=clamp(pivot+direction*shift/2,0,n);
            width=min(n,shift+12+pick(21));
            return true;
        }
    }
    return false;
}

/** 预算修复时将弧收益置零，直接搜索连续多次穿越后的总费用下降。 */
void reduce(double end) {
    if(!mode || record>=0)return;
    cur=cheap;
    cheapOnly=true;
    hot=false;heat=0;
    price=1/max(1.,double(cur.u[n])*cur.v[n]/n/n);
    for(int pass=0;pass<4 && record<0;pass++) {
        ll old=cur.c;
        int offset=pick(n);
        for(int j=0;j<n;j++) {
            if(!(j&7) && seconds()>=end) {
                cheapOnly=false;
                return;
            }
            int i=1+(j+offset)%n;
            if(pass&1)scan<-1,false>(i,115,1,0);
            else scan<1,false>(i,115,1,0);
            if(record>=0)break;
        }
        if((pass&1) && old==cur.c)break;
    }
    cheapOnly=false;
}
}

/** 联合使用接缝树、双队分流和局部重启，始终独立保存真实得分最高的可行解。 */
void solve(double end) {
    cur=best;
    market(cur);
    mult=1;
    double begin=seconds(),update=begin;
    if(begin>=end)return;
    int tries=0,ok=0,epoch=0;
    float bias=0;
    Braid::level=-1;
    while(seconds()<end) {
        double f=(seconds()-begin)/(end-begin);
        hot=f<.225;
        bool burst=f>.64;
        if(burst || (f>.21 && epoch%12==0)) cur=best;
        if(seconds()-update>.16 && end-seconds()>.05) {
            market(cur); update=seconds();
            Braid::level=-1;
        }
        if(Braid::mode==2)Braid::release(min(9,int(f*9/.142)));
        ++epoch;
        bool wave=burst && Braid::mode &&
                  pick(100)<(Braid::mode==2?57:22);
        int rounds=hot?256:burst?320+pick(320):max(256,n*2);
        int root=pick(n+1),changed[N],nd=0;
        int width=15+pick(64);
        float strength=.04f,amplitude=.10f+uniform01()*.16f;
        float goal=min(.35f*n,float(16+pick(44)));
        for(int i=0;i<=n;i++) {
            int x=cur.a[i];
            previous[x]=cur.a[i+1]; oldPos[x]=i;
        }
        if(wave) {
            price=mult*slope;
            wave=Braid::shock(root,width);
        }
        for(int z=0;z<rounds;z++) {
            float phase=float(z)/rounds;
            if(!(z&7)) {
                if(seconds()>end) return;
                nd=0;
                {
                    double over=(double(cur.c)-B)/max(1.,double(B-cheap.c));
                    mult=clamp(mult*exp(clamp(.15*over,-.055,.06)),1.,2048.);
                }
                price=mult*slope;
                if(!hot) {
                    for(int i=0;i<=n;i++) {
                        int x=cur.a[i];
                        if(previous[x]!=cur.a[i+1]) changed[nd++]=x;
                    }
                    float e=(goal-nd)/goal;
                    strength=clamp(strength+.056f*e,-.23f,.59f);
                    float rent=wave?.095f*max(0.f,1.f-2.5f*phase):
                               burst?(phase<.54?clamp(strength+.21f*e,-.25f,.75f):0)
                                    :amplitude*max(0.f,1.f-1.58f*phase);
                    for(int i=0;i<=n;i++) {
                        int y=previous[i];
                        loss[i][y]=original[i][y]+rent;
                    }
                }
            }
            int h=pick(n+1);
            if(!hot) {
                float top=neg;
                bool local=burst && nd && pick(10)<8;
                for(int i=0;i<5;i++) {
                    int a=local?clamp(cur.pos[changed[pick(nd)]]+pick(5)-2,0,n):
                          burst && pick(3)?clamp(root+pick(2*width+1)-width,0,n):pick(n+1);
                    float value=loss[cur.a[a]][cur.a[a+1]]+.245f*gumbel();
                    if(value>top) top=value,h=a;
                }
            }
            if(hot) {
                heat=.42*exp(-12*f+bias);
                if(Braid::mode==2 && f<.142)
                    heat*=float(.47+.53*f/.142);
            } else if(wave)heat=.175f*expf(-3.35f*phase);
            else heat=burst?.18f*expf(-5.2f*max(0.f,phase-.53f)):.255f*expf(-4.5f*(f-.225f));
            int k=pick(10);
            radius=hot?10+pick(9):k<5?8:k<9?12:20;
            thin=k==8 && !pinned?1+pick(3):0;
            // 依赖稠密时，长旋转容易跨过后继。多数树留给局部的深层续步。
            farStep=m*3>=n ? k<(wide?2:1) : k<8;
            band=pinned?(k<5?13:0):k==9?14:0;
            credit=.876f+.14f*uniform01();
            int depth=hot?(k<3?5:1):burst?8+int(phase*15):9+int(f*14);
            bool did;
            int rate=Braid::mode==2?(wave?23:hot?12:15):Braid::mode==1?5:0;
            if(rate && pick(100)<rate) {
                did=Braid::step(h,depth);
                if(!did && !hot && !pick(3))did=tree(h,depth);
            } else did=(!hot && !pick(9))?joinPair(h):tree(h,depth);
            if(hot) {
                ok+=did;
                if(++tries==256) {
                    float rate=.69*exp(-10*f)+.025;
                    bias=clamp(bias+.31f*(rate-ok/256.f),-1.f,.65f);
                    tries=ok=0;
                }
            }
        }
        if(!hot)for(int i=0;i<=n;i++)loss[i][previous[i]]=original[i][previous[i]];
        if(!hot && f>.39 && cur.c<=B && legal(best) && legal(cur)) Ideal::blend(end);
    }
}

/** 从启动时刻统一计时，优先满足硬预算，再利用剩余时间优化得分。 */
int run() {
    input();
    construct(false,1);
    if(n<=10)exact(1,c0,0,{});
    else {
        pathPricing(true);pathPricing(false);
        int freedom=0;
        for(int i=1;i<=n;i++) {
            freedom+=H[i]-L[i];
            pinned|=L[i]==H[i] && L[i]!=1 && H[i]!=n;
        }
        wide=freedom>.43*n*n;
        Braid::classify();
        for(int i=0;i<8;i++)for(int r=0;r<2;r++)construct(r,i);
        if(record<0 && n<=20)minimumDP();
        if(fixedCount<n && cheap.c!=LLONG_MAX) {
            const double end=deadline;
            if(record<0)rescueSlots(min(end,seconds()+.10));
            if(record<0 && seconds()<end)Braid::reduce(min(end,seconds()+.055));
            if(record<0 && seconds()<end)cheapSearch(end);
            if(record>=0 && seconds()+.03<end)solve(end);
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