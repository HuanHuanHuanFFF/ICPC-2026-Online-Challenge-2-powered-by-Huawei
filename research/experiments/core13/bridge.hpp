// Inside namespace twin. Two fixed outer seams flank an interval. Expose
// every feasible new first/last pair of the interval by swapping two end
// blocks (a directed double bridge), simultaneously optimizing both arms.
namespace bridge {
struct Port { int id; float value; };
Port in[N],out[N];
int can[N];
#ifdef TWIN_VERIFY
long long samples,applied[4],total,clipped;
#endif
inline ll flip(int a,int b,int c){
    return (sumLen[c]-sumLen[b])*(sumPrice[b]-sumPrice[a])
          -(sumPrice[c]-sumPrice[b])*(sumLen[b]-sumLen[a]);
}
void draw(int l,int h,int radius){
    const auto &p=cur.a;
    int A=half<true>(l,radius,radius,first);
    int B=half<false>(h,radius,radius,second);
    int reach=l;
    for(int i=l+1;i<h;++i){
        for(int y:succ[p[i]])if(pos[y]<=h)reach=max(reach,pos[y]);
        can[i]=reach<=i;
    }
    // Arm optimality for each exposed port is independent of the other arm.
    int room=n;
    for(int i=h-1;i>=l;--i){
        int y=p[i+1];
        room=min(room,i+1-lo[y]);
        in[i]={0,-1.e30f};
        if(i>l&&(!can[i]||room<i-l))continue;
        for(int j=0;j<A;++j){
            float v=first[j].score+tile[first[j].x][y];
            if(v>in[i].value)in[i]={j,v};
        }
    }
    room=n;
    for(int i=l+1;i<=h;++i){
        int y=p[i];
        room=min(room,hi[y]-i);
        out[i]={0,-1.e30f};
        if(i<h&&(!can[i]||room<h-i))continue;
        for(int j=0;j<B;++j){
            float v=second[j].score+tile[y][second[j].x];
            if(v>out[i].value)out[i]={j,v};
        }
    }
    int x=h,y=l;
    ll cost=0;
    float win=out[h].value+in[l].value+gumbel();
    auto edgeW=[&](int i,int j){return tile[p[i]][p[j]];};
    for(int b=l+1;b<h;++b)if(out[b].value>-1.e29f){
        int back=n,forth=n;
        ll u=sumLen[h]-sumLen[b],v=sumPrice[h]-sumPrice[b];
        float prefix=out[b].value-edgeW(b,b+1);
        for(int c=b;c<h;++c){
            if(c>b){
                back=min(back,c-lo[p[c]]);
                forth=min(forth,hi[p[c]]-c);
                int shift=h-c-(b-l);
                if(shift < -back)break;
                if(shift > forth)continue;
            }
            if(in[c].value<-1.e29f)continue;
            ll dc=u*(sumPrice[c]-sumPrice[l])-v*(sumLen[c]-sumLen[l]);
            float z=prefix+in[c].value-beta*dc+gumbel();
            z+=(b==c?edgeW(h,l+1):edgeW(h,b+1)+edgeW(c,l+1)-edgeW(c,c+1));
            if(z>win)win=z,x=b,y=c,cost=dc;
        }
    }
    int il=in[y].id,ir=out[x].id;
#ifdef TWIN_VERIFY
    ++samples;
#endif
    if(!il&&!ir&&x==h)return;
    Arm lhs=first[il],rhs=second[ir];
    cost+=flip(lhs.outer,lhs.cut,l)+flip(h,rhs.cut,rhs.outer);
    if(cur.cost+cost>budget)return;
#ifdef TWIN_VERIFY
    ++applied[(il>0)+(ir>0)+(x!=h)];
    ll target=cur.cost+cost;
    int old=moved;
#endif
    if(il)exchangeBlocks(lhs.outer+1,lhs.cut,lhs.cut+1,l,INF,0,false);
    if(x!=h)exchangeBlocks(l+1,x,y+1,h,INF,0,false);
    if(ir)exchangeBlocks(h+1,rhs.cut,rhs.cut+1,rhs.outer,INF,0,false);
#ifdef TWIN_VERIFY
    assert(cur.cost==target && moved-old==(il>0)+(ir>0)+(x!=h));
    Route check=cur;check.measure();
    assert(check.cost==cur.cost && check.quality==cur.quality && check.risk==cur.risk);
    for(int i=1;i<=n;++i){
        int u=p[i];
        assert(lo[u]<=i&&hi[u]>=i&&pos[u]==i);
        for(int v:pred[u])assert(pos[v]<i);
    }
#endif
    ++hits;
}
}
