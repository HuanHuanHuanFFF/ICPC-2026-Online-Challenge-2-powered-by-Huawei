#pragma GCC optimize("O3,unroll-loops")
#include <bits/stdc++.h>
#ifndef R16_ENGINE
#define R16_ENGINE 2
#endif
#ifndef SEARCH_MS
#define SEARCH_MS 4450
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
#ifndef R16_SEED
#define R16_SEED 172944199u
#endif
unsigned seed=R16_SEED;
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
vector<Route> collected;
bool collecting=false;
Route* watching=nullptr;
void keep(const Route& t) {
    if(collecting && t.c<=B && collected.size()<32)collected.push_back(t);
    if(watching && t.c<=B && t.value()>watching->value())*watching=t;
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
        if(!(s&4095) && seconds()>=deadline)return;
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
bool tree(int h,int depth) {
    cap=depth;
    node[0].t=cur;
    node[0].root=cur.a[h];
    node[0].gain=0;
    target=heat*(hot?gumbel():logf(uniform01()));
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


namespace Crossing {
using Mask=bitset<N>;
Mask witnessed[N];
unsigned short attempts[N][N];
float ceiling,remain;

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

void observe(const Route& t) {
    Mask prefix;
    for(int i=1;i<=n;i++) {
        int x=t.a[i];
        witnessed[x]|=prefix;
        prefix.set(x);
    }
}

struct Piece {
    ll fee;
    int u,v,x,y,len,l,h;
    float damage;
    int cuts;
};
inline Piece one(int x) {
    return {0,O[x],P[x],x,x,1,x?L[x]:-N,x?H[x]:N,0,0};
}
inline Piece combine(const Piece& a,const Piece& b) {
    if(!a.len)return b;
    if(!b.len)return a;
    int x=a.y,y=b.x;
    bool changed=previous[x]!=y;
    float w=0;
    if(changed) {
        w=original[x][y];
        w-=(1-remain)*max(0.f,w-ceiling);
        w-=original[x][previous[x]];
    }
    return {a.fee+b.fee+1LL*a.u*b.v,a.u+b.u,a.v+b.v,
        a.x,b.y,a.len+b.len,max(a.l,b.l-a.len),min(a.h,b.h-a.len),
        a.damage+b.damage+w,a.cuts+b.cuts+int(changed)};
}
struct Jump {
    Mask push,pull;
    int l=0,r=0,k=0,x=0,y=0;
    double merit=-1e100;
};

void sweep(const Route& t,int l,int r,bool flip,bool fees,
           float novelty,Jump& winner) {
    const int *a=t.a;
    int u=a[l],v=a[r],x=flip?v:u,y=flip?u:v;
    if(after[u][v] && (flip || (after[u]&before[v]).any()))return;
    Mask push=after[u],pull=before[v];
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
    middle.damage=original[x][y]-original[x][previous[x]];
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

int jump(Route& t,bool fees,double end) {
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
        if(fees || !pick(5)) {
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
        if(abs(i-j)<3)continue;
        sweep(t,min(i,j),max(i,j),i>j,fees,novelty,win);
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
    next.count();
    if((fees && next.c>=t.c) || !legal(next))return 0;
    if(!fees && attempts[win.x][win.y]<1000)++attempts[win.x][win.y];
    t=next;
    keep(t);
    return win.x;
}
}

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

namespace Circuit {
#ifndef R16_NO_MIX
#define R16_NO_MIX 0
#endif
struct Stats {long long pairs=0,masks=0,parity=0,single=0,valid=0,novel=0,direct=0,polish=0,trees=0;double directGain=0;int largest=0,blocks=0;} stats;
Route witnessA,witnessB,witnessC;
double witnessGain=0;
vector<Route> bank;
vector<unsigned long long> ids;
unsigned long long serial=0;
set<pair<unsigned long long,unsigned long long>> tested;
int succ(const Route& r,int x){return r.a[r.pos[x]+1];}
int distance(const Route& a,const Route& b){int d=0;for(int i=0;i<=n;i++)d+=succ(a,i)!=succ(b,i);return d;}
void trace(const char* name,const Route& r){
#ifdef R16_TRACE
    fprintf(stderr,"%s %lld %d %d",name,r.c,r.g,r.e);
    for(int i=1;i<=n;i++)fprintf(stderr," %d",r.a[i]);
    fputc('\n',stderr);
#endif
}
void polish(Route& r,double stop,int maxTrees=INT_MAX){
    if(seconds()+.004>=stop)return;
    cur=r; Route elite=r;watching=&elite;
    market(cur);mult=1;price=slope;heat=0;hot=false;
    radius=14;thin=0;band=pinned?13:0;farStep=true;credit=.95f;lineage[0]=0;
    double update=seconds();
    for(int z=0;z<maxTrees && seconds()<stop;z++){
        if(seconds()-update>.085 && seconds()+.004<stop){market(cur);price=slope;update=seconds();}
        int h=pick(n+1);
        if((z&3)!=0){float top=neg;for(int k=0;k<4;k++){int p=pick(n+1);float v=loss[cur.a[p]][cur.a[p+1]];if(v>top)top=v,h=p;}}
        tree(h,24);++stats.trees;
        cur=elite;
    }
    watching=nullptr;r=elite;keep(r);++stats.polish;
}
bool add(const Route& r){
    if(r.c>B || !legal(r))return false;
    int near=-1,dist=n+2;
    for(int i=0;i<(int)bank.size();i++){int d=distance(r,bank[i]);if(d<dist)dist=d,near=i;}
    if(near>=0 && dist<max(3,n/50)){
        if(r.value()<=bank[near].value()+1e-10)return false;
        bank[near]=r;ids[near]=++serial;return true;
    }
    if(bank.size()<8){bank.push_back(r);ids.push_back(++serial);return true;}
    int worst=0;for(int i=1;i<(int)bank.size();i++)if(bank[i].value()<bank[worst].value())worst=i;
    if(r.value()<=bank[worst].value()+1e-10)return false;
    bank[worst]=r;ids[worst]=++serial;return true;
}
struct Frag{int start,len,head,tail,o,p,lo,hi;ll fee;bitset<N> pred;};
bool mix(const Route& a,const Route& b,Route& child,double stop){
    ++stats.pairs;
    int sa[N],sb[N],owner[N]={};
    for(int i=0;i<=n;i++)sa[a.a[i]]=a.a[i+1],sb[b.a[i]]=b.a[i+1];
    Frag f[N]{};int nb=1;f[0].head=f[0].tail=0;
    for(int p=1;p<=n;){
        Frag& z=f[nb];z.start=p;z.head=a.a[p];z.lo=1;z.hi=n;
        do{int x=a.a[p];owner[x]=nb;z.tail=x;z.lo=max(z.lo,L[x]-z.len);z.hi=min(z.hi,H[x]-z.len);
            z.fee+=1LL*z.o*P[x];z.o+=O[x];z.p+=P[x];++z.len;++p;
        }while(p<=n && sa[z.tail]==sb[z.tail]);
        ++nb;
    }
    stats.blocks+=nb-1;
    for(int x=1;x<=n;x++)for(int y:out[x])if(owner[x]!=owner[y])f[owner[y]].pred.set(owner[x]);
    int aa[N],bb[N],inverse[N],perm[N],component[N],next[N];
    for(int i=0;i<nb;i++){aa[i]=owner[sa[f[i].tail]];bb[i]=owner[sb[f[i].tail]];inverse[aa[i]]=i;component[i]=-1;next[i]=aa[i];}
    for(int i=0;i<nb;i++)perm[i]=inverse[bb[i]];
    vector<vector<int>> groups;vector<int> dg,de;unsigned long long even=0;
    for(int i=0;i<nb;i++)if(component[i]<0){
        vector<int> g;int j=i;do{component[j]=int(groups.size());g.push_back(j);j=perm[j];}while(j!=i);
        if(g.size()==1)continue;
        int xg=0,xe=0;for(int u:g){int x=f[u].tail,y=f[bb[u]].head,z=f[aa[u]].head;xg+=S[x][y]-S[x][z];xe+=R[x][y]-R[x][z];}
        if(!(g.size()&1) && groups.size()<63)even|=1ULL<<groups.size();
        groups.push_back(move(g));dg.push_back(xg);de.push_back(xe);
    }
    int k=groups.size();stats.largest=max(stats.largest,k);
    if(k<2 || k>22)return false;
    unsigned long long total=1ULL<<k,old=0,bestMask=0;
    double high=-1;int g=a.g,e=a.e;ll c=0;
    for(unsigned long long index=0;index<total;index++){
        if(!(index&63) && seconds()>=stop)break;
        unsigned long long mask=index^(index>>1);
        if(index){unsigned long long bit=mask^old;int j=__builtin_ctzll(bit),sign=mask&bit?1:-1;
            g+=sign*dg[j];e+=sign*de[j];for(int u:groups[j])next[u]=sign>0?bb[u]:aa[u];}
        old=mask;++stats.masks;
        if(mask==0 || mask==total-1)continue;
        if(__builtin_parityll(mask&even)){++stats.parity;continue;}
        int q=next[0],cnt=0,at=1,sum=0;bool ok=true;bitset<N> done;done.set(0);c=c0;
        while(q){
            if(++cnt>=nb){ok=false;break;}
            const Frag& z=f[q];
            if(at<z.lo || at>z.hi || (z.pred&~done).any()){ok=false;break;}
            done.set(q);c+=z.fee+1LL*sum*z.p;sum+=z.o;at+=z.len;
            if(c>B){ok=false;break;}
            q=next[q];
        }
        if(!ok || cnt!=nb-1)continue;
        ++stats.single;++stats.valid;++stats.novel;
        double value=g*exp(-double(c)/B-.000002*e);
        if(value>high){high=value;bestMask=mask;}
    }
    if(high<0)return false;
    for(int u=0;u<nb;u++)next[u]=aa[u];
    for(int j=0;j<k;j++)if((bestMask>>j)&1)for(int u:groups[j])next[u]=bb[u];
    child={};int at=1;
    for(int q=next[0];q;q=next[q])for(int p=f[q].start;p<f[q].start+f[q].len;p++)child.a[at++]=a.a[p];
    child.count();if(at!=n+1 || child.c>B || !legal(child))return false;
    double gain=child.value()-max(a.value(),b.value());
    if(gain>1e-8){++stats.direct;stats.directGain+=gain;
        if(gain>witnessGain){witnessGain=gain;witnessA=a;witnessB=b;witnessC=child;}}
    keep(child);return true;
}
bool constructSeed(Route& r,unsigned salt){
    int deg[N],cnt[N]={};bool used[N]={};double bias[N];
    for(int x=1;x<=n;x++){deg[x]=in[x].size();++cnt[H[x]];unsigned v=x*2654435761u+salt;v^=v>>16;v*=2246822519u;v^=v>>13;bias[x]=(v&65535)/65536.;}
    r={};int last=0;
    for(int at=1;at<=n;at++){
        int due=at,space=1;while(due<n && (space-=cnt[due])>0)++due,++space;
        int take=0;double high=-1e100;
        for(int x=1;x<=n;x++)if(!used[x] && !deg[x] && L[x]<=at && H[x]<=due){
            double val=(S[last][x]-.000002*max(best.g,1)*R[last][x])*1e-5+.75*P[x]/(P[x]+.2*O[x])+.22*bias[x];
            if(val>high)high=val,take=x;
        }
        if(!take)return false;r.a[at]=last=take;used[take]=true;--cnt[H[take]];for(int y:out[take])--deg[y];
    }
    r.count();return r.c<=B && legal(r);
}
namespace UnionCP {
constexpr int D=4;
int to[N][D],degree[N],terminal;
double edge[N][D],mu,rho,logbase,target,stop,high;
Route answer,parents[D],witness[D],win;
int parentCount;
long long calls=0,leaves=0,improvements=0,pruned=0,runs=0,runCalls=0;
double bestGain=0;
struct Part{int head,tail,len,o,p,lo,hi;ll cost;bitset<N> nodes,need;};
struct Frame{int fo[N],fi[N],who[N],count[N],lastRow[N],lastBit[N],rank[N];Part part[N];double cb[N];};
void dfs(array<unsigned char,N> mask){
    ++calls;++runCalls;
    if((!(runCalls&7) && seconds()>=stop) || runCalls>24000)return;
    auto frame=make_unique<Frame>();
    auto &fo=frame->fo,&fi=frame->fi,&who=frame->who;auto& part=frame->part;int nc=0;
    for(;;){
        if(seconds()>=stop)return;
        bool changed=false;
        fill(fi,fi+terminal+1,-1);
        auto &count=frame->count,&lastRow=frame->lastRow,&lastBit=frame->lastBit;fill(count,count+terminal+1,0);
        for(int x=0;x<terminal;x++){
            if(!mask[x])return;
            fo[x]=__builtin_popcount((unsigned)mask[x])==1?to[x][__builtin_ctz((unsigned)mask[x])]:-1;
            if(fo[x]>=0){if(fi[fo[x]]>=0)return;fi[fo[x]]=x;}
            for(int v=mask[x];v;v&=v-1){int j=__builtin_ctz((unsigned)v),y=to[x][j];++count[y];lastRow[y]=x;lastBit[y]=j;}
        }
        fo[terminal]=-1;
        for(int y=1;y<=terminal;y++){
            if(!count[y])return;
            if(count[y]==1){int x=lastRow[y],bits=1<<lastBit[y];if(mask[x]!=bits){mask[x]=bits;changed=true;}}
        }
        if(changed)continue;
        for(int x=0;x<terminal;x++)if(fo[x]<0){
            int bits=mask[x];for(int v=bits;v;v&=v-1){int j=__builtin_ctz((unsigned)v),y=to[x][j];if(fi[y]>=0)mask[x]&=~(1<<j);}
            changed|=mask[x]!=bits;
        }
        if(changed)continue;
        fill(who,who+terminal+1,-1);nc=0;
        for(int h=0;h<=terminal;h++)if(fi[h]<0){
            Part z{};z.head=h;z.lo=-N;z.hi=N;
            for(int x=h;x>=0;x=fo[x]){
                if(who[x]>=0)return;who[x]=nc;z.tail=x;
                if(x>0 && x<terminal){if(z.need[x])return;z.need|=before[x];z.nodes.set(x);z.cost+=1LL*z.o*P[x];z.o+=O[x];z.p+=P[x];}
                int l=x==0?0:x==terminal?n+1:L[x],r=x==0?0:x==terminal?n+1:H[x];
                z.lo=max(z.lo,l-z.len);z.hi=min(z.hi,r-z.len);++z.len;
            }
            if(z.lo>z.hi)return;
            if(z.head==0 && z.tail==terminal && z.len!=terminal+1)return;
            part[nc++]=z;
        }
        for(int x=0;x<=terminal;x++)if(who[x]<0)return; // a forced subtour
        for(int x=0;x<terminal;x++)if(fo[x]<0){
            auto& a=part[who[x]];int bits=mask[x];
            for(int v=bits;v;v&=v-1){int j=__builtin_ctz((unsigned)v),y=to[x][j];auto& b=part[who[y]];
                bool bad=who[x]==who[y] || max(a.lo,b.lo-a.len)>min(a.hi,b.hi-a.len) || (a.need&b.nodes).any();
                bad|=a.head==0 && b.tail==terminal && a.len+b.len!=terminal+1;
                if(bad)mask[x]&=~(1<<j);
            }
            changed|=mask[x]!=bits;
        }
        if(!changed)break;
    }
    auto& rank=frame->rank;iota(rank,rank+nc,0);
    sort(rank,rank+nc,[&](int a,int b){bool za=part[a].o==0&&part[a].p==0,zb=part[b].o==0&&part[b].p==0;if(za!=zb)return za;return 1LL*part[a].o*part[b].p<1LL*part[b].o*part[a].p;});
    ll lower=c0;int pref=0;
    for(int k=0;k<nc;k++){auto& z=part[rank[k]];lower+=z.cost+1LL*pref*z.p;pref+=z.o;}
    if(lower>B){++pruned;return;}
    double row=Q,col=Q;auto& cb=frame->cb;fill(cb,cb+terminal+1,-1e100);
    int branch=-1,bestWidth=D+1;double bestGap=-1e100;
    for(int x=0;x<terminal;x++){
        double a=-1e100,b=-1e100;int width=0;
        for(int v=mask[x];v;v&=v-1){int j=__builtin_ctz((unsigned)v),y=to[x][j];double w=edge[x][j];cb[y]=max(cb[y],w);if(w>a)b=a,a=w;else b=max(b,w);++width;}
        row+=a;
        double gap=a-b;
        if(width>1 && (width<bestWidth || (width==bestWidth && gap>bestGap))){branch=x;bestWidth=width;bestGap=gap;}
    }
    for(int y=1;y<=terminal;y++)col+=cb[y];
    double bound=min(row,col)-mu*double(lower);
    double margin=1e-9*(1+abs(row)+abs(col)+abs(target)+abs(mu*double(lower)));
    if(bound<target-margin){++pruned;return;}
    if(branch<0){
        static Route r{};int at=0;
        for(int x=fo[0];x!=terminal;x=fo[x]){if(x<=0 || ++at>n)return;r.a[at]=x;}
        if(at!=n)return;r.count();++leaves;
        if(r.c<=B && r.value()>high+1e-8 && legal(r)){high=r.value();answer=r;target=max(1,parents[0].g)*(log(high)-logbase+1);keep(r);++improvements;}
        return;
    }
    pair<double,int> choices[D];int count=0;
    for(int v=mask[branch];v;v&=v-1){int j=__builtin_ctz((unsigned)v),y=to[branch][j];const auto&a=part[who[branch]];const auto&b=part[who[y]];
        ll delta=1LL*a.o*b.p-min(1LL*a.o*b.p,1LL*b.o*a.p);
        for(int z=0;z<nc;z++)if(z!=who[branch]&&z!=who[y]){ll o=part[z].o,p=part[z].p;delta+=min((a.o+b.o)*p,o*(a.p+b.p))-min(a.o*p,o*a.p)-min(b.o*p,o*b.p);}
        choices[count++]={edge[branch][j]-mu*delta,j};
    }
    sort(choices,choices+count,greater<pair<double,int>>());
    for(int k=0;k<count;k++){if(seconds()>=stop)return;auto saved=mask[branch];mask[branch]=1<<choices[k].second;dfs(mask);mask[branch]=saved;}
}
bool search(const vector<Route>& population,int ia,int ib,Route& result,double until){
    if(population.size()<3)return false;
    ++runs;parentCount=0;parents[parentCount++]=population[ia];parents[parentCount++]=population[ib];
    while(parentCount<D && parentCount<(int)population.size()){
        int best=-1,score=-1;
        for(int i=0;i<(int)population.size();i++){int d=n+2;for(int j=0;j<parentCount;j++)d=min(d,distance(population[i],parents[j]));if(d>score)score=d,best=i;}
        if(score<=0)break;parents[parentCount++]=population[best];
    }
    terminal=n+1;fill(degree,degree+terminal,0);high=0;
    for(int k=0;k<parentCount;k++){
        high=max(high,parents[k].value());
        for(int p=0;p<=n;p++){int x=parents[k].a[p],y=p==n?terminal:parents[k].a[p+1];bool has=false;for(int j=0;j<degree[x];j++)has|=to[x][j]==y;if(!has)to[x][degree[x]++]=y;}
    }
    double initial=high;int g0=max(1,parents[0].g);mu=double(g0)/B;rho=.000002*g0;logbase=log(double(g0));target=high>0?g0*(log(high)-logbase+1):-1e80;
    array<unsigned char,N> mask{};
    for(int x=0;x<terminal;x++){mask[x]=(1<<degree[x])-1;for(int j=0;j<degree[x];j++){int y=to[x][j];edge[x][j]=y==terminal?0:S[x][y]-rho*R[x][y];}}
    stop=until;runCalls=0;dfs(mask);
    if(high<=initial+1e-8)return false;
    result=answer;double gain=high-initial;
    if(gain>bestGain){bestGain=gain;for(int i=0;i<parentCount;i++)witness[i]=parents[i];for(int i=parentCount;i<D;i++)witness[i]=parents[0];win=result;}
    return true;
}
void diagnostics(){
#ifdef R16_TRACE
    fprintf(stderr,"CP runs=%lld nodes=%lld leaves=%lld improvements=%lld bound_prunes=%lld best_gain=%.9f\n",runs,calls,leaves,improvements,pruned,bestGain);
    if(bestGain>0){for(int i=0;i<D;i++){char name[32];snprintf(name,sizeof name,"CP_PARENT_%d",i);trace(name,witness[i]);}trace("CP_CHILD",win);}
#endif
}
}

void solve(double end){
    double begin=seconds();
    vector<Route> seeds=collected;seeds.push_back(best);
    sort(seeds.begin(),seeds.end(),[](const Route&a,const Route&b){return a.value()>b.value();});
    vector<Route> unique;
    for(const auto&r:seeds){bool fresh=true;for(auto&s:unique)if(!distance(r,s)){fresh=false;break;}if(fresh)unique.push_back(r);}
    if(unique.size()>8)unique.resize(8);
    double initEnd=begin+.43*(end-begin);
    for(int i=0;i<(int)unique.size() && seconds()+.006<initEnd;i++){
        Route r=unique[i];double stop=seconds()+(initEnd-seconds())/(unique.size()-i);
        polish(r,stop);add(r);trace("INITIAL",r);
    }
    add(best);int round=0;
    while(seconds()+.006<end){
        int ia=-1,ib=-1;double priority=-1e100;
        for(int i=0;i<(int)bank.size();i++)for(int j=i+1;j<(int)bank.size();j++){
            auto key=minmax(ids[i],ids[j]);if(tested.count(key))continue;
            double p=bank[i].value()+bank[j].value();
            if(p>priority)priority=p,ia=i,ib=j;
        }
        Route r;bool has=false;
        if(ia>=0){
            tested.insert(minmax(ids[ia],ids[ib]));
#if !R16_NO_MIX
            #if R16_ENGINE == 1
            has=mix(bank[ia],bank[ib],r,min(end,seconds()+.018));
#else
            has=UnionCP::search(bank,ia,ib,r,min(end,seconds()+.040));
#endif
#endif
            if(!has){r=bank[(round&1)?ia:ib];has=true;}
        }else{
            has=constructSeed(r,1729u+round*104729u);
            if(!has)r=best,has=true;
        }
        if(has){polish(r,min(end,seconds()+.055));add(r);}
        ++round;
    }
}
void diagnostics(){
    UnionCP::diagnostics();
#ifdef R16_TRACE
    fprintf(stderr,"STATS pairs=%lld masks=%lld parity=%lld valid=%lld novel=%lld direct=%lld direct_gain=%.9f trees=%lld polish=%lld max_components=%d bank=%zu elapsed=%.9f\n",stats.pairs,stats.masks,stats.parity,stats.valid,stats.novel,stats.direct,stats.directGain,stats.trees,stats.polish,stats.largest,bank.size(),seconds());
    if(witnessGain>0){trace("WITNESS_A",witnessA);trace("WITNESS_B",witnessB);trace("WITNESS_C",witnessC);}
#endif
}
}

int run() {
    input();
    if(n<=10) {
        construct(false,1);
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
        collecting=true;
        for(int i=0;i<8;i++) for(int r=0;r<2;r++) construct(r,i);
        collecting=false;
        if(record<0 && n<=20) minimumDP();
        if(fixedCount<n && cheap.c!=LLONG_MAX) {
            double end=deadline;
            if(record<0) rescueSlots(min(end,seconds()+.10));
            if(record<0) cheapSearch(end);
            if(record>=0 && seconds()+.03<end) Circuit::solve(end-.018);
        }
    }
    Circuit::diagnostics();
    Route& ans=record<0 || !legal(best)?cheap:best;
    for(int i=1;i<=n;i++) printf("%d%c",ans.a[i],i==n?'\n':' ');
    return 0;
}
}
int main() {
    return routing::run();
}
