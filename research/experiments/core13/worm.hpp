// A temporarily unpaid edge can leave either arm or the seam itself.
// Every intermediate order is legal. Multiple repairs may overlap.
namespace worm {
using twin::tile;
using twin::gumbel;
using twin::beta;
struct Half {
    int port,mid,edge;
    struct Option {int outer,next;float w;};
    Option closed,open;
};
Half front[96],back[96];
float credit[N][N];
float sigma;
void price() {
    twin::price();
    sigma=float(clamp(.001*twin::ref*edgeScale,.1,100.));
    float row[N],col[N];
    fill_n(row,n+1,-1.e20f);fill_n(col,n+1,-1.e20f);
    for(int i=0;i<=n;++i)for(int j=0;j<=n;++j)
        if(globalSearch::loss[i][j]<1.e20) {
            row[i]=max(row[i],tile[i][j]);col[j]=max(col[j],tile[i][j]);
        }
    for(int i=0;i<=n;++i)for(int j=0;j<=n;++j) {
        float z=(row[i]+col[j])*.5f-tile[i][j];
        float d=float(globalSearch::loss[i][j]*.001*twin::ref);
        credit[i][j]=max(0.f,z*.66f+min(d,z+.65f*sigma)*.34f);
    }
}
// For each exposed port return both the best normal rotation and the
// best rotation with one new inner or outer edge deliberately underpriced.
template<bool rev>
int gather(int t,int radius,Half *out,float discount){
    const auto &a=cur.a;
    auto coord=[&](int u){return rev?t+1-u:t+u;};
    int span=min(radius,rev?t:n-t),room=span,count=1,last=0;
    out[0]={a[coord(1)],t,0,{t,-1,0},{t,-1,-1.e20f}};
    for(int u=1;u<span;++u){
        int p=coord(u),x=a[p],b=rev?t-u:t+u;
        room=min(room,rev?p-lo[x]:hi[x]-p);
        if(!room)break;
        ll o=sumLen[b]-sumLen[t],h=sumPrice[b]-sumPrice[t];
        Half::Option closed{0,-1,-1.e20f},open=closed;
        float fixed=tile[a[b]][a[b+1]];
        for(int k=u+1;k<=min(span,u+room);++k){
            int q=coord(k),v=a[q],r=rev?t-k:t+k;
            if(rev?q+u>hi[v]:q-u<lo[v])break;
            if(k>last){
                int bound=k;
                if constexpr(rev) {
                    for(int y:succ[v])if(pos[y]<=t)bound=min(bound,t+1-pos[y]);
                } else {
                    for(int y:pred[v])if(pos[y]>t)bound=min(bound,pos[y]-t);
                }
                last=k;
                twin::blocker[k]=bound;
            }
            if(twin::blocker[k]<=u)break;
            ll dc=o*(sumPrice[r]-sumPrice[b])-h*(sumLen[r]-sumLen[b]);
            if(!rev)dc=-dc;
            int x1=rev?a[r]:a[b],y1=rev?a[b+1]:a[r+1];
            int x2=rev?a[t]:a[r],y2=rev?a[r+1]:a[t+1];
            float z=tile[x1][y1]+tile[x2][y2]-tile[a[r]][a[r+1]]-fixed-beta*dc+gumbel();
            if(z>closed.w)closed={r,-1,z};
            float g1=credit[x1][y1],g2=credit[x2][y2];
            float score=z+discount*max(g1,g2);
            if(score>open.w)open={r,g1>=g2?r:r+t-b,score};
        }
        if(closed.w>-1.e7f)out[count++]={a[coord(u+1)],b,0,closed,open};
    }
    return count;
}
struct Plan {
    float score=-1.e20f;
    int l=0,b=0,t=0,c=0,r=0,next=-1;
    bool legal()const{
        auto cost=[](int i,int j,int k){
            return (sumLen[k]-sumLen[j])*(sumPrice[j]-sumPrice[i])-
                   (sumPrice[k]-sumPrice[j])*(sumLen[j]-sumLen[i]);
        };
        return cur.cost+cost(l,b,t)+cost(t,c,r)<=budget;
    }
    void apply()const{
        if(l!=t) exchangeBlocks(l+1,b,b+1,t,INF,0,false);
        if(r!=t) exchangeBlocks(t+1,c,c+1,r,INF,0,false);
#ifdef TWIN_VERIFY
        Route s=cur;s.measure();
        assert(s.cost==cur.cost&&s.quality==cur.quality&&s.risk==cur.risk);
        assert(cur.cost<=budget && rescue13::valid(s));
#endif
    }
};
void step(int t,int radius,float discount,Plan &normal,Plan &carry) {
    int left=gather<true>(t,radius,front,discount);
    int right=gather<false>(t,radius,back,discount);
    float base=tile[cur.a[t]][cur.a[t+1]];
    for(int i=0;i<left;++i){
        const auto &u=front[i];
        for(int j=!i;j<right;++j){
            const auto &v=back[j];
            float z=tile[u.port][v.port]-base;
            float a=z+u.closed.w+v.closed.w;
            if(a>normal.score)normal={a,u.closed.outer,u.mid,t,v.mid,v.closed.outer,-1};
            float b=a+discount*credit[u.port][v.port];
            float c=z+u.open.w+v.closed.w;
            float d=z+u.closed.w+v.open.w;
            if(b>carry.score)carry={b,u.closed.outer,u.mid,t,v.mid,v.closed.outer,t};
            if(c>carry.score)carry={c,u.open.outer,u.mid,t,v.mid,v.closed.outer,u.open.next};
            if(d>carry.score)carry={d,u.closed.outer,u.mid,t,v.mid,v.open.outer,v.open.next};
        }
    }
}
struct Change {float *p; float original;};
void walk(int t,int radius,int depth,float discount,float temp) {
    Change undo[96];
    int count=0;
    Route init=cur,recorded;
    const double first=init.value();
    double top=-INF;
    auto forbid=[&](int j){
        float &v=tile[cur.a[j]][cur.a[j+1]];
        undo[count++]={&v,v};
        v=-1.e9f;
    };
    int l=n+1,r=0;
    for(int k=0;k<depth;++k){
        Plan pay,keep;
        step(t,radius,discount,pay,keep);
        if(pay.score<-1.e7f)break;
        l=min(l,pay.l+1);r=max(r,pay.r);
        double progress=(cur.value()-first)*.001*twin::ref;
        if(pay.legal()){
            Route old=cur;
            pay.apply();
            double gain=cur.value()-first;
            if(gain>top)top=gain,recorded=cur;
            if(top>1.e-13)break;
            cur=old;
            refresh(pay.l+1,pay.r);
        }
        if(keep.score+progress<-sigma*.85f-3*temp || k==depth-1 || !keep.legal())break;
        l=min(l,keep.l+1);r=max(r,keep.r);
        forbid(t);
        if(keep.l!=t){forbid(keep.l);forbid(keep.b);}
        if(keep.r!=t){forbid(keep.c);forbid(keep.r);}
        keep.apply();
        if(cur.value()>first+1.e-13){
            recorded=cur;top=1.;
            break;
        }
        t=keep.next;
    }
    while(count){
        Change c=undo[--count];
        *c.p=c.original;
    }
    cur=top>=0 || top*.001*twin::ref>-temp*noise[rnd(16384)]?recorded:init;
    refresh(l,r);
}
void run(double until,float heat,int depth) {
    cur=best;
    refresh(1,n);
    price();
    double start=elapsed();
    for(double now=start;now<until;now=elapsed()){
        double t=(now-start)/(until-start);
        float temp=float(heat*sigma*exp(-2.9*t));
        twin::temperature=sigma*(.03f+.02f*rnd(4))+temp*.22f;
        for(int i=0;i<10;++i){
            int h=1+rnd(n-1),tests=rnd(5);
            auto loss=[](int q){return credit[cur.a[q]][cur.a[q+1]];};
            for(int j=0;j<tests;++j){
                int x=1+rnd(n-1);
                if(loss(x)>loss(h))h=x;
            }
            int v=rnd(12);
            walk(h,v<6?10:v<10?19:37,depth,.72f+.035f*rnd(9),temp);
        }
    }
}
}
