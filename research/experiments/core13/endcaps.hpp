// A missing bridge is fixed at rank h. Ejections on the two sides of h
// are independent until we price the bridge. Keep the best real witness
// for every terminal task, not just the best pair at one depth.
namespace caps {
using namespace defect;
long long frames,expanded,offered,joined,taken,depthSum,both;
struct ArcMove {
    double value,key;
    ll dc;
    int p,q,r,from,last;
};
constexpr int cap=32;
struct Beam{
    ArcMove option[N],queue[5*cap];
    Route history[cap];
    int count=0,total=0,nodes=0,idx[N],done[N],pathDepth[cap];
    double prefer[N];
    void reset(){
        count=total=0;nodes=1;
        history[0]=cur;pathDepth[0]=0;
        fill_n(idx,n+1,-1);fill_n(done,n+1,0);
    }
    void load(const ArcMove &z){
        cur=history[z.from];
        if(z.p!=z.r)rotate(cur.a.begin()+z.p+1,cur.a.begin()+z.q+1,cur.a.begin()+z.r+1);
    }
    template<bool left>void search(int h,int radius,int limit,double noise,double scale){
        reset();
        int x=cur.a[h+!left];
        idx[x]=total;option[total++]={0,0,0,0,0,0,0,x};
        done[x]=1;
        double accumulated=0;
        ll cost=0;
        for(int at=0;at<limit;++at){
            ++expanded;
            ArcMove keep[5];
            for(auto &v:keep)v.key=-INF;
            auto examine=[&](int p,int q,int r){
                ++offered;
                const auto &a=cur.a;
                int t=left?p:r,port=a[q+!left];
                ll dc=(sumLen[r]-sumLen[q])*(sumPrice[q]-sumPrice[p])
                     -(sumLen[q]-sumLen[p])*(sumPrice[r]-sumPrice[q]);
                auto w=[&](int i,int j){return tab[a[i]][a[j+1]].value;};
                double pay=accumulated-dc*unitCost+w(r,p)-w(q,q)-w(t,t);
                pay+=left?w(p,q):w(q,r);
                int &slot=idx[port];
                bool add=slot<0||option[slot].value+1.e-8<pay;
                if(!add&&done[port])return;
                ArcMove candidate{pay,0,dc+cost,p,q,r,at,port};
                if(add){
                    if(slot<0)slot=total++;
                    option[slot]=candidate;
                }
                if(at+1==limit||done[port])return;
                double key=pay+noise*globalSearch::gumbel[rnd(16384)]+scale*prefer[port];
                if(key<=keep[4].key)return;
                int i=4;
                while(i&&key>keep[i-1].key){keep[i]=keep[i-1];--i;}
                keep[i]=candidate;keep[i].key=key;
            };
            outside<left>(h,radius,examine);
            if(at+1==limit)break;
            for(const auto &m:keep)if(m.key>-INF/2)queue[count++]=m;
            int b=-1;
            for(int i=0;i<count;++i){
                int z=queue[i].last;
                if(done[z])continue;
                if(b<0||queue[i].key>queue[b].key)b=i;
            }
            if(b<0)break;
            ArcMove sel=queue[b];queue[b]=queue[--count];
            done[sel.last]=1;
            accumulated=sel.value;cost=sel.dc;
            load(sel);refresh(1,n);
            assert(sel.last==cur.a[h+!left]);
            pathDepth[nodes]=1+pathDepth[sel.from];
            history[nodes++]=cur;
        }
        cur=history[0];refresh(1,n);
    }
};
Beam l,r;
void price(){
    priceEdges(cur.quality);
    for(int x=1;x<=n;++x){
        double a=-INF,b=-INF;
        for(int y:goodNext[x])a=max(a,double(tab[x][y].value));
        for(int y:goodPrev[x])b=max(b,double(tab[y][x].value));
        l.prefer[x]=max(-3.,a);r.prefer[x]=max(-3.,b);
    }
}
void step(int h,int radius,int limit,double temperature,double amplitude){
    ++frames;
    Route root=cur;
    double boost=.04+.25*temperature+.017*rnd(6);
    l.search<true>(h,radius,limit,boost,amplitude);
    r.search<false>(h,radius,limit,boost,amplitude);
    double top=-INF,plain=-INF,old=tab[cur.a[h]][cur.a[h+1]].value;
    int a=0,b=0;
    for(int i=0;i<l.total;++i){
        auto &p=l.option[i];
        for(int j=0;j<r.total;++j){
            auto &q=r.option[j];
            if(cur.cost+p.dc+q.dc>budget)continue;
            ++joined;
            double value=p.value+q.value+tab[p.last][q.last].value-old;
            double key=value+temperature*globalSearch::gumbel[rnd(16384)];
            if(key>top)top=key,plain=value,a=i,b=j;
        }
    }
    if(!(a||b))return;
    ++taken;both+=a&&b;
    auto &u=l.option[a],&v=r.option[b];
    depthSum+=l.pathDepth[u.from]+r.pathDepth[v.from]+!!a+!!b;
    l.load(u);
    Route merged=cur;
    r.load(v);
    copy(merged.a.begin()+1,merged.a.begin()+h+1,cur.a.begin()+1);
    cur.measure();refresh(1,n);
    assert(cur.cost==root.cost+u.dc+v.dc&&cur.cost<=budget);
#ifdef CAP_VERIFY
    assert(rescue13::valid(cur));
#endif
    record(cur);
}
void run(double until,int k,int width){
    cur=best;refresh(1,n);
    price();
    const double begin=elapsed();
    int limit=k==1?1:k==2?3:k==3?7:k==4?12:k==5?22:k==6?4:8;
    int it=0;
    for(double now=begin;now<until;now=elapsed()){
        double t=(now-begin)/(until-begin);
        double heat=(k==8?.08:k==7?.28:.19)*exp(-2.65*t);
        int h=choose(1,n-1),v=rnd(10);
        int radius=v<2?9:v<6?17:v<9?33:60;
        if(k==9)radius*=2;
        step(h,radius,limit,heat,k==6||k>=9?.65:0.);
        if(k==10&&++it%4==0){
            for(int j=0;j<8;++j){
                int r=rnd(3)?11:-1-rnd(4);
                descend(choose(0,n),12,r,.85,.035+.14*heat,1.7*heat,width);
            }
        }
    }
}
}
