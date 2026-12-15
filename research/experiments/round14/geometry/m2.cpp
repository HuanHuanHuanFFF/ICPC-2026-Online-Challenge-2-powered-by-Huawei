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
    // 按端口选择接头，用动态的删弧价格和移动距离修正提名。
    inline int cut(int y) const {return y ? t.pos[y]-1:n;}
    template<bool rev>
    int arm(int *b,int k) {
        List& p=rev?backTo[t.a[h+1]]:go[t.a[h]];
        float score[12];
        int z=0;
        float weight=(wide?.0034f:.0061f)*(.6f+uniform01());
        for(int j=0;j<p.size;j++) {
            int x=p.to[j],i=rev?t.pos[x]:cut(x);
            if(i==h) continue;
            Side &a=use(i);
            float d=(rev?a.from:a.to)-a.prev*.79f+weight*abs(i-h)+.0037f*j;
            if(z>=k && score[k-1]<=d) continue;
            int r=min(z,k-1);
            while(r && score[r-1]>d) score[r]=score[r-1], b[r]=b[r-1], --r;
            score[r]=d; b[r]=i; z+=z<k;
        }
        return z;
    }
    void enumerate() {
        for(Arc& a:state.next) a.key=neg;
        memset(ready,0,n+1);
        mask=lineage[active];
        base=state.gain+old(h);
        if(repair || !wide && pinned) {
            local<false,false>(); local<true,false>(); local<false,true>();
            if(band) {
                for(int i=max(0,h-band);i<=min(n,h+band);i++) {
                    int a=min(h,i),c=max(h,i);
                    for(int len=1;len<=3;len++) bridge(a,c,len),bridge(a-len,c-len,len);
                }
            }
            return;
        }
        // 对于中间暂缺一弧的定向三切，按保留的两个端口分为三类。
        // h→i,j→h 属第一类，另两类把 i→j 作为下一步探路的入口。
        static unsigned used[N][N],stamp;
        ++stamp;
        auto add=[&](int i,int j) {
            if(i==h || i<0 || i>n || j<0 || j>n || j==h || i==j) return;
            if((h<i)+(i<j)+(j<h)!=2 || used[i][j]==stamp) return;
            used[i][j]=stamp; triangle<false>(i,j);
        };
        int r=hot?6:active?4:6;
        r+=pick(3);
        int u[12],v[12],a=arm<false>(u,r),b=arm<true>(v,r);
        for(int i=0;i<a;i++) {
            int p=u[i];
            for(int j=0;j<b;j++) add(p,v[j]);
            List &s=go[t.a[p]];
            for(int k=0;k<min(r,s.size);k++) add(p,cut(s.to[k]));
            for(int d=1;d<=4;d++) add(p,p+d),add(p,h-d);
        }
        for(int j=0;j<b;j++) {
            int q=v[j];
            List& s=backTo[t.a[q+1]];
            for(int k=0;k<min(r,s.size);k++) add(t.pos[s.to[k]],q);
            for(int d=1;d<=4;d++) add(q-d,q),add(h+d,q);
        }
        // 三个端口都在邻近单元内时，直接扫描可覆盖低排名组合。
        int lim=hot?6:active?2:5;
        if(!wide) lim+=2;
        for(int i=1;i<=lim;i++) for(int j=1;j<=lim;j++) {
            add(h+i,h+i+j); add(h-j-i,h-i); add(h+j,h-i);
        }
    }
};
bool tree(int h,int depth) {
    cap=depth;
    node[0].t=cur;
    node[0].root=cur.a[h];
    node[0].gain=0;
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

namespace Fluid {
struct State {
    double g,r,c,s;
    State operator+(State b) const {return {g+b.g,r+b.r,c+b.c,s+b.s};}
    State operator-(State b) const {return {g-b.g,r-b.r,c-b.c,s-b.s};}
    State operator*(double f) const {return {g*f,r*f,c*f,s*f};}
};
struct Cell { double x,g,r; } table[N][N];
int k,l,task[N],lo[N],hi[N],id[N],to[N],extra[N],proposal[N];
double dO[N],dP[N],U[N],V[N],cost[N][N],D;
Route basis;
State data;
struct Stats {
    int calls=0,lap=0,away=0,except=0,distinct=0,lines=0,inner=0,wins=0,pushed=0;
    double minLoss=1e100,displaced=0,frac=0,lossSum=0;
} curves[6];
Stats *stat;
double amount;
// 只在固定的任务集合、槽位区间内做方阵指派，区间外保持不动。
int extent,beginSlot[N],endSlot[N],width,owner[N],lengthSum[N],priceSum[N],tail[N];
void bounds() {
    for(int i=1;i<=k;i++) {
        lo[i]=1;hi[i]=k;
        if(width) for(int j=beginSlot[i];j<=endSlot[i];j++) {
            int u=basis.a[j];
            lo[i]=max(lo[i],i-(j-L[u])/width);
            hi[i]=min(hi[i],i+(H[u]-j)/width);
        }
    }
}
// 全开窗时切掉较弱的接缝，段内费用和奖励成为常量。
// 有窗口时只交换等长段，逐点的允许位移交集给出整段支持域。
void choose(const Route& t,int first,int size) {
    basis=t;l=first;D=max(1,t.g);
    width=openWindows==n?0:1+pick(3);
    extent=width?size-size%width:size;
    bool split[N]={};
    if(width) {
        for(int i=l+width-1;i<l+extent;i+=width) split[i]=true;
    } else {
        pair<float,int> q[N];
        int z=0;float tau=.065f+.47f*uniform01();
        for(int i=l;i<l+extent-1;i++) {
            float price=loss[t.a[i]][t.a[i+1]]+tau*gumbel();
            q[z++]={-price,i};
        }
        int want=min(z,10+pick(min(60,max(1,z-10))));
        nth_element(q,q+want,q+z);
        for(int j=0;j<want;j++) split[q[j].second]=true;
        split[l+extent-1]=true;
    }
    k=0;
    for(int i=l,at=l;i<l+extent;i++) {
        owner[t.a[i]]=k+1;
        if(!split[i]) continue;
        ++k;beginSlot[k]=at;endSlot[k]=i;
        task[k]=t.a[at];tail[k]=t.a[i];
        lengthSum[k]=t.u[i]-t.u[at-1];
        priceSum[k]=t.v[i]-t.v[at-1];
        id[k]=k;at=i+1;
    }
    tail[0]=t.a[l-1];task[k+1]=t.a[l+extent];
    bounds();
}
Route materialize(int *p) {
    Route t=basis;
    int z=l;
    for(int i=1;i<=k;i++) for(int j=beginSlot[p[i]];j<=endSlot[p[i]];j++) t.a[z++]=basis.a[j];
    t.count();
    return t;
}
State endPoint(const Route &t) {return {double(t.g),double(t.e),double(t.c),double(k)};}
// 维护每一行的形心和相邻两行的线性边收益。端点外侧不参与指派。
void mix(int *p,double a) {
    double b=1-a;
    for(int s=1;s<=k;s++) {
        int x=p[s];
        dO[s]=b*dO[s]+a*lengthSum[x]; dP[s]=b*dP[s]+a*priceSum[x];
        int prev=s==1?tail[0]:tail[p[s-1]],next=s==k?task[k+1]:task[p[s+1]];
        for(int i=1;i<=k;i++) {
            int y=task[i];
            Cell& h=table[s][i];
            h.x*=b;
            h.g=b*h.g+a*(S[prev][y]+S[tail[i]][next]);
            h.r=b*h.r+a*(R[prev][y]+R[tail[i]][next]);
        }
        table[s][p[s]].x+=a;
    }
}
void start(int *p,const Route& t) {
    data=endPoint(t);mix(p,1);
}
void gradient(double penalty) {
    double u=0,v=0,g=D/max(data.g,1.),r=-.000002*D,c=-D/B;
    for(int s=1;s<=k;s++) {
        U[s]=u+dO[s]*.5;V[s]=v+dP[s]*.5;
        u+=dO[s];v+=dP[s];
        for(int i=1;i<=k;i++) {
            const Cell &h=table[s][i]; int y=task[i];
            // 与完整费用导数只差每个任务固定的列常量。
            cost[s][i]=-(g*h.g+r*h.r+c*(U[s]*priceSum[i]-V[s]*lengthSum[i])-2*penalty*h.x);
        }
    }
}
// 最短增广路求使线性目标最优的排列，保留支持域内所有位置。
bool assign(int *p) {
    stat->lap++;
    constexpr double inf=1e90;
    double u[N]={},v[N]={},dist[N];
    int match[N]={},back[N];
    bool used[N];
    for(int i=1;i<=k;i++) v[i]=inf;
    for(int s=1;s<=k;s++)
        for(int i=1;i<=k;i++) if(s>=lo[i] && s<=hi[i]) v[i]=min(v[i],cost[s][i]);
    for(int i=1;i<=k;i++) if(v[i]==inf) return false;
    for(int s=1;s<=k;s++) {
        fill(used,used+k+1,false);
        fill(dist,dist+k+1,inf);
        int j=0;match[0]=s;
        do {
            used[j]=true;
            int t=match[j],best=0;double d=inf;
            for(int i=1;i<=k;i++) if(!used[i]) {
                if(lo[i]<=t && t<=hi[i]) {
                    double z=cost[t][i]-u[t]-v[i];
                    if(z<dist[i]) dist[i]=z,back[i]=j;
                }
                if(dist[i]<d || (dist[i]==d && d<inf && !match[i])) d=dist[i],best=i;
            }
            if(!best) return false;
            for(int i=0;i<=k;i++)
                if(used[i]) u[match[i]]+=d,v[i]-=d;
                else if(dist[i]<inf/2) dist[i]-=d;
            j=best;
        } while(match[j]);
        do {
            int r=back[j];match[j]=match[r];j=r;
        } while(j);
    }
    for(int i=1;i<=k;i++) p[match[i]]=i;
    return true;
}
// 每条先后边只保留切口左侧的前驱和右侧的后继。EDF 判断是否仍有完美匹配。
bool domain(int num) {
    bounds();
    for(int s=l;s<l+extent;s++) for(int y:out[basis.a[s]]) {
        if(basis.pos[y]>=l+extent) continue;
        int i=owner[basis.a[s]],j=owner[y];
        if(i==j) continue;
        int a=(i+j-1)/2,b=(extra[i]+extra[j]-1)/2;
        int h=((4-num)*a+num*b+2)/4;
        hi[i]=min(hi[i],h);lo[j]=max(lo[j],h+1);
    }
    int first[N]={},next[N];
    for(int i=1;i<=k;i++) {
        if(lo[i]>hi[i]) return false;
        next[i]=first[lo[i]];first[lo[i]]=i;
    }
    priority_queue<int,vector<int>,greater<int>> q;
    for(int i=1;i<=k;i++) {
        for(int j=first[i];j;j=next[j]) q.push(hi[j]);
        if(q.empty() || q.top()<i) return false;
        q.pop();
    }
    return true;
}
// 直线上 G、R、C 和平方范数均为二次式。用导数分子的驻点隔开三次方程的根。
double search(State a,State b,State e,double p) {
    State z=e-a-b;
    double u=b.c/B+.000002*b.r+p/D*b.s,v=2*(z.c/B+.000002*z.r+p/D*z.s);
    double c0=b.g-u*a.g,c1=2*z.g-u*b.g-v*a.g,c2=-u*z.g-v*b.g,c3=-v*z.g;
    auto der=[&](double t){return ((c3*t+c2)*t+c1)*t+c0;};
    double at[4]={0,1};int count=2;
    auto add=[&](double x){if(x>0 && x<1) at[count++]=x;};
    double det=c2*c2-3*c3*c1;
    if(abs(c3)<1e-16) { if(abs(c2)>1e-14) add(-.5*c1/c2); }
    else if(det>0) add((-c2-sqrt(det))/(3*c3)),add((-c2+sqrt(det))/(3*c3));
    sort(at,at+count);
    double top=0,ans=0;
    auto score=[&](double t) {
        double val=log(max(1e-20,a.g+t*(b.g+t*z.g))/max(1e-20,a.g))-t*(u+t*v*.5);
        if(val>top+1e-13) top=val,ans=t;
    };
    score(1);
    for(int i=1;i<count;i++) {
        double l=at[i-1],r=at[i];
        if(der(l)<=0 || der(r)>=0) continue;
        for(int j=0;j<40;j++) {
            double m=(l+r)*.5;
            if(der(m)>0) l=m; else r=m;
        }
        score((l+r)*.5);
    }
    return ans;
}
State direction(int *p) {
    State delta{};
    for(int s=1;s<=k;s++) {
        int i=p[s],x=task[i];
        const Cell& h=table[s][i];
        delta.g+=h.g;delta.r+=h.r;
        delta.s+=2*h.x;
        delta.c+=U[s]*(priceSum[i]-dP[s])-V[s]*(lengthSum[i]-dO[s]);
        for(int j=1;j<=k;j++) {
            const Cell &b=table[s][j];
            delta.g-=b.x*b.g;delta.r-=b.x*b.r;
        }
    }
    delta.s-=2*data.s;
    return delta;
}
struct Candidate {
    Route t;
    double gain;
    int h;
} chosen;
int pressure;
long long visits,subsets,hits,kicks,raised;
double spent;
// 将 q 相对原排列的位移分成若干不相交环。逐个环或合并枚举时总是重新验算先后边。
void recover(const Route& t) {
    ++visits;
    if(!t.g || t.c>B) return;
    int left=l-1,right=l+extent-1,x=0,changed=0;
    float worst=0;
    double diff=log(double(t.g)/max(1,basis.g))-.000002*(t.e-basis.e)-double(t.c-basis.c)/B;
    for(int s=left;s<=right;s++) {
        int i=t.a[s],j=t.a[s+1];
        if(basis.a[basis.pos[i]+1]!=j) {
            ++changed;
            if(loss[i][j]>worst) worst=loss[i][j],x=s;
        }
    }
    if(!changed) return;
    // 允许保留一个暂缺接头，把后续修复交给有向重排搜索。
    double key=diff*D/scale+.92*worst-.074*abs(changed-pressure)+.118*gumbel();
    if(key<=chosen.gain && diff<=0) return;
    for(int i=l;i<=right;i++) {
        int u=t.a[i];
        for(int v:out[u]) if(i>=t.pos[v]) return;
    }
    #ifdef CHECK
    if(!legal(t)) abort();
#endif
    if(key>chosen.gain) chosen={t,key,x};
    if(diff>1e-11) ++hits;
    keep(t);
}
// 将位移块单独串起来，剩余任务保持原相对次序。沿两条链的前缀格点合并。
// 位置、已用总 O 由格点决定。另保留一个允许欠一条新弧的标签。
namespace Merge {
struct Cell {double v[4];};
static Cell row[2][N];
static unsigned char parent[N][N][4];
int chain[2][N],side[N],idx[N],need[N],sum[2][N];
long long attempts,reachable,unchanged,repaired,direct,witnesses;
void collect(const Route& walk,bool reorder,bool defer,double cap) {
    if(seconds()>cap) return;
    ++attempts;
    bool selected[N]={};
    int at=l;
    for(int a=1;a<=k;a++) {
        int i=owner[walk.a[at]];
        if(a!=i) selected[i]=true;
        at+=endSlot[i]-beginSlot[i]+1;
    }
    int size[2]={};
    for(int i=1;i<=n;i++) {
        int y=basis.a[i];
        bool take=i>=l && i<l+extent && selected[owner[y]];
        side[y]=take;
        chain[take][++size[take]]=y;
    }
    if(!size[1] || !size[0] || size[1]>86) return;
    if(reorder) {
        int r=0;
        for(int i=l;i<l+extent;i++) if(side[walk.a[i]]) chain[1][++r]=walk.a[i];
    }
    for(int s=0;s<=1;s++) for(int i=1;i<=size[s];i++) {
        int x=chain[s][i]; idx[x]=i;
        sum[s][i]=sum[s][i-1]+O[x];
    }
    for(int x=1;x<=n;x++) {
        int mn=0;
        for(int y:in[x]) {
            if(side[y]!=side[x]) mn=max(mn,idx[y]);
            else if(idx[y]>=idx[x]) return;
        }
        need[x]=mn;
    }
    double beta=D/B, gamma=.000002*D;
    constexpr double invalid=-1e90;
    int a=size[0],b=size[1];
    for(int i=0;i<=a;i++) {
        if(!(i&63) && seconds()>cap) return;
        for(int j=0;j<=b;j++) {
            Cell& here=row[i&1][j];
            fill_n(here.v,4,invalid);
            if(!i && !j) {here.v[0]=0;continue;}
            int t=i+j,through=sum[0][i]+sum[1][j];
            for(int s=0;s<2;s++) {
                int x=chain[s][s?j:i];
                if(!x || (s?i:j)<need[x] || t<L[x] || t>H[x]) continue;
                int u=i-!s,v=j-s;
                const Cell& prev=row[u&1][v];
                double charge=beta*(through-O[x])*P[x];
                for(int d=0;d<2;d++) {
                    int y=chain[d][d?v:u];
                    if(prev.v[d]<invalid/2) continue;
                    double jump=S[y][x]-gamma*R[y][x]-charge;
                    double z=prev.v[d]+jump;
                    if(z>here.v[s]) here.v[s]=z,parent[i][j][s]=d;
                    if(!defer) continue;
                    double q=prev.v[d+2]+jump;
                    if(q>here.v[s+2]) here.v[s+2]=q,parent[i][j][s+2]=d+2;
                    if(basis.a[basis.pos[y]+1]!=x) {
                        double score=z+.965*scale*loss[y][x];
                        if(score>here.v[s+2]) here.v[s+2]=score,parent[i][j][s+2]=d;
                    }
                }
            }
        }
    }
    auto& end=row[a&1][b];
    if(max(end.v[0],end.v[1])<invalid/2) return;
    ++reachable;
    for(int q=0;q<=int(defer);q++) {
        int state=q*2+(end.v[q*2+1]>end.v[q*2]);
        if(end.v[state]<invalid/2) continue;
        Route alt{};
        int changed=0;
        for(int i=a,j=b;i+j;) {
            int x=state&1;
            alt.a[i+j]=chain[x][x?j:i];
            changed+=alt.a[i+j]!=basis.a[i+j];
            state=parent[i][j][state];if(x) --j;else --i;
        }
        if(!changed) {++unchanged;continue;}
        alt.count();
#ifdef CHECK
        if(!legal(alt)) abort();
#endif
        if(alt.c<=B && alt.value()>basis.value()+1e-7) {
            ++direct;
            if(alt.value()>record+1e-7) ++witnesses;
        }
        keep(alt);
        if(!q) ++repaired;
        int low=l,wide=extent;
        l=1;extent=n;
        recover(alt);
        l=low;extent=wide;
    }
}
}

double cutOff;
void project(const Route& t) {
    int group[N]={},count=0;
    for(int i=1;i<=k;i++) if(!group[i] && to[i]!=i) {
        ++count;
        for(int j=i;!group[j];j=to[j]) group[j]=count;
    }
    recover(t);
    if(count<2) return;
    int trials=count<=5?(1<<count)-2:min(count+6,22);
    for(int r=1;r<=trials;r++) {
        bool use[N]={};
        for(int i=1;i<=count;i++) use[i]=count<=5 ? ((r>>(i-1))&1) :
            (r<=count && r<=16 ? i==r : pick(4)==0);
        int p[N];
        for(int s=1;s<=k;s++) p[s]=use[group[s]]?to[s]:s;
        Route t2=materialize(p);
        ++subsets;
        recover(t2);
    }
}

void check(const Route& t) {
    int moved=0;
    for(int i=l;i<l+extent;i++) moved+=t.a[i]!=basis.a[i];
    if(!moved) return;
    project(t);++stat->distinct;
    stat->displaced+=double(moved)/extent;
    double baseScore=100*basis.value()/(Q+100000.*(n-1));
    double diff=100*t.value()/(Q+100000.*(n-1))-baseScore;
    stat->lossSum-=diff;
    stat->minLoss=min(stat->minLoss,-diff);
    if(t.c<=B && diff>1e-10) stat->wins++;
#ifdef CHECK
    if(!legal(t)) abort();
#endif
    keep(t);
}
void pass(const Route& t,int first,int size,int level,double cap) {
    static const double a[]={0,6500,13000,22000,32000,48000};
    double primary=a[level]*(.81+.38*uniform01());
    stat=&curves[level];stat->calls++;
    cutOff=cap;choose(t,first,size);chosen.gain=-1e100;pressure=5+pick(14);
    start(id,t);
    gradient(primary);
    if(!assign(proposal)) return;
    for(int i=1;i<=k;i++) extra[proposal[i]]=i;
    bool displaced=false;
    for(int i=1;i<=k;i++) displaced|=extra[i]!=i;
    if(displaced) stat->away++;
    for(int num=level==0?0:pick(5);num>=0;num--) if(domain(num)) break;
    bool original=true;
    for(int i=1;i<=k;i++) original&=lo[i]<=i && i<=hi[i];
    if(!original) {
        ++stat->except;
        if(!assign(to)) return;
        Route seed=materialize(to);check(seed);start(to,seed);
    }
    for(int r=0;r<9 && seconds()<cap;r++) {
        double p=primary*(1.-r*.18);
        gradient(p);
        if(!assign(to)) return;
        Route a=materialize(to);
        check(a);
        State b=direction(to),e=endPoint(a);
        double step=search(data,b,e,p);
        if(step<=1e-6) {
            if(fabs(data.s-k)<1e-6) break;
            continue;
        }
        stat->lines++;
        if(step<.999999) ++stat->inner;
        State z=e-data-b;
        data=data+b*step+z*(step*step);
        mix(to,step);
        if(step>.999999) data=e;
    }
}
void report() {
    for(int i=0;i<6;i++) if(auto& x=curves[i];x.calls) {
        cerr<<" reg"<<i<<" calls="<<x.calls<<" lap="<<x.lap<<" q="<<x.away<<" excl="<<x.except
            <<" alt="<<x.distinct<<" drift="<<x.displaced/max(1,x.distinct)<<" avg="<<x.lossSum/max(1,x.distinct)
            <<" min="<<x.minLoss<<" lines="<<x.lines<<" int="<<x.inner<<" wins="<<x.wins<<endl;
    }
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
        hot=repair || f<.167;
        bool burst=!repair && f>.394;
        if(burst || (f>.21 && epoch%12==0 && !repair)) cur=best;
        if(!repair && seconds()-update>.16 && end-seconds()>.05) {
            market(cur); update=seconds();
        }
        ++epoch;
        int rounds=hot?256:burst?180+pick(380):max(256,n*2);
        int root=pick(n+1),changed[N],nd=0;
        int width=15+pick(64);
        float strength=.04f,amplitude=.10f+uniform01()*.16f;
        float goal=min(.35f*n,float(10+pick(38)));
        for(int i=0;i<=n;i++) {
            int x=cur.a[i];
            previous[x]=cur.a[i+1]; oldPos[x]=i;
        }
        int defect=-1;
        if(burst && seconds()+.05<end && pick(5)<4) {
            int size=min(n,48+pick(88));
            int first=clamp(root-size/2,1,n-size+1);
            double start=seconds();
            Fluid::pass(best,first,size,(wide?3:2)+pick(3),end-.025);
            auto& choice=Fluid::chosen;
            if(choice.gain>-1e75) {
                Route q=choice.t;
                Fluid::Merge::collect(q,true,true,end-.025);
                if(pick(2)) Fluid::Merge::collect(q,false,true,end-.025);
            }
            if(choice.gain>-5.5) {
                cur=choice.t;defect=choice.h;
                ++Fluid::kicks;
            }
            Fluid::spent+=seconds()-start;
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
            if(hot) heat=repair?.72*exp(-5*f):.42*exp(-16.7*f+bias);
            else heat=burst?.18f*expf(-5.2f*max(0.f,phase-.53f)):.255f*expf(-8.5f*(f-.167f));
            int k=pick(10);
            radius=hot?10+pick(9):k<5?8:k<9?12:20;
            thin=k==8 && !pinned?1+pick(3):0;
            farStep=wide?k<8:k<2;
            band=pinned?(k<8?20:0):k==9?14:0;
            credit=.896f+.127f*uniform01();
            int depth=hot?(k<3 && !repair?5:1):burst?10+int(phase*21):9+int(f*14);
            if(z==0 && defect>=0) h=defect,depth=29;
            bool did=tree(h,depth);
            if(hot && !repair) {
                ok+=did;
                if(++tries==256) {
                    float rate=.69*exp(-13.5*f)+.025;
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
        wide=freedom>.29*n*n;
        for(int i=0;i<8;i++) for(int r=0;r<2;r++) construct(r,i);
        if(record<0 && n<=20) minimumDP();
        if(fixedCount<n && cheap.c!=LLONG_MAX) {
            double end=min(TIME_LIMIT,.55+.046*n);
            if(record<0) solve(end,true);
            if(record>=0 && seconds()+.03<end) solve(end,false);
        }
    }
    Route& ans=record<0 || !legal(best)?cheap:best;
    for(int i=1;i<=n;i++) printf("%d%c",ans.a[i],i==n?'\n':' ');
}
