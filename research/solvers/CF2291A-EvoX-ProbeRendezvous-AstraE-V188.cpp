// CF2291A · https://codeforces.com/contest/2291/problem/A
/*
  双向扫描生成非连续迁移组，一次规划可跨越多条依赖链。
  替换共同偏序重组。左右扫描共享所有会合点的候选，精修时合并互不干扰的改动。
  探索时只给一个弱接缝较高修复折扣，缺少替代邻居的端口降低折扣。
  风险是有限宽度遗漏互补组合，故限制规划耗时，保留原联合迁移和独立降费。
  首次进入预算立即存档。新版尚未实测。
*/
#pragma GCC optimize("O3,unroll-loops")
#include <bits/stdc++.h>
#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif
namespace routing {
using namespace std;
using ll = long long;
constexpr double deadline=SEARCH_MS*.001-.018;
using Clock = chrono::steady_clock;
auto startTime = Clock::now();
double seconds() {return chrono::duration<double>(Clock::now()-startTime).count();}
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
void exact(int k,ll c,int len,bitset<N> used) {
    static unsigned calls;
    static bool expired;
    if(expired || c>B) return;
    if(!(++calls&4095) && seconds()>=deadline) {expired=true;return;}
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


/** 固定背景后用子集 DP 降费。自由槽不超过二十时直接求全局最低费用。 */
void rescueSlots(double until){
    constexpr int K=20;
    static ll dp[1<<K];
    static int sum[1<<K],from[1<<K];
    int place[N],cnt=0;
    for(int i=1;i<=n;i++)if(L[cheap.a[i]]!=H[cheap.a[i]])place[cnt++]=i;
    for(int start=0;start<cnt && seconds()<until && record<0;start+=6){
        int m=min(cnt<=K?K:13,cnt-start);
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
        for(int s=0;s<full;s++){
            if(!(s&4095) && seconds()>=until)break;
            if(dp[s]==LLONG_MAX)continue;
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

// 用行列势估计断开各条弧的机会成本。
constexpr int K=24;
struct List {int size,to[K];};
List go[N], backTo[N];
float loss[N][N], original[N][N];
float reserveOut[N],reserveIn[N];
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
    // 比较三个会合位置的费用，修正反向任务对。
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
        // 原邻居通常在最优候选中，第二个选择估计释放端口后的替代代价。
        (rev?reserveIn:reserveOut)[x]=list.size>1?max(.09f,rank[1].first):8.f;
        for(int i=0;i<list.size;i++) list.to[i]=rank[i].second;
    }
}

inline ll cross(const Route &s,int i,int j,int k) {
    return 1LL*(s.u[k]-s.u[j])*(s.v[j]-s.v[i])-1LL*(s.v[k]-s.v[j])*(s.u[j]-s.u[i]);
}
// A M C 变为 C M A，允许两端长度不同。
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
            int shift=d-c-b+a;
            if(shift && openWindows<n) {
                if(shift>0) {
                    for(int i=b+1;i<=c;i++)if(H[t.a[i]]<i+shift)return false;
                } else {
                    for(int i=b+1;i<=c;i++)if(L[t.a[i]]>i+shift)return false;
                }
            }
        }
        return true;
    }
    template<class F> void arcs(F f) const {
        f(a,c); f(b,d); f(d,b==c?a:b);
        if(b!=c) f(c,a);
    }
    /** 暂存两翼后平移中段，降费时允许一翼为空。 */
    void permute(Route& t) const {
        if(b==c) rotate(t.a+a+1,t.a+b+1,t.a+d+1);
        else if(b-a==d-c) swap_ranges(t.a+a+1,t.a+b+1,t.a+c+1);
        else {
            int buf[N],l=b-a,r=d-c;
            memcpy(buf,t.a+a+1,l*sizeof(int));
            memcpy(buf+l,t.a+c+1,r*sizeof(int));
            memmove(t.a+a+r+1,t.a+b+1,(c-b)*sizeof(int));
            memcpy(t.a+a+1,buf+l,r*sizeof(int));
            memcpy(t.a+d-l+1,buf,l*sizeof(int));
        }
        t.rebuild(a+1,d);
    }
    /** 先结算旧排列上的交叉费和接缝，再更新位置。 */
    void play(Route& t) const {
        t.c+=charge(t);
        arcs([&](int i,int j) {
            int x=t.a[i],y=t.a[i+1],z=t.a[j+1];
            t.g+=S[x][z]-S[x][y]; t.e+=R[x][z]-R[x][y];
        });
        permute(t);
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
int previous[N];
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
    // 环序三切口的费用由前缀叉积给出，最弱新弧留给续步。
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
    /** 四切口交换，两端各自选择长度。 */
    void bridge(int a,int c,int len,int other=0) {
        int b=a+len,d=c+(other?other:len);
        if(a<0 || d>n || b>=c) return;
        if(H[t.a[a+1]]<=a+d-b || H[t.a[b]]<d || L[t.a[c+1]]>a+1) {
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
    /**
     * 四切口的接缝收益可拆成两次后继交换。
     * 先选有利的一对切口，再在两翼联合搜索另一对，费用仍精确计算。
     * 限制第二对的范围，避免枚举开销挤占深层搜索。
     */
    void crossed() {
        int left=-1,right=-1;
        float bestL=neg,bestR=neg;
        auto test=[&](int i) {
            if(abs(i-h)<2)return;
            int a=min(i,h),c=max(i,h);
            int x=t.a[a],y=t.a[c+1];
            float w=old(i)-loss[x][y]-loss[t.a[c]][t.a[a+1]]
                    -.0025f*(c-a)+amp*gumbel();
            if(c<n && L[y]<=a+1 && w>bestR) {
                bool ok=true;
                for(int z:in[y])if(t.pos[z]>a){ok=false;break;}
                if(ok)bestR=w,right=i;
            }
            if(a && H[x]>=c && w>bestL) {
                bool ok=true;
                for(int z:out[x])if(t.pos[z]<=c){ok=false;break;}
                if(ok)bestL=w,left=i;
            }
        };
        for(int i=max(0,h-15);i<=min(n,h+15);i++)test(i);
        const List& f=go[t.a[h]];
        const List& g=backTo[t.a[h+1]];
        for(int i=0;i<min(f.size,12);i++)test(cut(f.to[i]));
        for(int i=0;i<min(g.size,12);i++)test(t.pos[g.to[i]]);
        int span=active?5:8;
        if(right>=0) {
            int a=min(h,right),c=max(h,right);
            for(int i=1;i<=min(span,c-a-1);i++){
                for(int j=1;j<=min(span,n-c);j++)
                    if(i!=j)bridge(a,c,i,j);
                if(!active) {
                    const List& v=go[t.a[a+i]];
                    for(int k=0;k<min(6,v.size);k++) {
                        int j=cut(v.to[k])-c;
                        if(j>span && j<=32)bridge(a,c,i,j);
                    }
                }
            }
        }
        if(left>=0) {
            int b=min(h,left),d=max(h,left);
            for(int j=1;j<=min(span,d-b-1);j++)
                for(int i=1;i<=min(span,b);i++)
                    if(i!=j)bridge(b-i,d-j,i,j);
        }
    }
    /** 沿三个方向增量维护首次不可跨越的依赖和窗口。 */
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
    // 缓存中切口两端允许跨越的范围。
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
    // 按断边后的净代价选取远端切口。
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
        if(!hot && (band || (!active && farStep)))crossed();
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
bool tree(int h,int depth) {
    cap=depth;
    node[0].t=cur;
    node[0].root=cur.a[h];
    node[0].gain=0;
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


/** 抽取两个任务并在第三处会合，修正活动任务之间的交叉费用。 */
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
    double floor=heat*log(uniform01());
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
    double value=(start.c-cur.c)*price;
    for(int i=0;i<=n;i++)
        value+=loss[start.a[i]][start.a[i+1]]-loss[cur.a[i]][cur.a[i+1]];
    if(value<=floor){cur=start;return false;}
    return true;
}

/*
  联合迁移。原来的单切口跳跃兼作提名器，另用三序列 DP 分配整组任务的落点。
  修复初期仅保护远端逆序，候选弧允许立即拆开。
  接缝折价可能低估修复成本，保留原跳跃并按真实得分独立存档。
*/
namespace Crossing {
using Mask=bitset<N>;
Mask witnessed[N];
unsigned short attempts[N][N];
float ceiling,remain;

// 按传递约简后的度数识别具有长链结构的实例。
int family() {
    if(m*4<n || fixedCount*2>n)return 0;
    int simple=0,inner=0,height=0,d[N]={};
    for(int x:topo) {
        int a=0,b=0;
        d[x]=1;
        for(int y:in[x]) {
            d[x]=max(d[x],d[y]+1);
            a+=(after[y]&before[x]).none();
        }
        for(int y:out[x])b+=(after[x]&before[y]).none();
        simple+=a<=1 && b<=1 && a+b>0;
        inner+=a==1 && b==1;
        height=max(height,d[x]);
    }
    if(simple*3>=2*n && inner*6>=n)return 2;
    return (simple*5>=2*n && inner*10>=n && height>=5)
        || (height>=14 && m<=3*n && inner*12>=n);
}

// 每个任务记录曾在优质排列中位于它之前的全部任务。
void observe(const Route& t) {
    Mask prefix;
    for(int i=1;i<=n;i++) {
        int x=t.a[i];
        witnessed[x]|=prefix;
        prefix.set(x);
    }
}

// 片段保存内部交叉费用、可用起点范围及新接缝的预计修复代价。
struct Piece {
    ll fee;
    int u,v,x,y,len,l,h;
    float damage;
    int cuts;
};
inline Piece one(int x) {
    return {0,O[x],P[x],x,x,1,x?L[x]:-N,x?H[x]:N,0,0};
}
/** 旧弧的增量为零，新弧超过阈值的部分按预计修复比例计价。 */
inline float seam(int x,int y) {
    if(previous[x]==y)return 0;
    float w=original[x][y];
    return w-(1-remain)*max(0.f,w-ceiling)-original[x][previous[x]];
}
inline Piece combine(const Piece& a,const Piece& b) {
    if(!a.len)return b;
    if(!b.len)return a;
    int x=a.y,y=b.x;
    bool changed=previous[x]!=y;
    float w=seam(x,y);
    return {a.fee+b.fee+1LL*a.u*b.v,a.u+b.u,a.v+b.v,
        a.x,b.y,a.len+b.len,max(a.l,b.l-a.len),min(a.h,b.h-a.len),
        a.damage+b.damage+w,a.cuts+b.cuts+int(changed)};
}
struct Jump {
    Mask push,pull;
    int l=0,r=0,k=0,x=0,y=0;
    double merit=-1e100;
};

/** 扫描会合点，闭包确定两侧必须随行的任务。 */
void sweep(const Route& t,int l,int r,bool flip,bool fees,
           float novelty,Jump& winner,bool joint) {
    const int *a=t.a;
    int u=a[l],v=a[r],x=flip?v:u,y=flip?u:v;
    if(after[u][v] && (flip || (after[u]&before[v]).any()))return;
    Mask push=after[u],pull=before[v];
    // 随机携带相邻的优质短段，扩展时同步加入其依赖闭包。
    if(!pick(3)) {
        int span=min(r-l-1,1+pick(4));
        for(int i=l+1;i<=l+span;i++) {
            int z=a[i];
            if(pull[z])break;
            if(!fees && original[a[i-1]][z]>.48f && pick(3))break;
            push.set(z);push|=after[z];
        }
    }
    if(!pick(3)) {
        int span=min(r-l-1,1+pick(4));
        for(int i=r-1;i>=r-span;i--) {
            int z=a[i];
            if(push[z])break;
            if(!fees && original[z][a[i+1]]>.48f && pick(3))break;
            pull.set(z);pull|=before[z];
        }
    }
    static Piece stay[N],ride[N];
    int unseen[N];
    stay[l]=one(a[l-1]);ride[l]={};
    unseen[l]=flip && !witnessed[u][v];
    ll old=0;
    int sum=0;
    for(int i=l-1;i<=r+1;i++) {
        int z=a[i];
        old+=1LL*sum*P[z];sum+=O[z];
    }
    for(int i=l+1;i<r;i++) {
        int z=a[i];
        stay[i]=stay[i-1];ride[i]=ride[i-1];
        if(push[z])ride[i]=combine(ride[i],one(z));
        else stay[i]=combine(stay[i],one(z));
        unseen[i]=unseen[i-1]+int(push[z]?!witnessed[z][v]:!witnessed[u][z]);
    }
    Piece middle=combine(one(x),one(y));
    if(!joint)middle.damage=original[x][y]-original[x][previous[x]];
    Piece front{},tail=one(a[r+1]);
    int fresh=0;
    float offset=fees?0.f:.115f*gumbel()-.16f*min(6,int(attempts[x][y]));
    for(int k=r-1;k>=l;k--) {
        if(k<r-1) {
            int z=a[k+1];
            if(pull[z])front=combine(one(z),front);
            else tail=combine(one(z),tail);
            fresh+=pull[z]?!witnessed[u][z]:!witnessed[z][v];
        }
        int at=l-1+stay[k].len+front.len;
        if(at<middle.l || at>middle.h)continue;
        Piece left=combine(stay[k],front);
        if(l-1<left.l || l-1>left.h)continue;
        Piece right=combine(ride[k],tail);
        if(at+2<right.l || at+2>right.h)continue;
        Piece all=combine(combine(left,middle),right);
        ll dc=all.fee-old;
        double key;
        if(fees) {
            if(dc>=0)continue;
            key=-double(dc);
        } else {
            int count=fresh+unseen[k];
            float explore=novelty*count/(count+12.f);
            int carried=ride[k].len+front.len;
            key=offset+explore-all.damage-price*dc
                +.19f*min(2,carried)-.033f*max(0,all.cuts-6);
        }
        if(key>winner.merit)
            winner={push,pull,l,r,k,x,y,key};
    }
}

/**
 * 按后继闭包、前驱闭包、背景划分三条有序子序列。
 * 状态记录各序列已取长度与末尾来源，前缀产出由三个长度唯一确定。
 * 强制 x 早于 y，仍允许背景任务穿插。跨链依赖由各来源的最晚必需下标检查。
 */
bool weave(const Route& t,const Jump& w,Route& result,double end) {
    constexpr int Max=48000;
    constexpr double inf=1e90;
    static double dp[Max][3];
    static unsigned char from[Max][3];
    int l=max(1,w.l-6-pick(23)),r=min(n,w.r+6+pick(23));
    int color[N],idx[N],q[3][N],sum[3][N]={},req[N][3]={},len[3]={};
    for(int i=l;i<=r;i++) {
        int x=t.a[i];
        color[x]=(x==w.y || w.push[x])?1:(x==w.x || w.pull[x])?2:0;
    }
    // 随机保留迁移任务旁的优质短段，给远距离移动提供完整接缝。
    if(pick(4))for(int d:{1,-1}) {
        int i=d>0?l+1:r-1;
        for(;i>=l && i<=r;i+=d) {
            int x=t.a[i],y=t.a[i-d];
            if(color[x] || !color[y])continue;
            float cost=d>0?original[y][x]:original[x][y];
            if(cost<ceiling && pick(5)<2)color[x]=color[y];
        }
    }
    for(int c=0;c<3;c++)q[c][0]=t.a[l-1];
    for(int i=l;i<=r;i++) {
        int x=t.a[i],c=color[x],k=++len[c];
        idx[x]=k;q[c][k]=x;sum[c][k]=sum[c][k-1]+O[x];
        for(int y:in[x])if(t.pos[y]>=l)
            req[x][color[y]]=max(req[x][color[y]],idx[y]);
    }
    if(color[w.x]!=2 || color[w.y]!=1)return false;
    req[w.y][2]=max(req[w.y][2],idx[w.x]);
    int step[3]={(len[1]+1)*(len[2]+1),len[2]+1,1};
    int states=(len[0]+1)*step[0];
    if(states>Max)return false;
    remain+=.19f*uniform01();
    for(int u=1;u<states;u++) {
        if(!(u&2047) && seconds()>=end)return false;
        int a[3]={u/step[0],u%step[0]/step[1],u%step[1]};
        int pos=l-1+a[0]+a[1]+a[2];
        int total=sum[0][a[0]]+sum[1][a[1]]+sum[2][a[2]];
        for(int c=0;c<3;c++) {
            double& val=dp[u][c];
            val=inf;
            if(!a[c])continue;
            int x=q[c][a[c]],*need=req[x];
            if(pos<L[x] || pos>H[x] || need[0]>a[0] ||
               need[1]>a[1] || need[2]>a[2])continue;
            int p=u-step[c];
            for(int j=0;j<3;j++)if(dp[p][j]<inf) {
                int y=q[j][a[j]-(j==c)];
                double z=dp[p][j]+seam(y,x);
                if(z<val)val=z,from[u][c]=j;
            }
            if(val<inf)val+=price*(total-O[x])*P[x];
        }
    }
    int u=states-1,c=-1;
    double value=inf;
    for(int j=0;j<3;j++)if(dp[u][j]<inf) {
        double v=dp[u][j]+seam(q[j][len[j]],t.a[r+1]);
        if(v<value)value=v,c=j;
    }
    if(c<0)return false;
    for(int i=r;i>=l;i--) {
        result.a[i]=q[c][len[c]--];
        int j=from[u][c];u-=step[c];c=j;
    }
    return true;
}

/** 提名远端任务对。降费模式保留原来的精确费用比较。 */
int jump(Route& t,bool fees,double end,int* guard=nullptr) {
    float avg=0;
    for(int i=0;i<=n;i++) {
        int x=t.a[i];
        previous[x]=t.a[i+1];
        avg+=original[x][previous[x]];
    }
    ceiling=avg/(n+1)+.035f+.22f*uniform01();
    remain=.055f+.115f*uniform01();
    float novelty=.38f+1.02f*uniform01();
    int trials=fees?min(360,2*n):46+pick(36);
    Jump win;
    for(int z=0;z<trials;z++) {
        if(!(z&7) && seconds()>=end)return 0;
        int i=1+pick(n),j;
        if(fees || (guard?pick(5)<3:!pick(5))) {
            int width=pick(3)?min(n,12+pick(84)):n;
            j=max(1,i-1-pick(width));
            if(!pick(2)) {
                j=min(n,i+1+pick(width));swap(i,j);
            }
        } else {
            bool rev=pick(2);
            int x=t.a[i];
            const List& list=rev?backTo[x]:go[x];
            if(!list.size)continue;
            int rank=pick(min(list.size,pick(3)?12:K));
            int y=list.to[rank];
            if(!y)continue;
            j=t.pos[y];
            if(rev)swap(i,j);
            if(i<j && pick(3))continue;
        }
        if(abs(i-j)<3 || (guard && i<j))continue;
        sweep(t,min(i,j),max(i,j),i>j,fees,novelty,win,guard!=nullptr);
    }
    if(!win.l)return 0;
    Route next=t;
    int p=win.l;
    auto emit=[&](int l,int r,const Mask& group,bool take) {
        for(int i=l;i<=r;i++)
            if(group[t.a[i]]==take)next.a[p++]=t.a[i];
    };
    emit(win.l+1,win.k,win.push,false);
    emit(win.k+1,win.r-1,win.pull,true);
    next.a[p++]=win.x;next.a[p++]=win.y;
    emit(win.l+1,win.k,win.push,true);
    emit(win.k+1,win.r-1,win.pull,false);
    if(p!=win.r+1)return 0;
    bool joint=guard && weave(t,win,next,end);
    next.count();
    if((fees && next.c>=t.c) || !legal(next))return 0;
    if(joint && next.pos[win.x]<next.pos[win.y])*guard=win.y;
    if(!fees && attempts[win.x][win.y]<1000)++attempts[win.x][win.y];
    t=next;
    keep(t);
    return win.x;
}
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
int mark[N],shadow[N],where[N],tick;
/** 携带阻挡移动的依赖任务，沿途填充合法空位。 */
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

/** 对固定迁移任务求连续换位的最低费用路径。 */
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
    for(int run=0;run<4;run++){
        ll c=t.c;
        for(int i=1;i<=n;i++){
            if(i%8==0 && seconds()>=end)break; // 中途到期时同样复算并保留已得到的更低费用。
            if(run%2) path<-1>(i); else path<1>(n+1-i);
        }
        save();
        if(record>=0 || (run%2 && c==t.c))break;
    }
}


/** 四序列带宽受限合并，第四个计数由总长度确定。 */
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

/** 给两个解的位置包络窗染色，用活跃颜色集合求最低费用前缀。 */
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
    Move move{l-1,i-1,j-1,r};
    ll d=move.charge(t);
    if(d>0 && d>temp*table[rnd()&65535]) return;
    if(!move.ok(t))return;
    move.permute(t);
    t.c+=d;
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
            for(int r=0;r<512;r++){
                step(temp);
                // 首次命中预算立即退出内层循环，由 save 复算并保存。
                if(t.c<=B || ((r&127)==127 && seconds()>=end))break;
            }
            save();
            if(record>=0) return;
        }
        t=cheap;
        paths(end);
        if(record<0) rescueSlots(end);
        t=cheap;
        // 直接跨越多个依赖障碍，给后续降费搜索提供不同的可行次序。
        if(record<0 && m && seconds()<end) {
            for(int k=0;k<3 && record<0;k++)
                if(!Crossing::jump(t,true,end))break;
        }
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

/*
  稳定二分。左半分成保留组 M 和后移组 D，右半分成前移组 A 和保留组 W。
  新序 M A D W 允许每个迁移组包含多个分离的优质短段。
  左扫对所有前缀同时生成候选，右扫同理。结合时只有三个接缝和一项交叉费。
  按迁移数和最后一次选择分桶，防止连续块挤掉需要跨过多个障碍的计划。
*/
namespace Transfer {
using Mask=bitset<N>;
constexpr int D=12;
int width,succ[N];
float oldOut[N],oldIn[N],discount,refund,jitter;
double rate;
struct Grade {
	float net,peak;
	/** 每个旧端口分摊一半成本，完整连接后恰好结算一次。 */
	inline void link(int x,int y) {
		if(succ[x]==y)return;
		float w=original[x][y];
		net+=oldOut[x]+oldIn[y]-w;
		if(refund>0) {
			float excess=max(0.f,w-max(reserveOut[x],reserveIn[y]));
			net+=discount*excess;
			peak=max(peak,excess);
		}
	}
	inline float key()const{return net+refund*peak;}
};
struct Arm {
	Mask bag,ban;
	int u,v,first,last,stay,room;
	Grade g;
	float rank;
};
struct Row {
	Arm a[D+1][4];
	/** 两个桶分别保留以背景和迁移任务结尾的前两名。 */
	void clear() {
		for(int i=0;i<=width;i++)for(auto& s:a[i])s.rank=neg;
	}
	void init() {
		clear();
		a[0][0]={};
		a[0][0].room=n;
	}
	/** 仅在入围时复制闭包掩码，噪声只影响有限宽度的筛选。 */
	inline Arm* offer(int d,int type,const Arm& s,Grade g) {
		Arm* p=a[d]+2*type;
		float key=g.key()+jitter*gumbel();
		if(key<=p[1].rank)return nullptr;
		if(key>p[0].rank)p[1]=p[0];
		else ++p;
		*p=s;p->g=g;p->rank=key;
		return p;
	}
} prefix[N],suffix[2];

/** 保留当前任务需跨过全部已选任务，携带则合并其依赖闭包。 */
template<bool rev>
void extend(const Route& t,int i,const Row& src,Row& dst) {
	dst.clear();
	int x=t.a[i];
	for(int d=0;d<=width;d++)for(const Arm& s:src.a[d]) {
		if(s.rank==neg)continue;
		if((!d || s.room>0) && !s.ban[x] &&
		   (rev?i+d<=H[x]:i-d>=L[x])) {
			Grade g=s.g;
			if(rev)g.link(x,s.stay);else g.link(s.stay,x);
			ll dc=1LL*O[x]*s.v-1LL*P[x]*s.u;
			g.net-=float(rate*(rev?-dc:dc));
			if(Arm* p=dst.offer(d,0,s,g)) {
				p->stay=x;
				p->room-=bool(d);
			}
		}
		if(d==width)continue;
		Grade g=s.g;
		if(d) {
			if(rev)g.link(x,s.last);else g.link(s.last,x);
		}
		if(Arm* p=dst.offer(d+1,1,s,g)) {
			if(!d)p->first=x;
			p->last=x;
			p->u+=O[x];p->v+=P[x];
			p->room=min(s.room,rev?i-L[x]:H[x]-i);
			p->bag.set(x);
			p->ban|=rev?before[x]:after[x];
		}
	}
}
struct Plan {
	Mask push,pull;
	int l,h,r;
	/** 按新旧两侧的归属稳定输出，区间外排列不变。 */
	void put(const Route& t,Route& ans)const {
		int k=l;
		for(int side=0;side<2;side++)
			for(int i=l;i<=r;i++) {
				int x=t.a[i];
				if((i<=h?bool(push[x]):!pull[x])==side)ans.a[k++]=x;
			}
	}
};

/**
 * 探索选一项长距离联合迁移，暂时保护两组最远端的逆序。
 * 精修按真实线性增量做区间 DP，两个入选区间之间至少保留一个任务，
 * 因此接缝独立，跨区间总产出和单价不变，费用增量可直接相加。
 */
int scan(Route& t,bool kick,int& guard,double end) {
	static Plan plan[N];
	float dp[N]={};
	Plan win{};
	float high=neg;
	width=kick?8+pick(5):5+pick(6);
	rate=price*(kick?.78+.89*uniform01():1.);
	discount=kick?.08f+.22f*uniform01():0;
	refund=kick?.92f-discount:0;
	jitter=kick?.055f+.09f*uniform01():.015f+.055f*uniform01();
	for(int i=0;i<=n;i++) {
		int x=t.a[i],y=t.a[i+1];
		succ[x]=y;
		oldOut[x]=oldIn[y]=.5f*original[x][y];
	}
	prefix[0].init();
	for(int i=1;i<=n;i++) {
		if(!(i&31) && seconds()>=end)return 0;
		extend<false>(t,i,prefix[i-1],prefix[i]);
	}
	suffix[n&1].init();
	int stride=n<80?1:2+pick(4),offset=pick(stride);
	for(int h=n;h>=0;h--) {
		if(!(h&7) && seconds()>=end)return 0;
		Row& right=suffix[h&1];
		if(h<n)extend<true>(t,h+1,suffix[(h+1)&1],right);
		bool both=h%stride==offset;
		for(int d=kick?1:0;d<=width;d++) {
			if(kick && !both)break;
			for(const Arm& a:prefix[h].a[d]) {
				if(a.rank==neg)continue;
				int l=d?t.pos[a.first]:h+1;
				int limit=min(a.room,d && !both?0:width);
				for(int e=(!d || kick);e<=limit;e++)for(const Arm& b:right.a[e]) {
					if(b.rank==neg || b.room<d)continue;
					if(!d && b.stay!=t.a[h+1])continue;
					if(!e && a.stay!=t.a[h])continue;
					int r=e?t.pos[b.first]:h;
					if(kick && (r-l<min(10,n/5) || r-l+1<=d+e))continue;
					if(d && e && m && (a.ban&b.bag).any())continue;
					Grade g{a.g.net+b.g.net,max(a.g.peak,b.g.peak)};
					g.net-=float(rate*(1LL*b.u*a.v-1LL*b.v*a.u));
					if(e)g.link(a.stay,b.last);
					if(d)g.link(a.last,b.stay);
					g.link(e?b.first:a.stay,d?a.first:b.stay);
					if(kick) {
						int x=t.a[r],y=t.a[l];
						float span=r-l;
						float z=g.key()+.54f*span/(span+22)
							+.07f*min(4,d+e-2)+.069f*gumbel()
							-.17f*min(7,int(Crossing::attempts[x][y]));
						if(!Crossing::witnessed[y][x])z+=.16f;
						if(z>high)high=z,win={a.bag,b.bag,l,h,r};
					} else if(g.net>.00001f && g.net+dp[r+2]>dp[l]) {
						dp[l]=g.net+dp[r+2];
						plan[l]={a.bag,b.bag,l,h,r};
					}
				}
			}
		}
		if(h)dp[h]=max(dp[h],dp[h+1]);
	}
	Route ans=t;
	if(kick) {
		if(!win.l)return 0;
		win.put(t,ans);
	} else {
		if(dp[1]<=0)return 0;
		for(int i=1;i<=n;) {
			if(dp[i]<=dp[i+1]){++i;continue;}
			plan[i].put(t,ans);
			i=plan[i].r+2;
		}
	}
	ans.count();
	if(!legal(ans))return 0;
	keep(ans);
	if(!kick) {
		if((ans.c<=B && (t.c>B || ans.value()>t.value())) ||
		   (t.c>B && ans.c<t.c))t=ans;
		return 0;
	}
	int x=t.a[win.r],y=t.a[win.l];
	if(ans.pos[x]>=ans.pos[y])return 0;
	if(Crossing::attempts[x][y]<1000)++Crossing::attempts[x][y];
	guard=y;t=ans;
	return x;
}
}

/** 多尺度退火和断口续步。联合迁移的临时依赖会在修复中段解除。 */
void solve(double end) {
    cur=best;
    market(cur);
    mult=1;
    int family=Crossing::family();
    double begin=seconds(),update=begin;
    int tries=0,ok=0,epoch=0;
    float bias=0;
    double planning=0;
    // 按实测耗时限制双向规划的占比，短预算同样保留深层续步时间。
    auto scan=[&](bool kick,int& guard) {
        double now=seconds();
        if(n<18 || now+.004>=end || planning>(kick?.142:.083)*(now-begin))
            return 0;
        price=mult*slope;
        int x=Transfer::scan(cur,kick,guard,end);
        planning+=seconds()-now;
        return x;
    };
    while(seconds()<end) {
        double f=(seconds()-begin)/(end-begin);
        hot=f<.225;
        bool probe=family==2 && f>.32 && f<=.64 && epoch%12==11;
        bool packets=n>=24 && f>.30 && !probe &&
            (f>.64?!pick(family?4:3):epoch%11==5);
        bool burst=f>.64 || probe || packets;
        if(burst || (f>.21 && epoch%12==0)) cur=best;
        if((family || wide) && f>.29)Crossing::observe(best);
        if(seconds()-update>.16 && end-seconds()>.05) {
            market(cur); update=seconds();
        }
        ++epoch;
        int rounds=hot?256:burst?320+pick(320):max(256,n*2);
        int root=pick(n+1),changed[N],nd=0;
        int width=15+pick(64);
        float strength=.04f,amplitude=.10f+uniform01()*.16f;
        float goal=min(.35f*n,float(16+pick(44)));
        for(int i=0;i<=n;i++) {
            int x=cur.a[i];
            previous[x]=cur.a[i+1];
        }
        int bond=0,partner=0,guard=0;
        unsigned char visits[N];
        if(packets)bond=scan(true,guard);
        bool joint=!bond && burst && n>=24 &&
            (family==2?!pick(3):family?!pick(4):wide && !pick(6));
        if(bond || joint || (family && burst && (probe || pick(10)<(family==2?7:3)))) {
            price=mult*slope;
            if(!bond)bond=Crossing::jump(cur,false,end,joint?&guard:nullptr);
            if(bond) {
                root=cur.pos[bond];
                if(guard) {
                    // 仅暂时限制任务对的相对次序，允许两端各自寻找优质邻居。
                    out[bond].push_back(guard);
                    in[guard].push_back(bond);
                } else partner=cur.a[root+1];
                rounds=124+pick(164);
                goal=min(.33f*n,float(12+pick(23)));
                memset(visits,0,n+1);
            }
        }
        auto release=[&]() {
            if(guard) {
                out[bond].pop_back();
                in[guard].pop_back();
                guard=0;
            }
        };
        for(int z=0;z<rounds;z++) {
            float phase=float(z)/rounds;
            if(!(z&7)) {
                if(seconds()>end) {release();return;}
                if(guard && phase>=.46f)release();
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
                    float rent=burst?(phase<.54?clamp(strength+.21f*e,-.25f,.75f):0)
                                    :amplitude*max(0.f,1.f-1.58f*phase);
                    if(bond) {
                        rent=phase<.43f?clamp(.11f+.12f*e,-.045f,.22f):0.f;
                        if(partner)loss[bond][partner]=original[bond][partner]
                            -clamp(4.4f*(.64f-phase),0.f,1.85f);
                    }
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
            if(bond && z<32 && nd) {
                // 每个破损位置都获得一次修复机会，避免反复卡在同一条弱弧。
                float high=neg;
                for(int i=0;i<nd;i++) {
                    int x=changed[i],p=cur.pos[x],y=cur.a[p+1];
                    if(previous[x]==y)continue;
                    float w=loss[x][y]-.52f*visits[x]+.115f*gumbel();
                    if(w>high)high=w,h=p;
                }
                ++visits[cur.a[h]];
            }
            if(hot) heat=.42*exp(-12*f+bias);
            else if(bond) heat=z<18?.042f:.117f*expf(-5.6f*max(0.f,phase-.39f));
            else heat=burst?.18f*expf(-5.2f*max(0.f,phase-.53f)):.255f*expf(-4.5f*(f-.225f));
            int k=pick(10);
            radius=hot?10+pick(9):k<5?8:k<9?12:20;
            thin=k==8 && !pinned?1+pick(3):0;
            // 依赖稠密时，长旋转容易跨过后继。多数树留给局部的深层续步。
            farStep=m*3>=n ? k<(wide?2:1) : k<8;
            band=pinned?(k<5?13:0):k==9?14:0;
            credit=.876f+.14f*uniform01();
            int depth=hot?(k<3?5:1):burst?8+int(phase*15):9+int(f*14);
            if(bond && z<24) {
                farStep=k<5;
                radius=k<7?10:16;
                depth=11;
                if(k==7)band=18;
            }
            bool did=(!hot && (!bond || z>=20) && !pick(9))?joinPair(h):tree(h,depth);
            if(hot) {
                ok+=did;
                if(++tries==256) {
                    float rate=.69*exp(-10*f)+.025;
                    bias=clamp(bias+.31f*(rate-ok/256.f),-1.f,.65f);
                    tries=ok=0;
                }
            }
        }
        release();
        if(partner)loss[bond][partner]=original[bond][partner];
        for(int i=0;i<=n;i++) loss[i][previous[i]]=original[i][previous[i]];
        if((family || wide) && f>.29 && cur.c<=B && cur.value()>=record*.991)
            Crossing::observe(cur);
        // 撤销全部临时约束和租金后，联合优化相互独立的远距换位。
        if(f>.085 && (!hot || !(epoch&3))) {
            if(f>.64 && cur.c<=B && cur.value()<record*.995)cur=best;
            scan(false,guard);
        }
    }
}

// 计时从全局时钟初始化开始，输入、构造、降费和评分共享预算。
int run() {
    input();
    if(n<=10) {
        construct(false,1);
        if(record<0)rescueSlots(deadline);
        exact(1,c0,0,{});
    }
    else {
        pathPricing(true); pathPricing(false);
        int freedom=0;
        for(int i=1;i<=n;i++) {
            freedom+=H[i]-L[i];
            pinned|=L[i]==H[i] && L[i]!=1 && H[i]!=n;
        }
        wide=freedom>.43*n*n;
        for(int i=0;i<8;i++) for(int r=0;r<2;r++) construct(r,i);
        if(fixedCount<n && cheap.c!=LLONG_MAX) {
            double end=deadline;
            if(record<0) rescueSlots(n-fixedCount<=20?end:min(end,seconds()+.10));
            if(record<0) cheapSearch(end);
            if(record>=0 && seconds()+.03<end) solve(end);
        }
    }
    Route& ans=record<0 || !legal(best)?cheap:best;
    for(int i=1;i<=n;i++) printf("%d%c",ans.a[i],i==n?'\n':' ');
    return 0;
}
}
int main() {
    return routing::run();
}