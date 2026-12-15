// A rotation can leave exactly one precedence edge or one task window violated.
// Every subsequent rotation must repair the previous violation, possibly opening
// a different one. Unclosed relays are rolled back, never recorded.
namespace waiver13 {
struct Mistake {
    int x=0,y=0;
};
struct Change {
    int l=0,j=0,r=0;
    Mistake v;
    float merit=0;
};
struct Counters {
    int tries=0,moves=0,started=0,closed=0,depth=0,pin=0;
} counters;
float tile[N][N],beta,jitter[16384],heat;
int ref;
void price(){
    ref=max(1,cur.quality);
    for(int x=0;x<=n;++x)
        for(int y=0;y<=n;++y)
            tile[x][y]=edge[x][y].gain*.001f-2e-9f*ref*edge[x][y].risk;
    beta=.001*ref/budget;
}
inline float draw(){return heat*jitter[rnd(16384)];}
inline void apply(Change c){
    auto &a=cur.a;
    int l=c.l,j=c.j,r=c.r;
    auto gain=[&](int h,int t){
        Edge x=edge[a[h]][a[h+1]],y=edge[a[h]][a[t+1]];
        cur.quality+=y.gain-x.gain;cur.risk+=y.risk-x.risk;
    };
    gain(l-1,j);gain(j,r);gain(r,l-1);
    cur.cost+=(sumLen[r]-sumLen[j])*(sumPrice[j]-sumPrice[l-1])
             -(sumPrice[r]-sumPrice[j])*(sumLen[j]-sumLen[l-1]);
    rotate(&a[l],&a[j+1],&a[r+1]);refresh(l,r);
#ifdef WAIVER_VERIFY
    Route s=cur;s.measure();
    if(s.cost!=cur.cost||s.risk!=cur.risk||s.quality!=cur.quality)abort();
    int count=0;
    for(int i=1;i<=n;++i){
        int x=a[i];
        if(pos[x]!=i)abort();
        if(i<lo[x]||i>hi[x]){
            if(c.v.x!=x||c.v.y)abort();++count;
        }
        for(int y:succ[x])if(pos[y]<i){
            if(c.v.x!=x||c.v.y!=y)abort();++count;
        }
    }
    if(count!=(c.v.x!=0))abort();
#endif
}

// Mandatory [l0..r0] crossing captures a previous violated edge; for a
// deadline violation it enforces a large enough displacement in the right
// direction. For each left length, first & second blockers bound right length.
template<bool allow>
inline void scan(Change &top,int j,int l0,int r0,int span,float tax,const Change *last){
    auto &a=cur.a;
    int u=a[j],v=a[j+1];
    int L=max(1,l0-span+1),R=min(n,r0+span-1);
    int first=R+1,second=R+1;
    Mistake A{};
    const ll free=budget-cur.cost;
    float bonus[N];
    auto block=[&](int at,Mistake cause){
        if(at<first)second=first,first=at,A=cause;
        else second=min(second,at);
    };
    for(int l=j;l>=L;--l){
        int x=a[l],d=j+1-l;
        block(j+1+hi[x]-l,{x,0});
        for(int y:succ[x]) if(pos[y]>j)block(pos[y],{x,y});
        int lim=min(R,(allow?second:first)-1);
        if(lim<r0)break;
        if(l>l0)continue;
        ll o=sumLen[j]-sumLen[l-1],p=sumPrice[j]-sumPrice[l-1];
        float z=tile[a[l-1]][v]-tile[a[l-1]][x]-tile[u][v];
        int B=0;
        for(int r=j+1;r<=lim;++r){
            int y=a[r];
            if(r-d<lo[y]){
                if(!allow||B){R=r-1;break;}
                B=y;
            }
            if(B&&r>=first){R=r-1;break;}
            if(r<r0)continue;
            if(l==l0)bonus[r]=tile[u][a[r+1]]-tile[y][a[r+1]];
            ll dc=(sumLen[r]-sumLen[j])*p-(sumPrice[r]-sumPrice[j])*o;
            if(dc>free)continue;
            if(last&&last->l==l&&last->r==r&&l+r-j-1==last->j)continue;
            bool bad=allow && (B || r>=first);
            float val=z+bonus[r]+tile[y][x]-beta*dc+draw()-(bad?tax:0.f);
            if(val>top.merit){
                top={l,j,r,bad?(B?Mistake{B,0}:A):Mistake{},val};
            }
        }
    }
}
inline void step(int depth,float opening,float extension){
    int j=1+rnd(n-1),v=rnd(24),span=v<7?4:v<15?9:v<21?16:v<23?28:50;
    Change move{};
    move.merit=draw();
    if(depth)scan<true>(move,j,j,j+1,span,opening,nullptr);
    else scan<false>(move,j,j,j+1,span,opening,nullptr);
    if(!move.l)return;
    if(!move.v.x){
        apply(move);record(cur);++counters.moves;return;
    }
    ++counters.started;counters.pin+=!move.v.y;
    Route save=cur;
    int l=move.l,r=move.r;
    for(int i=1;i<=depth;++i){
        ++counters.depth;
        apply(move);
        Change next{};
        float gain=(cur.quality-save.quality)*.001f
            -2.e-9f*ref*(cur.risk-save.risk)-beta*(cur.cost-save.cost);
        next.merit=draw()-gain;
        int x=move.v.x,y=move.v.y;
        int a,b;
        if(y)a=pos[y],b=pos[x];
        else a=min(pos[x],hi[x]),b=max(pos[x],lo[x]);
        int trials=min(3,b-a);
        for(int q=0;q<trials;++q){
            int t=q==0?a:q==1?b-1:a+1+rnd(b-a-2);
            if(!y){
                if(pos[x]<lo[x])t=pos[x]+rnd(min(8,n-lo[x]+1)),b=t+lo[x]-pos[x];
                else t=pos[x]-1-rnd(min(8,hi[x])),a=t+1-(pos[x]-hi[x]);
            }
            if(i<depth)scan<true>(next,t,a,b,11,extension,&move);
            else scan<false>(next,t,a,b,11,extension,&move);
        }
        if(!next.l)break;
        if(!next.v.x){
            apply(next);record(cur);++counters.moves;++counters.closed;return;
        }
        l=min(l,next.l);r=max(r,next.r);
        move=next;
    }
    cur=save;refresh(l,r);
}
void run(double until,int depth=4,int opening=20,int extension=16,int scale=100){
    cur=best;refresh(1,n);
    counters={};
    price();
    for(int i=0;i<16384;++i)jitter[i]=-log(-log((i+.5)/16384));
    double start=elapsed(),offset=0;
    int s=0,mv=0;
    for(double now=start;now<until;now=elapsed()){
        double t=(now-start)/(until-start);
        if(abs(cur.quality-ref)>.01*ref)price();
        if(s>=8192){
            double target=.16*exp(-4.1*t);
            offset=clamp(offset*.975+clamp(.14*log(target*s/(counters.moves-mv+.1)),-.11,.11),-1.,1.);
            mv=counters.moves;s=0;
        }
        heat=.128*scale*exp(-1.92*t+offset);
        for(int i=0;i<128;++i)
            step(depth,opening*.1f*heat+2,extension*.1f*heat+1);
        counters.tries+=128;s+=128;
    }
}
}
