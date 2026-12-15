// Choose the membership of both queues instead of fixing it and merging.
// The first job after the cut stays in R. Any collection of runs to its
// right can cross this job, finally becoming the stable prefix L.
namespace unshuffle {
using U=uint64_t;
using defect::tab;
constexpr int K=32;
struct Label{
    U right;
    ll o,p,dc;
    int count,room,l,r;
    float gain,key;
};
long long visits,accepted,united,attempts,positive;
int maxRuns;
template<bool back>
inline int job(const Route &s,int i){return s.a[back?n+1-i:i];}
template<bool back>
inline bool step(int h,int width,int radius,double temp,float trust){
    ++attempts;
    auto id=[](int i){return job<back>(cur,i);};
    auto where=[](int x){return back?n+1-pos[x]:pos[x];};
    auto early=[](int x){return back?n+1-hi[x]:lo[x];};
    auto late=[](int x){return back?n+1-lo[x]:hi[x];};
    auto arc=[](int x,int y)->defect::Arc{return back?tab[y][x]:tab[x][y];};
    auto O=[](int x){return back?price[x]:len[x];};
    auto P=[](int x){return back?len[x]:price[x];};
    int a=back?n-h:h,b=min(n,a+radius);
    if(b<a+2)return false;
    int first=id(a+1),tail=id(a);
    if(late(first)==a+1)return false;
    Label pool[2*K+1],items[K+1];
    items[0]={1,O(first),P(first),0,1,late(first)-a-1,tail,first,0,0};
    int size=1;
    float start=arc(tail,first).value;
    float peak=-1.e20f;
    int stop=-1;
    Label picked{};
    static constexpr float tiny=1e-7f;
    float jitter=float(.04+.36*temp);
    U bit=2;
    for(int i=a+2;i<=b;++i,bit<<=1){
        int x=id(i),prev=id(i-1),y=id(i+1);
        float old=arc(prev,x).value,after=arc(x,y).value;
        int slack=late(x)-i;
        U blocked=0;
        for(int v:(back?succ[x]:pred[x])){
            int j=where(v);
            if(j>a)blocked|=1ULL<<(j-a-1);
        }
        auto close=arc(x,first);
        int cap=i-early(x);
        int cnt=0;
        for(int f=0;f<size;++f){
            const Label &s=items[f];
            if(s.room&&cap>=s.count&&!(s.right&blocked)){
                ++visits;
                ll extra=O(x)*s.p-P(x)*s.o;
                float incr=arc(s.l,x).value-old;
                Label t=s;
                t.dc+=extra;t.l=x;--t.room;
                t.gain+=incr-float(extra*defect::unitCost);
                auto suffix=arc(s.r,y);
                float complete=t.gain+(close.value-start)+(suffix.value-after);
                if(complete>peak+tiny && t.dc<=budget-cur.cost)
                    peak=complete,stop=i,picked=t;
                if(t.room && i<b){
                    // Either extend the current L run, keeping the right exit
                    // open, or append to R and leave just L->first unpaid.
                    float keep=complete+trust*close.credit;
                    float grow=t.gain-start+arc(prev,x).value+trust*suffix.credit;
                    t.key=max(keep,grow)+jitter*float(globalSearch::gumbel[rnd(16384)]);
                    pool[cnt++]=t;
                }
            }
            if(slack&&i<b){
                Label t=s;
                t.right|=bit;t.room=min(t.room,slack);++t.count;
                t.o+=O(x);t.p+=P(x);
                t.gain+=arc(s.r,x).value-old;
                t.r=x;
                auto gap=arc(t.l,first);
                t.key=t.gain+(gap.value-start)+trust*gap.credit+
                      jitter*float(globalSearch::gumbel[rnd(16384)]);
                pool[cnt++]=t;
            }
        }
        if(!cnt)break;
        if(cnt>width){
            nth_element(pool,pool+width,pool+cnt,[](const Label &x,const Label &y){return x.key>y.key;});
            cnt=width;
        }
        copy_n(pool,cnt,items);
        size=cnt;
    }
    if(stop<0||peak<-temp*noise[rnd(16384)])return false;
    Route x=cur;
    int at=a;
    for(int r=0;r<2;++r)for(int i=a+1;i<=stop;++i)
        if(int(picked.right>>(i-a-1)&1)==r){
            ++at;
            x.a[back?n+1-at:at]=id(i);
        }
    x.measure();
#ifdef UNSHUFFLE_CHECK
    assert(stop==at && x.cost==cur.cost+picked.dc && x.cost<=budget);
    assert(rescue13::valid(x));
    float z=float(-(x.cost-cur.cost)*defect::unitCost);
    for(int p=0;p<=n;++p)z+=tab[x.a[p]][x.a[p+1]].value-tab[cur.a[p]][cur.a[p+1]].value;
    assert(abs(z-peak)<.001);
#endif
    ++accepted;
    int runs=__builtin_popcountll(picked.right&~(picked.right>>1));
    united+=runs>1;
    maxRuns=max(maxRuns,runs);
    positive+=x.value()>bestValue;
    cur=x;
    refresh(back?n+1-stop:a+1,back?n-a:stop);
    record(cur);
    return true;
}
void run(double until,int beam,int length,double hot){
    visits=attempts=united=accepted=positive=maxRuns=0;
    cur=best;
    refresh(1,n);
    defect::priceEdges(cur.quality);
    double start=elapsed();
    for(double t=start;t<until;t=elapsed()){
        double heat=hot*exp(-2.8*(t-start)/(until-start));
        for(int rep=0;rep<24;++rep){
            int h=rnd(n+1);
            auto bad=[](int i){return tab[cur.a[i]][cur.a[i+1]].credit;};
            int effort=rnd(6);
            for(int i=0;i<effort;++i){int p=rnd(n+1);if(bad(p)>bad(h))h=p;}
            float trust=.73f+.03f*rnd(10);
            if(rnd(2))step<false>(h,beam,length,heat,trust);
            else step<true>(h,beam,length,heat,trust);
        }
    }
}
}
