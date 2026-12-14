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
            double edge=(S[i][j]-.002*(Q+85000.*n)*R[i][j])*1e-5;
            double val;
            if(mode==0) val=ratio;
            else if(mode==1) val=-ub[y]+.5*ratio;
            else if(mode==2) val=edge+ratio*1.45;
            else if(mode==3) val=edge;
            else if(mode==4) val=rev?y:-y;
            else val=ratio+.025*(rev?before[y]:after[y]).count()+.05*gumbel();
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

// 先把可行边的分数归一化。估算尚未修复的接缝时，考虑入端与出端的竞争。
float w[N][N], potential[N][N], offset[N][N];
double scale,cPrice,lambda=1;
int reference[N], ban[N][N], batch;
bool repairing=false;
void price(const Route& t) {
    double quality=max(1., t.g*.87+(.13*(Q+85000.*n)));
    double sum=0,sq=0;
    int arcs=0;
    for(int i=0;i<=n;i++) for(int j=0;j<=n;j++) {
        double x=S[i][j]-.000002*quality*R[i][j];
        w[i][j]=x;
        if(i==j || (i && j && (after[j][i] || H[i]+1<L[j] || L[i]+1>H[j] || (after[i]&before[j]).any()))) {
            offset[i][j]=neg;
        } else {
            offset[i][j]=0;
            if(i && j) sum+=x,sq+=x*x,++arcs;
        }
    }
    arcs=max(arcs,1);
    scale=max(100.,sqrt(max(0.,sq/arcs-sum*sum/arcs/arcs)));
    double bulk=double(t.u[n])*t.v[n]/n/n/B*quality;
    scale=max(scale,bulk*3.);
    cPrice=quality/scale/B;
    if(repairing) {
        scale=1e30;
        cPrice=1./max(1.,double(t.u[n])*t.v[n]/n/n);
    }
    float row[N]={},col[N]={};
    for(int i=0;i<=n;i++) for(int j=0;j<=n;j++) {
        w[i][j]/=scale;
        if(offset[i][j]<neg/2) continue;
        int a=i?t.pos[i]:0,b=j?t.pos[j]-1:n;
        ll u=t.u[b]-t.u[a], v=t.v[b]-t.v[a];
        double extra=min(u*P[i]-v*O[i],v*O[j]-u*P[j])*cPrice;
        offset[i][j]=w[i][j]-clamp(extra,-.1,1.3)-.003*abs(b-a);
    }
    // 端点相互报价，反复更新各自行、列的次优竞争者。
    for(int it=0;it<7;it++) {
        for(int i=0;i<=n;i++) {
            float a=neg,b=neg;
            for(int j=0;j<=n;j++) {
                float x=offset[i][j]-col[j];
                b=max(b,min(a,x)); a=max(a,x);
            }
            row[i]=b<neg/2?a:a*.5f+b*.5f;
        }
        for(int j=0;j<=n;j++) {
            float a=neg,b=neg;
            for(int i=0;i<=n;i++) {
                float x=offset[i][j]-row[i];
                b=max(b,min(a,x)); a=max(a,x);
            }
            col[j]=b<neg/2?a:a*.5f+b*.5f;
        }
    }
    for(int i=0;i<=n;i++) for(int j=0;j<=n;j++)
        potential[i][j]=min(5.f,max(0.f,row[i]+col[j]-w[i][j]));
}

void slide(Route &t,int a,int b) {
    int x=t.a[a];
    if(a<b) memmove(t.a+a,t.a+a+1,(b-a)*sizeof(int));
    if(a>b) memmove(t.a+b+1,t.a+b,(a-b)*sizeof(int));
    t.a[b]=x;
}
struct Move {
    int i,j,k; // 交换 (i,j] 和 (j,k]
    int port;
    float gain, priority;
};

constexpr int limit=32, branches=4;
struct State {
    Route route;
    Move todo[branches];
    float gain;
    int port;
} nodes[limit];
float temperature, pressure;
int radius, thin;
int marked[N], stamp;
int parentID, branchCount;
Move closure;
float endGain;
bool warm;
inline float weight(int x,int y) {return w[x][y]-(reference[x]==y?pressure:0.f);}
inline ll charge(const Route& t,int i,int j,int k) {
    return 1LL*(t.u[k]-t.u[j])*(t.v[j]-t.v[i])-1LL*(t.v[k]-t.v[j])*(t.u[j]-t.u[i]);
}
void apply(Route& t,Move p) {
    int i=p.i,j=p.j,k=p.k;
    int a=t.a[i],b=t.a[i+1],c=t.a[j],d=t.a[j+1],e=t.a[k],f=t.a[k+1];
    t.g+=S[a][d]+S[e][b]+S[c][f]-S[a][b]-S[c][d]-S[e][f];
    t.e+=R[a][d]+R[e][b]+R[c][f]-R[a][b]-R[c][d]-R[e][f];
    t.c+=charge(t,i,j,k);
    if(!warm) ban[a][b]=ban[c][d]=ban[e][f]=batch;
    rotate(t.a+i+1,t.a+j+1,t.a+k+1);
    t.rebuild(i+1,k);
}
int endParent;
inline void candidate(int i,int j,int k) {
    const State& state=nodes[parentID];
    const Route& t=state.route;
    int a=t.a[i],b=t.a[i+1],c=t.a[j],d=t.a[j+1],e=t.a[k],f=t.a[k+1];
    float gain=state.gain+weight(a,d)+weight(e,b)+weight(c,f)-weight(a,b)-weight(c,d)-weight(e,f)
        -float(charge(t,i,j,k)*cPrice*lambda);
    float value=gain+(warm?gumbel()*temperature:0.f);
    // 撤销先前切口仅允许严格改善起点时闭合，避免退火把原路返回算作成功。
    bool undo=ban[a][d]==batch || ban[e][b]==batch || ban[c][f]==batch;
    if(value>endGain && (warm || !undo || gain>1e-5f)) {
        endGain=value; endParent=parentID; closure={i,j,k,0,gain,value};
    }
    if(warm) return;
    float u=potential[a][d],v=potential[e][b],z=potential[c][f];
    int port=a;
    if(v>u) u=v,port=e;
    if(z>u) u=z,port=c;
    float key=gain+.915f*u+temperature*gumbel();
    Move* fork=nodes[parentID].todo;
    if(key<=fork[branchCount-1].priority || undo) return;
    int l=branchCount-1;
    while(l && key>fork[l-1].priority) fork[l]=fork[l-1],--l;
    fork[l]={i,j,k,port,gain,key};
}

// 依次扩展一块，给所有直接后继染色，另一块遇到第一处交叉依赖即可停止。
// 反向扫描把前驱当后继，左右时间窗也对换。
template<bool rev,bool middle>
void expand(int root) {
    const Route& t=nodes[parentID].route;
    int slack=n; ++stamp;
    int count=rev?root:n-root;
    if(middle) count=root;
    for(int q=1;q<=count;q++) {
        int p=middle?root-q+1:rev?root-q+1:root+q;
        int x=t.a[p];
        slack=min(slack,rev?p-L[x]:H[x]-p);
        if(!slack) break;
        for(int y:rev?in[x]:out[x]) marked[y]=stamp;
        int cap=middle?n-root:count-q;
        cap=min({cap,slack,q<=thin?n:(q<=radius?radius:thin)});
        for(int r=1;r<=cap;r++) {
            int z=middle?root+r:rev?root-q-r+1:root+q+r;
            int y=t.a[z];
            if((rev?H[y]-z:z-L[y])<q || marked[y]==stamp) break;
            if(middle) candidate(root-q,root,root+r);
            else if(rev) candidate(root-q-r,root-q,root);
            else candidate(root,root+q,root+q+r);
        }
        if(q>=radius && !thin) break;
    }
}
void enumerate(int id) {
    parentID=id;
    State& st=nodes[id];
    int h=st.port?st.route.pos[st.port]:0;
    for(auto& e:st.todo) e.priority=neg;
    expand<false,false>(h);
    expand<true,false>(h);
    expand<false,true>(h);
}

bool tree(int h,int depth) {
    ++batch;
    nodes[0].route=cur;
    nodes[0].port=cur.a[h];
    nodes[0].gain=0;
    endGain=neg;
    float hurdle=warm?gumbel()*temperature:logf(uniform01())*temperature;
    for(int d=0;d<depth;d++) {
        enumerate(d);
        if(endGain>hurdle || d+1==depth) break;
        int par=-1;
        float key=neg;
        for(int i=0;i<=d;i++) if(nodes[i].todo[0].priority>key)
            key=nodes[i].todo[0].priority,par=i;
        if(par<0) break;
        State& t=nodes[par];
        Move p=t.todo[0];
        for(int i=1;i<branchCount;i++) t.todo[i-1]=t.todo[i];
        t.todo[branchCount-1].priority=neg;
        State& child=nodes[d+1];
        child.route=t.route;
        apply(child.route,p);
        child.gain=p.gain; child.port=p.port;
        keep(child.route);
    }
    if(endGain<=hurdle) return false;
    cur=nodes[endParent].route;
    apply(cur,closure);
    keep(cur); return true;
}

// 两个相隔较远的槽交换持有任务。任务可在接收端继续滑移，
// 两个滑移区间不相邻时，费用与接缝增量可独立最优化。
struct Bid {int pos; float v;};
Bid receive(int p,int x,int d,int low,int high) {
    auto& t=cur;
    int a=t.a[p-1], y=t.a[p], b=t.a[p+1];
    float base=-weight(a,y)-weight(y,b);
    Bid bid={p,neg};
    if(p>=L[x] && p<=H[x])
        bid.v=base+weight(a,x)+weight(x,b)+temperature*gumbel()*.62f;
    base+=weight(a,b);
    low=max({p-d,low,L[x]}); high=min({p+d,high,H[x]});
    for(int q=p-1;q>=low;q--) {
        int u=t.a[q-1],v=t.a[q];
        if(H[v]<=q) break;
        ll dc=1LL*O[x]*(t.v[p-1]-t.v[q-1])-1LL*P[x]*(t.u[p-1]-t.u[q-1]);
        float val=base+weight(u,x)+weight(x,v)-weight(u,v)-float(dc*cPrice*lambda)+temperature*gumbel()*.62f;
        if(q<=high && val>bid.v) bid={q,val};
    }
    for(int q=p+1;q<=high;q++) {
        int u=t.a[q],v=t.a[q+1];
        if(L[u]>=q) break;
        ll dc=1LL*P[x]*(t.u[q]-t.u[p])-1LL*O[x]*(t.v[q]-t.v[p]);
        float val=base+weight(u,x)+weight(x,v)-weight(u,v)-float(dc*cPrice*lambda)+temperature*gumbel()*.62f;
        if(q>=low && val>bid.v) bid={q,val};
    }
    return bid;
}
bool transfer(int root,int reach) {
    int a=0,b=0,u=0,v=0;
    float high=temperature*gumbel();
    auto* order=cur.a;
    if(L[order[root]]==H[order[root]]) return false;
    for(int h=1;h<=n;h++) {
        int i=min(h,root),j=max(h,root);
        if(j-i<2) continue;
        int x=order[i],y=order[j],d=min(reach,(j-i-2)/2);
        if(H[x]<j-d || L[y]>i+d) continue;
        int r=n+1,l=0;
        for(int z:out[x]) r=min(r,cur.pos[z]);
        if(r<=j) continue;
        for(int z:in[y]) l=max(l,cur.pos[z]);
        if(l>=i) continue;
        Bid first=receive(i,y,d,l+1,n), second=receive(j,x,d,1,r-1);
        ll du=cur.u[j-1]-cur.u[i],dv=cur.v[j-1]-cur.v[i];
        ll delta=O[y]*(dv+P[x])-O[x]*(dv+P[y])+du*(P[x]-P[y]);
        float val=first.v+second.v-float(delta*cPrice*lambda);
        if(val>high) high=val,a=i,b=j,u=first.pos,v=second.pos;
    }
    if(!a) return false;
    swap(order[a],order[b]);
    slide(cur,a,u); slide(cur,b,v);
    cur.count(); keep(cur);
    return true;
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

void run(double until,bool repair) {
    repairing=repair;
    cur=repair?cheap:best;
    lambda=1;
    double begin=seconds();
    if(begin>=until) return;
    price(cur);
    int priceG=cur.g;
    double last=seconds();
    int changed=0, tries=0, runLength=0;
    double tempFactor=1;
    while(seconds()<until) {
        double f=(seconds()-begin)/(until-begin);
        if(repair && record>=0) return;
        if(seconds()-last>.25 && abs(cur.g-priceG)>.01*max(priceG,1)) {
            price(cur); priceG=cur.g; last=seconds();
        }
        warm=f<.18;
        int rounds=warm?320:(f<.61?1450:500);
        if(!warm && (f>.61 || cur.c>B+1e-3*B || (++runLength%5==0)))
            cur=repair?cheap:best;
        for(int i=0;i<=n;i++) reference[cur.a[i]]=cur.a[i+1];
        float jitter=.04f+uniform01()*.26f;
        for(int turn=0;turn<rounds;turn++) {
            if(!(turn&31)) {
                if(seconds()>until) return;
                if(repair && record>=0) return;
                if(!repair) {
                    double over=(double(cur.c)-B)/max(1.,double(B-cheap.c));
                    lambda=clamp(lambda*exp(clamp(over*.22,-.13,.16)),1.,5000.);
                }
            }
            float phase=float(turn)/rounds;
            int h=pick(n+1);
            if(warm) {
                pressure=0;
                temperature=repair?float(.36*exp(-f*17)):float(.50*exp(-f*15)*tempFactor);
                radius=12+pick(10); thin=pick(7)==0?2:0;
                branchCount=1;
            } else {
                pressure=jitter*max(0.f,1.2f-2.5f*phase);
                temperature=(.105f+.075f*uniform01())*max(.07f,min(1.f,1.75f-1.8f*phase));
                radius=9+pick(9); thin=pick(13)==0?2:0;
                branchCount=4;
                if(pick(5)) {
                    float weak=-1e9;
                    for(int test=0;test<6;test++) {
                        int k=pick(n+1),x=cur.a[k],y=cur.a[k+1];
                        float val=potential[x][y]+(reference[x]!=y?.3f:0.f)+gumbel()*.21f;
                        if(val>weak) weak=val,h=k;
                    }
                }
            }
            bool did;
            if(pick(100)<(fixedCount?17:3))
                did=transfer(1+pick(n),pick(9));
            else did=tree(h,warm?1:8+int(phase*12));
#ifdef CHECK
            if(did && (!legal(cur) || (record>=0 && !legal(best)))) abort();
#endif
            if(warm) {
                changed+=did;
                if(++tries==256) {
                    double target=.60*exp(-f*15)+.028;
                    tempFactor=clamp(tempFactor*exp((target-changed/256.)*.22),.35,2.);
                    changed=tries=0;
                }
            }
        }
    }
}

int main() {
    input();
    if(n<=10) exact(1,c0,0,{});
    else {
        for(int mode=0;mode<8;mode++) for(int r=0;r<2;r++) construct(r,mode);
        if(fixedCount<n) {
            double limitTime=min(4.48,.50+.046*n);
            if(record<0) run(limitTime,true);
            if(record>=0) run(limitTime,false);
        }
    }
    Route& ans=record<0 || !legal(best)?cheap:best;
    for(int i=1;i<=n;i++) printf("%d%c",ans.a[i],i==n?'\n':' ');
}
