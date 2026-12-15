// CF2291A | B13 Loom | C++23
// Search in two different projections of the lattice of DAG ideals.
#include <algorithm>
#include <array>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std;
using i64=long long;
using u64=uint64_t;
using Clock=chrono::steady_clock;
const auto origin=Clock::now();
double elapsed(){return chrono::duration<double>(Clock::now()-origin).count();}
double limit=4.71;
u64 seed=8564834453377ULL;
inline unsigned random32(){
    seed^=seed<<7;seed^=seed>>9;return unsigned(seed);
}
inline int rn(int n){return u64(random32())*n>>32;}
inline double uni(){return (random32()+.5)*0x1p-32;}
inline u64 key(){u64 x=random32();return (x<<32)|random32();}

struct Reader{
    char buf[1<<16];
    int i=0,n=0;
    inline int gc(){
        if(i==n){i=0;n=fread(buf,1,sizeof buf,stdin);if(!n)return -1;}
        return buf[i++];
    }
    i64 integer(){
        int c;do c=gc();while(c>=0&&c<=32);
        i64 x=0;
        while(c>='0'&&c<='9')x=x*10+c-'0',c=gc();
        return x;
    }
    double real(){
        int c;do c=gc();while(c>=0&&c<=32);
        int sign=1;
        if(c=='-')sign=-1,c=gc();
        double x=0,k=1;
        while(c>='0'&&c<='9')x=x*10+c-'0',c=gc();
        if(c=='.'){
            c=gc();
            while(c>='0'&&c<='9')x=x*10+c-'0',k*=10,c=gc();
        }
        if(c=='e'||c=='E'){
            int e=0,sgn=1;c=gc();
            if(c=='-'||c=='+')sgn=c=='-'?-1:1,c=gc();
            while(c>='0'&&c<='9')e=e*10+c-'0',c=gc();
            x*=pow(10.,e*sgn);
        }
        return sign*x/k;
    }
} input;
constexpr int N=506;
using Arr=array<int,N>;
int n,m,initial,O[N],P[N],X[N],lo[N],hi[N];
i64 budget;
double Q,gain[N][N],risk[N][N];
vector<int> pred[N],succ[N];
void readInput(){
    n=input.integer();initial=input.integer();budget=input.integer();
    for(int i=1;i<=n;++i){
        Q+=input.real();O[i]=input.integer();P[i]=input.integer();X[i]=input.integer();
    }
    for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)gain[i][j]=input.real();
    for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)risk[i][j]=input.real();
    m=input.integer();
    for(int i=0;i<m;++i){
        int u=input.integer(),v=input.integer();
        succ[u].push_back(v);pred[v].push_back(u);
    }
    Arr deg,topo;
    int t=0;
    for(int i=1;i<=n;++i){
        lo[i]=input.integer();hi[i]=input.integer();
        if(!(deg[i]=pred[i].size()))topo[++t]=i;
    }
    for(int i=1;i<=n;++i){
        int u=topo[i];
        for(int v:succ[u]){
            lo[v]=max(lo[v],lo[u]+1);
            if(!--deg[v])topo[++t]=v;
        }
    }
    for(int i=n;i>=1;--i)for(int v:succ[topo[i]])hi[topo[i]]=min(hi[topo[i]],hi[v]-1);
}

struct Sol{
    Arr a{};
    i64 cost=0;
    double g=0,r=0,val=-1e100;
    void eval(){
        i64 ctx=initial;
        cost=0;g=r=0;
        for(int t=1;t<=n;++t){
            int u=a[t-1],v=a[t];
            cost+=ctx*P[v]+i64(O[v])*X[v];
            ctx+=O[v];
            g+=gain[u][v];r+=risk[u][v];
        }
        val=log(max(1e-100,Q+g))-.002*r-double(cost)/max<i64>(budget,1);
    }
    double points()const{return 100*exp(val)/max(1.,Q+100*(n-1));}
} cur,best,cheap;
void save(){
#ifdef LOCAL
    bool seen[N]={};
    for(int i=1;i<=n;++i){
        int u=cur.a[i];
        if(u<1||u>n||seen[u]||lo[u]>i||hi[u]<i)abort();
        for(int v:pred[u])if(!seen[v])abort();
        seen[u]=true;
    }
#endif
    if(cur.cost<cheap.cost)cheap=cur;
    if(cur.cost<=budget&&cur.val>best.val+1e-13)best=cur;
}

void exactTiny(int t,unsigned done){
    if(t>n){cur.eval();save();return;}
    for(int u=1;u<=n;++u)if(!(done>>u&1)&&lo[u]<=t&&hi[u]>=t){
        bool ok=true;
        for(int v:pred[u])if(!(done>>v&1))ok=false;
        if(ok){cur.a[t]=u;exactTiny(t+1,done|(1u<<u));}
    }
}

// The propagated release/deadline order makes interval EDF topological.
// A ready source with deadline no later than the first saturated horizon
// preserves all suffix Hall inequalities after it takes the present slot.
int construct(int method){
    Arr cnt{},deg;
    double avgO=0,avgP=0;
    for(int u=1;u<=n;++u){
        ++cnt[hi[u]];deg[u]=pred[u].size();
        avgO+=O[u];avgP+=P[u];
    }
    avgO/=n;avgP/=n;
    int options=0;
    for(int t=1;t<=n;++t){
        int j=t,k=cnt[t];
        while(k<j-t+1)k+=cnt[++j];
        int pick=0,prev=cur.a[t-1];
        double mx=-1e100;
        for(int v=1;v<=n;++v)if(!deg[v]&&lo[v]<=t&&hi[v]<=j){
            ++options;
            double z=(P[v]*avgO-avgP*O[v])*n*n/max<i64>(budget,1);
            if(method==0)z+=.95*(gain[prev][v]*n/(Q+80*n)-.002*n*risk[prev][v]);
            if(method==2)z=-double(O[v])/P[v];
            if(method>2)z+=.15*uni()+.04*succ[v].size();
            if(z>mx)mx=z,pick=v;
        }
        deg[pick]=-1;--cnt[hi[pick]];
        for(int v:succ[pick])--deg[v];
        cur.a[t]=pick;
    }
    cur.eval();save();
    return options;
}

// Exact minimum-cost ideal DP for a small instance with no budget witness.
void subsetCost(){
    const int full=(1<<n)-1;
    vector<i64> dp(full+1,1LL<<62);
    vector<int> total(full+1);
    vector<unsigned char> last(full+1);
    int pre[24]={},ok[24]={};
    for(int v=1;v<=n;++v){
        for(int u:pred[v])pre[v]|=1<<(u-1);
        for(int k=lo[v];k<=hi[v];++k)ok[k]|=1<<(v-1);
    }
    dp[0]=0;
    for(int s=0;s<full;++s)if(dp[s]<(1LL<<61)){
        int t=popcount(unsigned(s))+1;
        for(int a=ok[t]&~s;a;a&=a-1){
            int v=countr_zero(unsigned(a))+1;
            if(pre[v]&~s)continue;
            int y=s|(a&-a);
            i64 z=dp[s]+i64(total[s])*P[v];
            if(z<dp[y])dp[y]=z,total[y]=total[s]+O[v],last[y]=v;
        }
    }
    for(int t=n,s=full;t>0;--t){
        int v=last[s];cur.a[t]=v;s^=1<<(v-1);
    }
    cur.eval();save();
}

// Units are n times log-score. The gain term uses a refreshed tangent;
// actual cost, budget and true score are always recomputed on the path.
double price,basePrice,edgeMean,edgeSd;
float E[N][N],ET[N][N];
void refresh(bool repair){
    double scale=n/max(Q+cur.g,1.);
    for(int u=1;u<=n;++u)for(int v=1;v<=n;++v)
        E[u][v]=ET[v][u]=repair?0.f:float(scale*gain[u][v]-.002*n*risk[u][v]);
    edgeMean=edgeSd=0;
    for(int i=1;i<n;++i){
        double z=E[cur.a[i]][cur.a[i+1]];
        edgeMean+=z;edgeSd+=z*z;
    }
    edgeMean/=n-1;edgeSd=sqrt(max(1e-10,edgeSd/(n-1)-edgeMean*edgeMean));
}

// Track prefix lengths determine the entire chosen set, even if cars
// have different lengths. Only the last track is extra DP state.
struct Car{int start,end,first,last,pin,cumO,ticks,lb,ub;};
struct Track{
    Car x[N];
    int k,len,where[N];
    void init(){k=len=0;x[0]={};}
    inline void add(int a,int b,int s,int *id){
        int p=0,o=0,l=1,h=n;
        ++k;
        for(int i=a;i<=b;++i){
            int u=cur.a[i];p+=P[u];o+=O[u];
            l=max(l,lo[u]-(i-a));h=min(h,hi[u]-(i-a));
            id[u]=s*k;where[++len]=k;
        }
        x[k]={a,b,cur.a[a],cur.a[b],p,x[k-1].cumO+o,len,l,h};
    }
};
struct Grid{
    Track A,D;
    int id[N],L[N],H[N];
    void make(double bias,double cut,bool carrier,double linked){
        A.init();D.init();
        for(int a=1,b;a<=n;a=b+1){
            bool take=uni()<bias;
            int u=cur.a[a];
            b=a;
            if(linked){
                if(!pred[u].empty()&&uni()<linked)take=id[pred[u][rn(pred[u].size())]]>0;
            }else if(!carrier||take){
                while(b<n&&uni()>cut)++b;
            }
            if(take)A.add(a,b,1,id);else D.add(a,b,-1,id);
        }
    }
    // L[i] <= #D before A[i] <= H[i]. Windows on either track turn
    // into order edges between tracks, hence monotone row bounds.
    bool trim(int band=N){
        int a=A.k,b=D.k;
        if(!a||!b)return false;
        for(int i=1;i<=a;++i){
            int z=1+A.x[i-1].ticks;
            int x=A.x[i].lb-z,y=A.x[i].ub-z;
            L[i]=x>0?D.where[x]:0;
            H[i]=y<D.len?D.where[y+1]-1:b;
            if(band<b){
                int t=A.x[i].start-z,j=t?D.where[t]:0;
                L[i]=max(L[i],j-band);H[i]=min(H[i],j+band);
            }
        }
        for(int j=1;j<=b;++j){
            int z=1+D.x[j-1].ticks;
            int x=D.x[j].lb-z,y=D.x[j].ub-z;
            if(x>0){int i=A.where[x];H[i]=min(H[i],j-1);}
            if(y<A.len){int i=A.where[y+1];L[i]=max(L[i],j);}
        }
        for(int i=1;i<=a;++i){
            for(int k=A.x[i].start;k<=A.x[i].end;++k){
                int u=cur.a[k];
                for(int v:pred[u])L[i]=max(L[i],-id[v]);
                for(int v:succ[u])if(id[v]<0)H[i]=min(H[i],-id[v]-1);
            }
        }
        L[0]=H[0]=0;L[a+1]=H[a+1]=b;
        for(int i=2;i<=a;++i)L[i]=max(L[i],L[i-1]);
        int width=0;
        for(int i=a;i>=1;--i){
            H[i]=min(H[i],H[i+1]);width+=H[i]-L[i];
        }
        A.x[a+1]={};
        return width>0;
    }
} grid;

// A fixed position cuts a two-track grid in two. Project it out,
// allowing both tracks to cross it. Equal-size cars travel on a tape
// of open slots. Frozen interactions become unary slot costs.
struct Tape{
    int pos[N],rank[N],orig[N],d,k;
    struct Slot{int left,right;double fO,fP;} s[N];
    bool make(double open,double bias,int size){
        auto &[A,D,id,L,H]=grid;
        d=size;k=0;A.init();D.init();
        fill(id+1,id+n+1,0);
        int sumO=0,sumP=0;
        for(int i=1;i<=n;++i)orig[cur.a[i]]=i;
        for(int i=1;i<=n;){
            bool free=i+d-1<=n&&uni()<open;
            for(int j=i;free&&j<i+d;++j){
                int u=cur.a[j];free=lo[u]!=hi[u];
            }
            if(free){
                pos[++k]=i;
                if(uni()<bias)A.add(i,i+d-1,1,id);else D.add(i,i+d-1,-1,id);
                s[k]={0,0,double(sumO),double(sumP)};
                for(int j=0;j<d;++j)rank[i++]=k;
            }else{
                int u=cur.a[i];sumO+=O[u];sumP+=P[u];
                rank[i++]=k;
            }
        }
        if(!A.k||!D.k)return false;
        for(int i=1;i<=k;++i){
            int x=pos[i];
            s[i].left=i==1||x!=pos[i-1]+d?cur.a[x-1]:-1;
            s[i].right=i==k||x+d!=pos[i+1]?cur.a[x+d]:0;
        }
        s[k+1]={0,0,0,0};
        for(Track *t:{&A,&D}){
            t->len=t->k;
            for(int i=1;i<=t->k;++i){
                Car &x=t->x[i];x.ticks=i;t->where[i]=i;
                int lb=x.lb,ub=x.ub;
                for(int j=x.start;j<=x.end;++j){
                    int u=cur.a[j];
                    for(int v:pred[u])if(!id[v])lb=max(lb,orig[v]+1);
                    for(int v:succ[u])if(!id[v])ub=min(ub,orig[v]-d);
                }
                x.lb=rank[lb-1]+1;x.ub=rank[ub];
            }
        }
        return grid.trim();
    }
} tape;

// Log-sum-exp transfer with a compact signed logistic traceback.
// At T=0 this is max-plus. Only cross-track pair costs are variable.
struct Gibbs{
    static constexpr int lim=4096;
    double soft[lim+1],T,inv;
    unsigned logistic[lim+1];
    struct Back{short up,left;};
    Back trace[N][N];
    void init(){
        for(int i=0;i<lim;++i){
            double d=exp(-i/256.);
            soft[i]=log1p(d);logistic[i]=unsigned(4294967296.*(d/(d+1)));
        }
    }
    inline double combine(double x,double y,short &which){
        double d=x-y;
        int i=lim;
        if(abs(d)<16*T)i=int(abs(d)*inv+.5);
        which=d>=0?i+1:-i-1;
        return max(x,y)+soft[i]*T;
    }
    inline bool second(int x){return (x<0)^(random32()<logistic[abs(x)-1]);}
    template<bool projected>
    int run(Sol &s,double temp){
        T=temp;inv=256/max(T,1e-20);
        auto &[A,D,id,L,H]=grid;
        const int a=A.k,b=D.k;
        constexpr double bad=-1e60;
        double U[N];U[0]=0;
        for(int i=1;i<=a+1;++i){
            auto &x=A.x[i];
            const int u=A.x[i-1].last,v=x.first;
            const double straight=E[u][v],coefA=x.pin*price,coefD=A.x[i-1].cumO*price;
            double g=bad;
            int low=L[i-1],high=H[i],prevHigh=H[i-1];
            double f=U[low];
            for(int j=low;j<=high;++j){
                auto &y=D.x[j];
                if(j>=L[i]){
                    if constexpr(projected){
                        auto &z=tape.s[i+j];
                        double shift=E[x.last][z.right]-coefA*(y.cumO+z.fO)+price*z.fP*(x.cumO-A.x[i-1].cumO);
                        if(i==a+1)shift=0;
                        double e1=z.left<0?straight:E[z.left][v];
                        double e2=z.left<0?E[y.last][v]:e1;
                        U[j]=combine(f+e1,g+e2,trace[i][j].up)+shift;
                    }else U[j]=combine(f+straight,g+E[y.last][v],trace[i][j].up)-coefA*y.cumO;
                }
                if(j<high){
                    auto &z=D.x[j+1];
                    if constexpr(projected){
                        auto &t=tape.s[i+j];
                        double shift=E[z.last][t.right]-price*((A.x[i-1].cumO+t.fO)*z.pin-t.fP*(z.cumO-y.cumO));
                        double e1=t.left<0?E[u][z.first]:E[t.left][z.first];
                        double e2=t.left<0?E[y.last][z.first]:e1;
                        g=combine(f+e1,g+e2,trace[i-1][j+1].left)+shift;
                    }else g=combine(f+E[u][z.first],g+E[y.last][z.first],trace[i-1][j+1].left)-coefD*z.pin;
                    f=j<prevHigh?U[j+1]:bad;
                }
            }
        }
        int i=a,j=b,k=n,changed=0;
        bool alongD=second(trace[a+1][b].up);
        while(i||j){
            Car &x=alongD?D.x[j]:A.x[i];
            bool next=second(alongD?trace[i][j].left:trace[i][j].up);
            if constexpr(projected){
                k=tape.pos[i+j]+tape.d-1;
                changed+=k!=x.end;
            }else changed+=cur.a[x.end+1]!=s.a[k+1];
            for(int t=x.end;t>=x.start;--t)s.a[k--]=cur.a[t];
            if(alongD)--j;else --i;
            alongD=next;
        }
        return changed+(!projected&&s.a[1]!=cur.a[1]);
    }
} loom;

// A second, independent projection. Store the first missing car f and
// the subset already used in [f,f+width). The last car is also needed.
// Compete within hash buckets and protect the best prefix that has
// closed every hole, so a search can rejoin or restart at every layer.
struct Frontier{
    static constexpr int cap=512;
    struct Part{
        int x,y,first,last,o,p,lb,ub;
        u64 req;
        double edge;
    } car[N];
    struct State{u64 mask;double val;int base,last,pos,prev;} layers[2][cap+1];
    struct Link{short prev,last;} trace[N][cap+1];
    int index[N],count;
    u64 salt[N],extra[N];
    double head[N],tail[N];
    float (*W)[N];
    bool rev;
    int at(int i)const{return rev?n+1-i:i;}
    void partition(int width,double cut,double tilt,double dual){
        count=0;
        for(int i=1,j;i<=n;i=j+1){
            j=i;
            while(j<n){
                double z=edgeMean-W[cur.a[at(j)]][cur.a[at(j+1)]];
                if(uni()<cut*max(.15,1+tilt*z/edgeSd))break;
                ++j;
            }
            Part &c=car[++count];
            c={i,j,cur.a[at(i)],cur.a[at(j)],0,0,1,n,0,0};
            for(int k=i;k<=j;++k){
                int u=cur.a[at(k)];index[u]=count;
                c.o+=rev?P[u]:O[u];c.p+=rev?O[u]:P[u];
                c.lb=max(c.lb,(rev?n+1-hi[u]:lo[u])-(k-i));
                c.ub=min(c.ub,(rev?n+1-lo[u]:hi[u])-(k-i));
            }
            for(int k=i;k<=j;++k)for(int u:(rev?succ:pred)[cur.a[at(k)]]){
                int dist=count-index[u];if(dist&&dist<64)c.req|=1ULL<<(63-dist);
            }
        }
        car[count+1]={n+1,n+1,0,0,0,0,n+1,n+1,0,0};
        double sum=0,sq=0;
        for(int i=1;i<count;++i){
            double e=car[i].edge=W[car[i].last][car[i+1].first];
            sum+=e;sq+=e*e;
        }
        int pairs=max(1,count-1);
        double mean=sum/pairs,sd=sqrt(max(1e-12,sq/pairs-mean*mean));
        double gamma=mean+(.22-1.67*uni())*sd;
        for(int i=0;i<=count+1;++i){
            salt[i]=key();extra[i]=key();head[i]=gamma;tail[i]=0;
        }
        if(dual>0){
            for(int i=1;i<=count;++i)head[i]=tail[i]=0;
            int delta=min(width,17);
            for(int i=1;i<=count;++i)for(int j=max(1,i-delta);j<=min(count,i+delta);++j)if(i!=j){
                if(car[i].lb+car[i].y-car[i].x+1>car[j].ub)continue;
                double v=W[car[i].last][car[j].first]-(mean-2*sd);
                head[j]=max(head[j],v);tail[i]=max(tail[i],v);
            }
            double im=0,om=0;
            for(int i=1;i<=count;++i)im+=head[i],om+=tail[i];
            for(int i=1;i<=count;++i){
                head[i]=gamma+dual*(head[i]-im/count);tail[i]=dual*(tail[i]-om/count);
            }
        }
    }
    int run(Sol &out,int bits,int width,double cut,bool repair){
        rev=rn(2);W=rev?ET:E;
        double tilt=cut==1?0:uni()*1.3;
        double dual=!repair&&rn(2)?.35+.6*uni():0.;
        partition(width,cut,tilt,dual);
        if(count<2)return 0;
        double eps=repair?0.:1e-11;
        int b=1<<bits;
        State *p=layers[0],*q=layers[1];
        int active=0,closedIdx=0,depth=0;
        p[0]={0,head[1],1,0,1,0};
        double closed=0;
        u64 mul=key()|1;
        for(int t=1;t<=count;++t){
            for(int i=1;i<=b;++i)q[i].val=-1e60;
            for(int i=0;i<=active;++i){
                const auto &s=p[i];
                if(s.val< -1e50)continue;
                int f=s.base;
                if(car[f].ub<s.pos)continue;
                u64 rem=(~s.mask)&((1ULL<<min(width,count-f+1))-1);
                int prev=car[s.last].last;
                int o=0,h=0;
                for(;rem;rem&=rem-1){
                    int x=countr_zero(rem),y=f+x;
                    u64 bit=1ULL<<x;
                    auto &c=car[y];
                    int np=s.pos+c.y-c.x+1;
                    if(c.lb<=s.pos&&c.ub>=s.pos&&(!x||car[f].ub>=np)
                            && !((c.req>>(63-x))&~s.mask)){
                        // Move y across the still-unselected earlier cars.
                        // Exact cost of the stable completion; approximate
                        // edge potential = intact links + exposed ends.
                        double val=s.val+W[prev][c.first]-price*(double(c.o)*h-double(c.p)*o)-tail[s.last];
                        val-=((~s.mask)&(bit>>1))?car[y-1].edge-tail[y-1]:head[y];
                        if(y<count&&!(s.mask&(bit<<1)))val+=head[y+1]+tail[y]-c.edge;
                        if(y==count)val+=tail[y];
                        u64 mask=s.mask|bit;
                        int advance=countr_zero(~mask),base=f+advance;
                        mask>>=advance;
                        int bucket=int(((mask^salt[base]^extra[y])*mul)>>(64-bits))+1;
                        if(val>q[bucket].val)q[bucket]={mask,val,base,y,np,i};
                    }
                    o+=c.o;h+=c.p;
                }
            }
            q[0]={0,closed+(t<count?tail[t]+head[t+1]-car[t].edge:tail[t]),t+1,t,car[t+1].x,closedIdx};
            trace[t][0]={(short)closedIdx,(short)t};
            closedIdx=0;
            for(int i=1;i<=b;++i)if(q[i].val>-1e50){
                const auto &s=q[i];
                trace[t][i]={(short)s.prev,(short)s.last};
                if(!s.mask){
                    double val=s.val+(t<count?W[car[s.last].last][car[t+1].first]-head[t+1]:0.)-tail[s.last];
                    if(val>closed+eps)closed=val,closedIdx=i;
                }
            }
            depth=t;swap(p,q);active=b;
            if((t&7)==0&&elapsed()>=limit-.004)break;
        }
        if(closed<=eps)return 0;
        int j=closedIdx,z=car[depth].y,res=0;
        for(int t=depth;t>=1;--t){
            auto [a,x]=trace[t][j];
            auto &c=car[x];
            res+=cur.a[at(c.y+1)]!=out.a[at(z+1)];
            for(int i=c.y;i>=c.x;--i)out.a[at(z--)]=cur.a[at(i)];
            j=a;
        }
        return res+(out.a[at(1)]!=cur.a[at(1)]);
    }
} frontier;

// Extra budget search: multiple starts, cold descent in two projections
// and periodic thermal escapes. All incumbents remain topological.
void repairBudget(){
    for(int method=1;method<=7&&cheap.cost>budget;++method)construct(method);
    cur=cheap;
    if(cur.cost<=budget)return;
    if(n<=22){subsetCost();return;}
    price=basePrice;refresh(true);
    for(int cycle=0;cheap.cost>budget&&elapsed()<limit-.01;++cycle){
        cur=cheap;
        double start=cycle?pow(10.,-3.4+2.1*uni()):0.;
        for(int it=0;it<275&&cheap.cost>budget;++it){
            if(elapsed()>=limit-.006)break;
            double temp=it<135?start*(1.-it/135.):0.;
            Sol next=cur;
            int change;
            if(it%60==59){
                change=frontier.run(next,7+rn(2),16+rn(32),uni()<.7?1.:.5,true);
            }else{
                bool proj=uni()<.22;
                if(proj){
                    if(!tape.make(uni()<.5?1.:.5,.15+.35*uni(),1))continue;
                    change=loom.run<true>(next,temp);
                }else{
                    grid.make(.04+.45*uni(),uni()<.7?1:.42,true,uni()<.25?.94:0);
                    if(!grid.trim())continue;
                    change=loom.run<false>(next,temp);
                }
            }
            if(change){
                next.eval();
                if(temp||next.cost<cur.cost)cur=next,save();
            }
        }
    }
    cur=cheap;
}

double beamOverride=-1,projectOverride=-1;
void solve(){
    cheap.cost=1LL<<62;
    if(n<=9){exactTiny(1,0);return;}
    loom.init();basePrice=n/double(max<i64>(budget,1));
    int choices=construct(0);
    if(cur.cost>budget)repairBudget();
    if(best.val< -1e90){best=cheap;return;}
    if(choices==n)return;
    cur=best;
    int fixed=0,links=0;
    for(int u=1;u<=n;++u){
        fixed+=lo[u]==hi[u];
        links+=pred[u].size()==1&&succ[u].size()==1;
    }
    double freedom=min(1.,choices*3./n/n);
    double projRate=fixed?.29+min(.31,2.*fixed/n):.032;
    double linkRate=.025+.21*links*links/n/n;
    double beamShare=.29+.18*freedom;
    if(beamOverride>=0)beamShare=beamOverride;
    if(projectOverride>=0)projRate=projectOverride;
    const double begin=elapsed(),anneal=(limit-begin)*(1-beamShare);
    double T=.045,extra=0;
    int it=0,mx=0,mark=-1;
#ifdef LOCAL
    fprintf(stderr,"now=%.8f cost=%lld choices=%d project=%.3f link=%.3f beam=%.3f\n",
            cur.points(),cur.cost,choices,projRate,linkRate,beamShare);
#endif
    while(anneal>0){
        double rel=(elapsed()-begin)/anneal;
        if(rel>=1)break;
        if(int(20*rel)>mark){
            mark=int(20*rel);
            if(mark==19)cur=best;
            refresh(false);
        }
        ++it;
        bool projected=uni()<projRate;
        if(projected){
            double open=uni()<.42?1:exp(-3.*uni());
            if(!tape.make(open,.12+.38*uni(),uni()<.73?1:2+rn(3)))continue;
        }else{
            bool linked=uni()<linkRate,carrier=uni()<.76;
            double cut=uni()<.42?1:.25+.63*uni();
            double bias=linked||!carrier?.12+.38*uni():.37*exp(-4.5*uni());
            grid.make(bias,cut,carrier,linked?.77+.23*uni():0.);
            int band=!linked&&uni()<.94?int(3.+(1.1+uni())/bias):N;
            if(!grid.trim(band))continue;
        }
        double temp=rel>.95||it<80?0:T;
        price=basePrice*(1+(1.12+.42*freedom)*(1-rel)*(1-rel)+extra);
        Sol next=cur;
        int change=projected?loom.run<true>(next,temp):loom.run<false>(next,temp);
        if(temp>0){
            double target=(.066-.012*freedom)*exp(-4.35*rel);
            int volume=projected?tape.k:min(n,9*grid.A.k);
            T=clamp(T*exp(.19*(target*volume-change)/n),.00002,.7);
        }
        extra*=.997;
        if(!change)continue;
        next.eval();
        if(next.cost>budget){extra=min(250.,extra+.06);continue;}
        if(temp>0||next.val>cur.val+1e-13){
            cur=next;save();mx=max(mx,change);
        }
    }
    cur=best;refresh(false);price=basePrice;
#ifdef LOCAL
    fprintf(stderr,"weave=%.8f time=%.4f\n",cur.points(),elapsed());
#endif
    int beams=0,hits=0;
    while(elapsed()<limit-.005){
        ++beams;
        Sol next=cur;
        double cut=uni()<.27?1.:.23+.57*uni();
        int bits=4+rn(3),width=7+rn(24);
        int change=frontier.run(next,bits,width,cut,false);
        if(change){
            next.eval();
            if(next.cost<=budget&&next.val>cur.val+1e-13){
                cur=next;save();mx=max(mx,change);
                if((++hits&31)==0)refresh(false);
            }
        }
    }
#ifdef LOCAL
    fprintf(stderr,"done it=%d max=%d beams=%d hits=%d score=%.8f time=%.5f\n",it,mx,beams,hits,best.points(),elapsed());
#endif
}
int main(int argc,char **argv){
#ifdef LOCAL
    if(argc>1)limit=atof(argv[1]);
    if(argc>2)seed+=atoll(argv[2]);
    if(argc>3)beamOverride=atof(argv[3]);
    if(argc>4)projectOverride=atof(argv[4]);
#else
    (void)argc;(void)argv;
#endif
    readInput();solve();
    for(int i=1;i<=n;++i)printf("%d%c",best.a[i]," \n"[i==n]);
    return 0;
}
