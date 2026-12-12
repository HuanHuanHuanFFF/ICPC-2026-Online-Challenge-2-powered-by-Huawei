// Remove fixed positions from the moving order, not from the objective.
// Every fixed / mobile interaction becomes a unary function of job and slot.
namespace project {
using twin::Arm;
using twin::tile;
using twin::gumbel;
int slot[N], nfree, idx[N], order[N], at[N], L[N], H[N], join[N];
ll pinnedO[N], pinnedP[N], O[N], P[N];
float unary[N][N];
void reset(int l,int h) {
    for(int i=l;i<=h;++i) {
        int x=order[i]=cur.a[slot[i]];
        at[x]=i;
        O[i]=O[i-1]+len[x];P[i]=P[i-1]+price[x];
    }
}
void price() {
    twin::price();
    for(int i=1;i<=nfree;++i) {
        int s=slot[i];
        for(int q=1;q<=nfree;++q) {
            int x=order[q];
            unary[i][x]=-twin::beta*(pinnedO[i]*::price[x]+pinnedP[i]*len[x])
                +(join[i-1]?0:tile[cur.a[s-1]][x])+(join[i]?0:tile[x][cur.a[s+1]]);
        }
    }
}
bool init() {
    nfree=0;
    fill_n(idx,N,0);fill_n(at,N,0);
    ll o=0,p=0;
    refresh(1,n);
    for(int t=1;t<=n;++t) {
        int x=cur.a[t];
        if(lo[x]==hi[x]){o+=len[x];p+=::price[x];}
        else {
            slot[++nfree]=t;idx[t]=nfree;
            pinnedO[nfree]=o;pinnedP[nfree]=p;
        }
    }
    if(nfree<3)return false;
    slot[nfree+1]=n+1;order[nfree+1]=0;
    reset(1,nfree);
    for(int i=0;i<=nfree;++i) join[i]=slot[i]+1==slot[i+1];
    for(int i=1;i<=nfree;++i){
        int x=order[i],l=lo[x],h=hi[x];
        pinnedP[i]=p-pinnedP[i];
        for(int y:pred[x])if(!at[y])l=max(l,pos[y]+1);
        for(int y:succ[x])if(!at[y])h=min(h,pos[y]-1);
        L[x]=lower_bound(slot+1,slot+nfree+1,l)-slot;
        H[x]=upper_bound(slot+1,slot+nfree+1,h)-slot-1;
    }
    price();
    return true;
}
template<bool left>
int half(int t,int r,Arm *arms){
    auto coord=[&](int d){return left?t+1-d:t+d;};
    auto gap=[&](int d){return left?t-d:t+d;};
    auto w=[&](int i,int j){
        int x=order[coord(i)],y=order[coord(j)];
        return left?tile[y][x]:tile[x][y];
    };
    auto change=[&](int j,int d,bool internal){
        int v=order[coord(j)];
        float a=unary[coord(j+d)][v]-unary[coord(j)][v];
        if(internal)a+=(join[gap(j+d-1)]-join[gap(j-1)])*w(j-1,j);
        return a;
    };
    int stop=min(r,left?t:nfree-t);
    int room=stop,last=0,count=1;
    float movedInner[100]{};
    int reached[100]{};
    arms[0]={t,t,order[coord(1)],gumbel()};
    for(int u=1;u<stop;++u) {
        int i=coord(u),x=order[i],b=gap(u);
        room=min(room,left?i-L[x]:H[x]-i);
        if(!room)break;
        int win=0;
        float high=-1.e30f,movedOuter=0;
        ll o=O[b]-O[t],p=P[b]-P[t];
        for(int k=u+1;k<=min(stop,u+room);++k){
            int j=coord(k),y=order[j],d=gap(k),q=k-u;
            if(left?j+u>H[y]:j-u<L[y])break;
            if(k>last){
                int bound=k;
                if constexpr(left){
                    for(int z:succ[y])if(at[z]&&at[z]<=t)bound=min(bound,t+1-at[z]);
                } else {
                    for(int z:pred[y])if(at[z]>t)bound=min(bound,at[z]-t);
                }
                twin::blocker[k]=bound;last=k;
            }
            if(twin::blocker[k]<=u)break;
            // The inner and outer segments both preserve their arcs, but an
            // arc may disappear behind a pin or reappear at its new position.
            movedOuter+=change(k,-u,k>u+1);
            while(reached[q]<u){
                int v=++reached[q];
                movedInner[q]+=change(v,q,v>1);
            }
            ll dc=o*(P[d]-P[b])-p*(O[d]-O[b]);
            if(!left)dc=-dc;
            float z=movedInner[q]+movedOuter-twin::beta*dc+gumbel()
                    +join[gap(q)]*w(k,1)+join[d]*(w(u,k+1)-w(k,k+1));
            if(z>high)high=z,win=d;
        }
        if(high>-1.e29f)arms[count++]={b,win,order[coord(u+1)],high-join[b]*w(u,u+1)};
    }
    return count;
}
bool step(int t,int r) {
    int a=half<true>(t,r,twin::first),b=half<false>(t,r,twin::second);
    if(a+b==2)return false;
    float bestZ=-1.e30f;int x=0,y=0;
    for(int i=0;i<a;++i)for(int j=0;j<b;++j){
        auto &u=twin::first[i];auto &v=twin::second[j];
        float z=u.score+v.score+join[t]*tile[u.x][v.x];
        if(z>bestZ)x=i,y=j,bestZ=z;
    }
    if(!x&&!y)return false;
    auto &u=twin::first[x];auto &v=twin::second[y];
    int l=u.outer,h=v.outer;
    Route s=cur;
    int next=l;
    auto copyRange=[&](int a,int b) {
        for(int i=a+1;i<=b;++i)s.a[slot[++next]]=order[i];
    };
    copyRange(u.cut,t);copyRange(l,u.cut);
    copyRange(v.cut,h);copyRange(t,v.cut);
    s.measure();
#ifdef TWIN_VERIFY
    assert(rescue13::valid(s));
    double z=bestZ-twin::first[0].score-twin::second[0].score-join[t]*tile[order[t]][order[t+1]];
    double expected=(s.quality-cur.quality)*.001-(s.risk-cur.risk)*2.e-9*twin::ref-(s.cost-cur.cost)*twin::beta;
    if(twin::temperature==0) assert(abs(z-expected)<.05);
#endif
    if(s.cost>budget)return false;
    cur=s;
    record(cur);
    reset(l+1,h);
    return true;
}
void run(double until){
    cur=best;
    if(!init())return;
    for(int i=0;i<32768;++i)twin::jit[i]=float(-log(-log((i+.5)/32768.)));
    double offset=0,start=elapsed();
    int hits=0,tries=0;
    for(double now=start;now<until;now=elapsed()){
        double t=(now-start)/(until-start);
        if(abs(twin::ref-max(1,cur.quality))>.009*max(1,cur.quality))price();
        if(tries>=4096) {
            double target=.32*exp(-3.8*t);
            offset=clamp(offset*.975+clamp(log(target*tries/(hits+.1))*.11,-.11,.11),-1.3,1.);
            tries=hits=0;
        }
        twin::temperature=t>.967?0.f:float(12.5*exp(-1.9*t+offset));
        for(int i=0;i<128;++i){
            int k=rnd(16);
            hits+=step(1+rnd(nfree-1),k<4?6:k<10?13:k<14?23:k==14?40:64);
        }
        tries+=128;
    }
    refresh(1,n);
}
}
