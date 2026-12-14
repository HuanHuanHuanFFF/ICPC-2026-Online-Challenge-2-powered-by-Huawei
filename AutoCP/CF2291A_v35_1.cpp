#pragma GCC optimize("O3,unroll-loops")
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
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
    if(c>B) return;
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
bool wide, pinned, repair;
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
    if(repair) scale=1e30,slope=1/max(1.,mean);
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
        loss[i][j]=original[i][j]=repair?0:row[i]+col[j]-(S[i][j]-.000002*quality*R[i][j])/scale;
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
    struct Side { float prev,to,from; int u,v; };
    Side side[N];
    unsigned char ready[N];
    int count=0;
    float base,threshold=neg;
    unsigned mask;
    inline float old(int i) {return loss[t.a[i]][t.a[i+1]];}
    inline Side& use(int i) {
        if(!ready[i]) {
            ready[i]=1;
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
    inline void triangle(int i,int j) {
        Side &u=use(i),&v=use(j);
        float x=u.to,y=loss[t.a[i]][t.a[j+1]],z=v.from;
        ll dc=1LL*v.u*u.v-1LL*v.v*u.u;
        float gain=base+u.prev+v.prev-x-y-z-float(dc*price);
        float close=gain+(hot?heat*gumbel():0);
        float worst=max({0.f,x,y,z});
        float key=gain+credit*worst+(.033f+.58f*heat)*gumbel();
        if(close<=answer.key && (key<=threshold || active+1==cap)) return;
        int a=t.a[h],b=t.a[i],c=t.a[j];
        bool undo=(removed[a][t.a[i+1]] | removed[b][t.a[j+1]] | removed[c][t.a[h+1]]) & mask;
        if(undo && (gain<=.00001f || close<=answer.key)) return;
        Move m=h<i ? (i<j?Move{h,i,i,j}:Move{j,h,h,i}) : Move{i,j,j,h};
        if(!checked && !m.ok(t)) return;
        if(close>answer.key) winner=active,answer={m,close,gain,0};
        if(!undo && key>threshold && active+1<cap)
            store(m,key,gain,x==worst?a:y==worst?b:c);
    }
    void bridge(int a,int c,int len) {
        int b=a+len,d=c+len;
        if(a<0 || d>n || b>=c) return;
        int x=t.a[a], y=t.a[b], u=t.a[c], v=t.a[d];
        float w[4]={loss[x][t.a[c+1]],loss[y][t.a[d+1]],loss[u][t.a[a+1]],loss[v][t.a[b+1]]};
        int z=max_element(w,w+4)-w;
        Move m{a,b,c,d};
        float gain=state.gain+old(a)+old(b)+old(c)+old(d)-w[0]-w[1]-w[2]-w[3]-float(m.charge(t)*price);
        float close=gain+(hot?heat*gumbel():0);
        float key=gain+credit*max(0.f,w[z])+(.033f+.58f*heat)*gumbel();
        if(close<=answer.key && (key<=threshold || active+1==cap)) return;
        bool undo=false;
        m.arcs([&](int i,int j){undo|=bool(removed[t.a[i]][t.a[j+1]]&mask);});
        if((undo && (gain<=.00001f || close<=answer.key)) || !m.ok(t)) return;
        if(close>answer.key) winner=active,answer={m,close,gain,0};
        if(!undo && key>threshold && active+1<cap) {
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
            for(int r=1;r<=range;r++) {
                int j=center?h+r:rev?h-q-r+1:h+q+r;
                int y=t.a[j];
                if((rev?H[y]-j:j-L[y])<q || blocked[y]==stamp) break;
                if(center) triangle<true>(h+r,h-q);
                else if(rev) triangle<true>(h-q-r,h-q);
                else triangle<true>(h+q,h+q+r);
            }
            if(q>=radius && thin==0) break;
        }
    }
    inline int cut(int y) const {return y ? t.pos[y]-1:n;}
    inline void extra(int i,int j) {
        if(i<0 || j<0 || i>n || j>n || i==h || j==h || i==j) return;
        if((h<i)+(i<j)+(j<h)!=2) return;
        if(abs(i-h)<=radius && abs(j-h)<=radius) return;
        triangle<false>(i,j);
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
        memset(ready,0,n+1);
        mask=lineage[active];
        base=state.gain+old(h);
        local<false,false>(); local<true,false>(); local<false,true>();
        if(farStep) remote();
        if(band) {
            int size=pinned?3:2;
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
bool tree(int h,int depth,float balance=0) {
    cap=depth;
    node[0].t=cur;
    node[0].root=cur.a[h];
    node[0].gain=balance;
    answer.key=neg;
    target=heat*(hot?gumbel():logf(uniform01()));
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


// 指定 x 紧邻 y，把两者所在区间中的其余任务稳定地分成 A、B，形成 A x y B。
// 所有必须在目标边之前的祖先都要进入 A，进入 B 的点不能再有后代进入 A。
namespace splitArc {
constexpr int width=7;
struct Label {
    bitset<N> right;
    int a,b,count,lo,hi,u,v;
    double score;
};
struct Trial {
    int parent,lo,hi;
    bool b;
    double score;
    float key;
};
struct Stats {
    int calls,got,closed,undo,up,large,count,forced;
    double add,secondsSpent;
} stat;
int side[N],seq[N],fu[N],fv[N],must[N],later[N];
Label head[2][width];

bool partition(const Route& t,Route& v,int x,int y,int l,int r,int& changes) {
    int low=max({l,L[x],L[y]-1}), high=min({r-1,H[x],H[y]-1});
    if(low>high || before[x][y] || (after[x]&before[y]).any()) return false;
    int m=0;
    for(int i=l;i<=r;i++) if(t.a[i]!=x && t.a[i]!=y) seq[m++]=t.a[i];
    if(!m) return false;
    fu[m]=fv[m]=must[m]=later[m]=0;
    for(int i=m-1;i>=0;--i) {
        int z=seq[i];
        bool a=before[x][z] || before[y][z] || H[z]<=low+1;
        bool b=after[x][z] || after[y][z] || L[z]>=high;
        if(a && b) return false;
        side[i]=a?-1:b?1:0;
        must[i]=must[i+1]+a; later[i]=later[i+1]+b;
        fu[i]=fu[i+1]+(a?O[z]:0); fv[i]=fv[i+1]+(a?P[z]:0);
    }
    low=max(low,l+must[0]); high=min(high,r-1-later[0]);
    if(low>high) return false;
    head[0][0]={{},t.a[l-1],y,0,low,high,O[x]+O[y],P[x]+P[y],0};
    int k=1,style=pick(4);
    float shake=.008f+pick(3)*.022f;
    int stop=t.a[r+1];
    for(int i=0;i<m;i++) {
        Label *cur=head[i&1],*next=head[1-(i&1)];
        Trial pool[width*2]; int c=0;
        int z=seq[i];
        auto append=[&](int j,int a,int b,bool right,int count,int lo,int hi,int u,int w,double score) {
            lo=max(lo,l+count+must[i+1]);
            hi=min(hi,r-1-(i+1-count)-later[i+1]);
            if(lo>hi) return;
            // 已分到右侧的任务与后面强制进 A 的任务必定逆序，提前计入束的估价。
            double key=score-price*(1LL*fu[i+1]*w-1LL*fv[i+1]*u);
            if(i+1==m) key-=double(loss[a][x])+loss[b][stop];
            else {
                key-=.28f*(min(.66f,loss[a][x])+min(.66f,loss[b][stop]));
                key+=shake*gumbel();
                if(style==0) key-=.003*abs((lo+hi)/2-t.pos[x]);
                if(style==1) key-=.003*abs((lo+hi)/2-t.pos[y]);
            }
            pool[c++]={j,lo,hi,right,score,float(key)};
        };
        for(int j=0;j<k;j++) {
            auto& h=cur[j];
            int pos=l+h.count;
            if(side[i]<=0 && L[z]<=pos && pos<=H[z] && (in[z].empty() || (h.right&before[z]).none())) {
                // 基线是 x y 然后接所有已读任务。z 改放在 A 的末尾时越过 x,y 和全部 B。
                ll dc=1LL*O[z]*h.v-1LL*P[z]*h.u;
                append(j,z,h.b,false,h.count+1,h.lo,h.hi,h.u,h.v,h.score-loss[h.a][z]-dc*price);
            }
            if(side[i]>=0) {
                int d=i-h.count+2;
                append(j,h.a,z,true,h.count,max(h.lo,L[z]-d),min(h.hi,H[z]-d),
                       h.u+O[z],h.v+P[z],h.score-loss[h.b][z]);
            }
        }
        if(!c) return false;
        k=i+1==m?1:min(width,c);
        if(k<c) nth_element(pool,pool+k,pool+c,[](auto& a,auto& b){return a.key>b.key;});
        for(int j=0;j<k;j++) {
            auto& p=pool[j]; auto& h=next[j];
            h=cur[p.parent]; h.lo=p.lo; h.hi=p.hi; h.score=p.score;
            if(p.b) h.b=z,h.u+=O[z],h.v+=P[z],h.right.set(z);
            else h.a=z,++h.count;
        }
    }
    auto& answer=head[m&1][0];
    v=t;
    int a=l,b=l+answer.count+2;
    changes=0;
    for(int i=0;i<m;i++) {
        int z=seq[i];
        bool side=answer.right[z];
        v.a[side?b++:a++]=z;
        changes+=side!=(t.pos[z]>min(t.pos[x],t.pos[y]));
    }
    v.a[a++]=x; v.a[a]=y;
    v.count();
#ifdef CHECK
    assert(legal(v));
#endif
    return true;
}

bool propose(int h,int depth) {
    int x=0,y=0;
    for(int j=0;j<3;j++) {
        bool rev=h==0 || (h<n && pick(2));
        List& p=rev?backTo[cur.a[h+1]]:go[cur.a[h]];
        if(p.size<2) return false;
        int z=p.to[pick(min(12,p.size))];
        x=rev?z:cur.a[h]; y=rev?cur.a[h+1]:z;
        if(x && y && cur.pos[x]+1!=cur.pos[y]) break;
        if(j==2) return false;
    }
    ++stat.calls;
    int i=cur.pos[x],j=cur.pos[y],span=abs(i-j);
    if(span>134 && pick(6)) return false;
    int extra=pick(3)?6:1;
    int l=max(1,min(i,j)-pick(extra)),r=min(n,max(i,j)+pick(extra));
    Route v;
    int travel=0;
    if(!partition(cur,v,x,y,l,r,travel)) return false;
    ++stat.got;
    double gain=price*(cur.c-v.c);
    int root=l-1,changes=0; float high=neg;
    for(int a=l-1;a<=r;a++) {
        gain+=loss[cur.a[a]][cur.a[a+1]]-loss[v.a[a]][v.a[a+1]];
        int u=v.a[a],w=v.a[a+1];
        if(cur.a[cur.pos[u]+1]!=w) {
            ++changes;
            if(loss[u][w]>high) high=loss[u][w],root=a;
        }
    }
    if(gain<-.85-.95*max(0.f,high)-5*heat) return false;
    double old=record;
    Route tmp=cur;
    cur=v;
    keep(cur);
    if(gain<heat*logf(uniform01()) && !tree(root,depth,float(gain))) {
        cur=tmp;
        return false;
    }
    ++stat.closed;
    if(cur.g==tmp.g && cur.c==tmp.c && cur.e==tmp.e) ++stat.undo;
    else {
        stat.large+=changes>=6;
        stat.count+=travel;
        stat.forced+=must[0]+later[0]>1;
    }
    if(record>old) {
        ++stat.up;
        stat.add+=(record-old)*100/max(1,Q+100000*(n-1));
    }
    return true;
}
void print() {
    fprintf(stderr,"trials=%d got=%d closed=%d undo=%d big=%d crossed=%d forced=%d wins=%d add=%.6f",
            stat.calls,stat.got,stat.closed,stat.undo,stat.large,stat.count,stat.forced,stat.up,stat.add);
}
}


void solve(double end,bool rescue) {
    repair=rescue;
    cur=repair?cheap:best;
    market(cur);
    mult=1;
    double begin=seconds(),update=begin;
    int tries=0,ok=0,epoch=0;
    float bias=0;
    while(seconds()<end) {
        double f=(seconds()-begin)/(end-begin);
        hot=repair || f<.225;
        bool burst=!repair && f>.64;
        if(burst || (f>.21 && epoch%12==0 && !repair)) cur=best;
        if(!repair && seconds()-update>.16 && end-seconds()>.05) {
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
            previous[x]=cur.a[i+1]; oldPos[x]=i;
        }
        for(int z=0;z<rounds;z++) {
            float phase=float(z)/rounds;
            if(!(z&7)) {
                if(seconds()>end || (repair && record>=0)) return;
                nd=0;
                if(!repair) {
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
            if(hot) heat=repair?.72*exp(-5*f):.42*exp(-12*f+bias);
            else heat=burst?.18f*expf(-5.2f*max(0.f,phase-.53f)):.255f*expf(-4.5f*(f-.225f));
            int k=pick(10);
            radius=hot?10+pick(9):k<5?8:k<9?12:20;
            thin=k==8 && !pinned?1+pick(3):0;
            farStep=wide?k<8:k<2;
            band=pinned?(k<8?20:0):k==9?14:0;
            credit=.876f+.14f*uniform01();
            int depth=hot?(k<3 && !repair?5:1):burst?8+int(phase*15):9+int(f*14);
            bool did=false;
            if(!repair && pick(hot?12:7)==0)
                did=splitArc::propose(h,max(5,depth));
            if(!did) did=tree(h,depth);
            if(hot && !repair) {
                ok+=did;
                if(++tries==256) {
                    float rate=.69*exp(-10*f)+.025;
                    bias=clamp(bias+.31f*(rate-ok/256.f),-1.f,.65f);
                    tries=ok=0;
                }
            }
        }
        for(int i=0;i<=n;i++) loss[i][previous[i]]=original[i][previous[i]];
    }
}
#ifndef TIME_LIMIT
constexpr double TIME_LIMIT=4.48;
#endif
int main() {
    input();
    if(n<=10) exact(1,c0,0,{});
    else {
        pathPricing(true); pathPricing(false);
        int freedom=0;
        for(int i=1;i<=n;i++) {
            freedom+=H[i]-L[i];
            pinned|=L[i]==H[i] && L[i]!=1 && H[i]!=n;
        }
        wide=freedom>.43*n*n;
        for(int i=0;i<8;i++) for(int r=0;r<2;r++) construct(r,i);
        if(record<0 && n<=20) minimumDP();
        if(fixedCount<n && cheap.c!=LLONG_MAX) {
            double end=min(TIME_LIMIT,.55+.046*n);
            if(record<0) rescueSlots(min(end,seconds()+.10));
            if(record<0) solve(end,true);
            if(record>=0 && seconds()+.03<end) solve(end,false);
        }
    }
#ifdef TRACE
    splitArc::print();
#endif
    Route& ans=record<0 || !legal(best)?cheap:best;
    for(int i=1;i<=n;i++) printf("%d%c",ans.a[i],i==n?'\n':' ');
}
