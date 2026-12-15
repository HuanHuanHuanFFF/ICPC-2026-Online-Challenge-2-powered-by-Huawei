// At a fixed seam t, rotate any suffix ending at t and any prefix starting
// after it. Old A B C D becomes B A D C. The two independent rotations
// share a completely new edge last(A)->first(D).
namespace seam {
struct Half { int end,outer; double z; ll cost; };
int farSucc[N], nearPred[N];
#ifdef SEAM_DIAG
long long calls,tried[3],movedCount[3];
#endif
void draw(int t,int radius,double temp,double penalty) {
    const auto &a=cur.a;
    const double inv=1./max(1,cur.quality),rate=1./softBudget;
    auto w=[&](int u,int v){
        Edge e=edge[a[u]][a[v]];
        return e.gain*inv-e.risk*2e-6;
    };
    auto shake=[&](){return temp*globalSearch::gumbel[rnd(16384)];};
    const int l=max(t-radius,0),h=min(t+radius,n);
    Half left[96],right[96];
    int nl=1,nr=1;
    left[0]=right[0]={t,t,shake(),0};
    right[0].z=shake();
    const ll free=budget-cur.cost;
    auto localPrice=[&](ll dc){
        double v=dc*rate;
        if(penalty>0 && (free<0 || dc>free))
            v+=penalty*rate*(max(0LL,dc-free)-max(0LL,-free));
        return v;
    };
    for(int i=t-1;i>l;--i) {
        int r=i;
        for(int y:succ[a[i]])if(pos[y]<=t)r=max(r,pos[y]);
        farSucc[i]=r;
    }
    for(int i=t+2;i<=h;++i) {
        int r=i;
        for(int y:pred[a[i]])if(pos[y]>t)r=min(r,pos[y]);
        nearPred[i]=r;
    }
    int slack=n;
    for(int j=t-1;j>l;--j){
        slack=min(slack,j+1-lo[a[j+1]]);
        if(slack<=0)break;
        ll o=sumLen[t]-sumLen[j],p=sumPrice[t]-sumPrice[j];
        Half entry{j,-1,-INF,0};
        double fixed=-w(j,j+1);
        for(int i=j-1,stop=max(l,j-slack);i>=stop;--i){
            if(hi[a[i+1]]<i+1+t-j || farSucc[i+1]>j)break;
            ll dc=o*(sumPrice[j]-sumPrice[i])-p*(sumLen[j]-sumLen[i]);
            double z=fixed+w(i,j+1)+w(t,i+1)-w(i,i+1)-localPrice(dc)+shake();
            if(z>entry.z)entry={j,i,z,dc};
        }
        if(entry.outer!=-1)left[nl++]=entry;
    }
    slack=n;
    for(int j=t+1;j<h;++j){
        slack=min(slack,hi[a[j]]-j);
        if(slack<=0)break;
        ll o=sumLen[j]-sumLen[t],p=sumPrice[j]-sumPrice[t];
        Half entry{j,-1,-INF,0};
        double fixed=-w(j,j+1);
        for(int i=j+1,stop=min(h,j+slack);i<=stop;++i){
            if(lo[a[i]]>i-j+t || nearPred[i]<=j)break;
            ll dc=p*(sumLen[i]-sumLen[j])-o*(sumPrice[i]-sumPrice[j]);
            double z=fixed+w(i,t+1)+w(j,i+1)-w(i,i+1)-localPrice(dc)+shake();
            if(z>entry.z)entry={j,i,z,dc};
        }
        if(entry.outer!=-1)right[nr++]=entry;
    }
    double top=-INF;
    int x=0,y=0;
    for(int i=0;i<nl;++i){
        const auto &u=left[i];
        for(int j=0;j<nr;++j){
            const auto &v=right[j];
            if(penalty<0 && u.cost+v.cost>free)continue;
            double z=u.z+v.z+w(u.end,v.end+1);
            if(penalty>0 && (free<0 || u.cost+v.cost>free || u.cost>free || v.cost>free)){
                z+=localPrice(u.cost)+localPrice(v.cost)-localPrice(u.cost+v.cost);
            }
            if(z>top) top=z,x=i,y=j;
        }
    }
#ifdef SEAM_DIAG
    ++calls;
    ++tried[(x>0)+(y>0)];
    ll cost=cur.cost+left[x].cost+right[y].cost;
    int prev=moved;
#endif
    // Either half may temporarily exceed the cap, but both are structurally
    // legal; their exact joint cost has already been checked in the hard phase.
    if(x)exchangeBlocks(left[x].outer+1,left[x].end,left[x].end+1,t,INF,0,false);
    if(y)exchangeBlocks(t+1,right[y].end,right[y].end+1,right[y].outer,INF,0,false);
    if(x&&y)--moved;
#ifdef SEAM_DIAG
    assert(cur.cost==cost);
    if(x||y){
        assert(moved==prev+1);
        ++movedCount[(x>0)+(y>0)];
        Route s=cur;
        s.measure();
        assert(s.cost==cur.cost&&s.risk==cur.risk&&s.quality==cur.quality);
        for(int i=1;i<=n;++i){
            int u=s.a[i];
            assert(i>=lo[u]&&i<=hi[u]&&pos[u]==i);
            for(int v:pred[u])assert(pos[v]<i);
        }
    }
#endif
}
}
