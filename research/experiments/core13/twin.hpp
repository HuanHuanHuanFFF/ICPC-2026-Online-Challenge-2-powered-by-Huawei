// Simultaneous left and right rotations around an immovable boundary.
// Only their new common edge couples the two optimizations. We perturb the
// two halves, not every combination, then join using the new endpoints.
namespace twin {
struct Arm { int cut,outer,x; float score; };
Arm first[N],second[N];
float tile[N][N],jit[32768],temperature,beta;
int blocker[N],ref;
int hits;
void price() {
    ref=max(1,cur.quality);
    const float risk=ref*2.e-9f;
    for(int i=0;i<=n;++i)
        for(int j=0;j<=n;++j)tile[i][j]=.001f*edge[i][j].gain-risk*edge[i][j].risk;
    beta=float(.001*ref/budget);
}
inline float gumbel() {return temperature*jit[rnd(32768)];}
template<bool left>
inline int half(int t,int radius,int cap,Arm *out) {
    const auto &p=cur.a;
    auto at=[&](int side){return left?t+1-side:t+side;};
    auto arc=[&](int i,int j){
        return left?tile[p[at(j)]][p[at(i)]]:tile[p[at(i)]][p[at(j)]];
    };
    int span=min(radius,left?t:n-t), room=span, scan=0, count=1;
    out[0]={t,t,p[at(1)],gumbel()};
    for(int u=1;u<span && u<=cap;++u) {
        int j=at(u),x=p[j];
        room=min(room,left?j-lo[x]:hi[x]-j);
        if(room==0)break;
        int split=left?t-u:t+u;
        ll o=sumLen[split]-sumLen[t],h=sumPrice[split]-sumPrice[t];
        int last=min(span,u+room),take=0;
        float high=-1.e30f;
        for(int k=u+1;k<=last;++k) {
            int i=at(k),v=p[i];
            if(left?i+u>hi[v]:i-u<lo[v])break;
            if(k>scan) {
                int bound=k;
                if constexpr(left) {
                    for(int y:succ[v])if(pos[y]<=t)bound=min(bound,t+1-pos[y]);
                } else {
                    for(int y:pred[v])if(pos[y]>t)bound=min(bound,pos[y]-t);
                }
                blocker[k]=bound;
                scan=k;
            }
            if(blocker[k]<=u)break;
            int end=left?i-1:i;
            ll cost=o*(sumPrice[end]-sumPrice[split])-h*(sumLen[end]-sumLen[split]);
            if(!left)cost=-cost;
            float z=arc(k,1)+arc(u,k+1)-arc(k,k+1)-beta*cost+gumbel();
            if(z>high)high=z,take=k;
        }
        if(take)out[count++]={split,left?t-take:t+take,p[at(u+1)],high-arc(u,u+1)};
    }
    return count;
}

inline void draw(int t,int r,int cap){
    const auto &a=cur.a;
    if(lo[a[t]]==t && hi[a[t+1]]==t+1)return;
    int A=half<true>(t,r,cap,first);
    int B=half<false>(t,r,cap,second);
    if(A+B==2)return;
    float top=-1.e30f;
    int ai=0,bi=0;
    for(int i=0;i<A;++i){
        const Arm &u=first[i];
        for(int j=0;j<B;++j){
#ifdef TWIN_ONE
            if(i&&j)break;
#endif
            const Arm &v=second[j];
            float z=u.score+v.score+tile[u.x][v.x];
            if(z>top)top=z,ai=i,bi=j;
        }
    }
    if(!ai&&!bi)return;
    auto [b,l,x,lv]=first[ai];
    auto [c,h,y,rv]=second[bi];
    auto rotation=[](int i,int j,int k) {
        return (sumLen[k]-sumLen[j])*(sumPrice[j]-sumPrice[i])
              -(sumPrice[k]-sumPrice[j])*(sumLen[j]-sumLen[i]);
    };
    ll dc=rotation(l,b,t)+rotation(t,c,h);
    if(cur.cost+dc>budget)return;
    int g=0,s=0;
    auto diff=[&](int u,int v,int i,int j) {
        g+=edge[a[i]][a[j]].gain-edge[a[u]][a[v]].gain;
        s+=edge[a[i]][a[j]].risk-edge[a[u]][a[v]].risk;
    };
    diff(t,t+1,b,c+1);
    if(ai){
        diff(l,l+1,l,b+1);
        diff(b,b+1,t,l+1);
    }
    if(bi){
        diff(c,c+1,c,h+1);
        diff(h,h+1,h,t+1);
    }
    int *p=cur.a.data()+1;
    if(ai)rotate(p+l,p+b,p+t);
    if(bi)rotate(p+t,p+c,p+h);
    cur.cost+=dc;
    cur.quality+=g;
    cur.risk+=s;
    refresh(l+1,h);
    ++hits;
#ifdef TWIN_VERIFY
    Route check=cur;check.measure();
    assert(check.cost==cur.cost && check.quality==cur.quality && check.risk==cur.risk);
    for(int i=1;i<=n;++i){
        int u=a[i];
        assert(lo[u]<=i && hi[u]>=i && pos[u]==i);
        for(int v:pred[u])assert(pos[v]<i);
    }
#endif
    record(cur);
}
void run(double until) {
    cur=best;
    refresh(1,n);
    for(int i=0;i<32768;++i)jit[i]=float(-log(-log((i+.5)/32768.)));
    price();
    int spread=0;
    for(int i=1;i<=n;++i)spread+=hi[i]-lo[i];
    const double openness=spread/double(n*n);
    double start=elapsed(),offset=0;
    hits=0;
    int samples=0;
    for(double now=start;now<until;now=elapsed()){
        double t=(now-start)/(until-start);
        if(abs(ref-cur.quality)>.009*max(1,cur.quality)) price();
        if(samples>=4096){
            double target=(.28+.20*openness)*exp(-3.8*t);
            offset=clamp(offset*.975+clamp(log(target*samples/(hits+.1))*.11,-.11,.11),-1.3,1.);
            hits=samples=0;
        }
        temperature=float(12.5*exp(-1.9*t+offset));
        for(int q=0;q<128;++q){
            int j=1+rnd(n-1),v=rnd(20);
            int r=v<5?5:v<11?11:v<16?22:v<19?40:85;
            draw(j,r,v>=16 && rnd(2)?5:r);
        }
        samples+=128;
    }
}
}
