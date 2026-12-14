#pragma GCC optimize("O3,unroll-loops")
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using Clock = chrono::steady_clock;
auto startTime = Clock::now();
double seconds() {return chrono::duration<double>(Clock::now()-startTime).count();}
constexpr int N=504;
constexpr float neg=-1e20f;
int n, Q, L[N], H[N], O[N], P[N], S[N][N], R[N][N];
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
    int m=io.read();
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
// (a,b] M (c,d] -> (c,d] M (a,b]。b=c 是普通旋转，其余允许不等长块对换，按长度差移动中间段。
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
            // 两侧独立跨过中间段和彼此，跨段依赖只须检查各自的一侧。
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
            int shift=(d-c)-(b-a);
            if(shift>0) {
                for(int i=b+1;i<=c;i++) if(H[t.a[i]]<i+shift) return false;
            } else if(shift<0) {
                for(int i=b+1;i<=c;i++) if(L[t.a[i]]>i+shift) return false;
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
        else if(b-a==d-c) swap_ranges(t.a+a+1,t.a+b+1,t.a+c+1);
        else {
            // A M B -> B A M -> B M A，操作中途不要求窗合法。
            rotate(t.a+a+1,t.a+c+1,t.a+d+1);
            rotate(t.a+a+1+d-c,t.a+b+1+d-c,t.a+d+1);
        }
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
    Search(const Route &r,Node &u,int pos): t(r),state(u),h(pos) {}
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
    // 固定四切点，允许转移给任一较差的新接缝。
    void square(int a,int b,int c,int d) {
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
    void bridge(int a,int c,int len) {
        square(a,a+len,c,c+len);
    }
    // 先选一条新边决定两个块的头或尾，再枚举另两个端口。
    // 两条互逆的后继交换环同时闭合，中间不经过单次换头产生的环。
    void weave() {
        int len=active?3:5;
        for(int z=0;z<2;z++) {
            const List &adj=z?backTo[t.a[h+1]]:go[t.a[h]];
            for(int k=0;k<min(adj.size,active?4:8);k++) {
                int v=adj.to[k],i=z?t.pos[v]:cut(v);
                int a=min(h,i),c=max(h,i);
                if(c-a<=1) continue;
                for(int u=1;u<=len && u<c-a;u++)
                    for(int w=1;w<=len;w++) {
                        if(c+w<=n) square(a,a+u,c,c+w);
                        if(a>=w) square(a-w,a,c-u,c);
                    }
            }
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
        if(!repair && (active==0?pick(3)==0:pick(7)==0)) weave();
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


// 把锚点附近的任务分为两个保序子序列，一次联合决定交错方式。
// 旋转被时间窗或先后关系挡住时，允许若干任务留在另一段中，不要求整段穿过。
namespace Shuffle {
constexpr int W=128;
struct Piece {
    int x[W],sum[W],need[W],len;
};
struct Label {
    double value;
    int from;
};
Label dp[W][W][2];

bool apply(int h) {
    int span=12+pick(46);
    int l=max(1,h-span+1),r=min(n,h+span);
    if(r-l<4) return false;
    Piece s[2]{};
    int type=pick(5),side=0,block=1+pick(12);
    int who[N]={},rank[N]={};
    for(int i=l;i<=r;i++) {
        if(type<2) side=i>h;
        else if(type<4) side=((i-l)/block)&1;
        else if(i>l && pick(5)==0) side^=1;
        auto& a=s[side];
        int x=cur.a[i],k=++a.len;
        who[x]=side; rank[x]=k;
        a.x[k]=x; a.sum[k]=a.sum[k-1]+O[x];
    }
    if(!s[0].len || !s[1].len) return false;
    // 跨链前驱只须知道另一条链至少消费了多少个任务。
    for(int b=0;b<2;b++) {
        auto &a=s[b];
        a.x[0]=cur.a[l-1];
        for(int i=1;i<=a.len;i++)
            for(int y:in[a.x[i]]) if(who[y]!=b) a.need[i]=max(a.need[i],rank[y]);
    }
    float shake=pick(4)?heat*.36f:0;
    dp[0][0][0]={0,0};
    dp[0][0][1]={-1e100,0};
    for(int i=0;i<=s[0].len;i++) for(int j=0;j<=s[1].len;j++) {
        if(!(i+j)) continue;
        int pos=l+i+j-1;
        for(int b=0;b<2;b++) {
            auto &label=dp[i][j][b];
            label.value=-1e100;
            int k=b?j:i,m=b?i:j;
            if(k==0 || s[b].need[k]>m) continue;
            int x=s[b].x[k];
            if(pos<L[x] || pos>H[x]) continue;
            int u=i-(b==0),v=j-(b==1);
            auto prev=dp[u][v];
            double a=prev[0].value-loss[s[0].x[u]][x];
            double c=prev[1].value-loss[s[1].x[v]][x];
            if(max(a,c)<-1e90) continue;
            label={max(a,c)-price*(s[0].sum[u]+s[1].sum[v])*P[x]
                    +(shake?shake*gumbel():0),int(c>a)};
        }
    }
    int i=s[0].len,j=s[1].len,tail=cur.a[r+1];
    auto last=dp[i][j];
    int which=last[0].value-loss[s[0].x[i]][tail]<last[1].value-loss[s[1].x[j]][tail];
    Route t=cur;
    double linear=last[which].value-loss[which?s[1].x[j]:s[0].x[i]][tail];
    bool different=false;
    for(int k=r;k>=l;k--) {
        int b=which;
        which=dp[i][j][b].from;
        t.a[k]=b?s[1].x[j--]:s[0].x[i--];
        different|=t.a[k]!=cur.a[k];
    }
    if(!different) return false;
    t.count();
#ifdef CHECK
    if(!legal(t)) abort();
    if(!shake) {
        double score=0;
        for(int k=l;k<=r;k++)
            score-=loss[t.a[k-1]][t.a[k]]+price*(t.u[k-1]-t.u[l-1])*P[t.a[k]];
        score-=loss[t.a[r]][t.a[r+1]];
        if(abs(score-linear)>1e-5) abort();
    }
#else
    (void)linear;
#endif
    keep(t);
    cur=t;
    return true;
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
            bool did=!repair && !hot && pick(12)==0?Shuffle::apply(h):tree(h,depth);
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
            if(record<0) solve(end,true);
            if(record>=0 && seconds()+.03<end) solve(end,false);
        }
    }
    Route& ans=record<0 || !legal(best)?cheap:best;
    for(int i=1;i<=n;i++) printf("%d%c",ans.a[i],i==n?'\n':' ');
}