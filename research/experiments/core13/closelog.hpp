// Every paid ejection is a transaction on an existing legal route. Find
// the best causally closed subset of many such transactions by a cut.
// Mode 1 serializes interfering writes and boundary reads. Mode 2 saves
// the predecessor of each rewritten successor (only a matching guarantee).
namespace traceCut {
constexpr int MAX=2100;
struct Change{
    int p,q,r,x[3],y[3];
    int gain,risk;
    ll cost;
};
struct Stats{
    ll queries,actions,links,nonprefix,promising,legal,newBest;
    double duration,profit;
} stats;
int mode;
int size;
Change logbook[MAX];
bool disabled;
Route anchor;
void reset(){
    size=0;disabled=false;anchor=cur;
}
void save(const Move &e,const Route &old,const Route &fresh){
    if(size==MAX-3||e.gap)disabled=true;
    if(disabled)return;
    const auto &a=old.a;
    logbook[++size]={e.p,e.q,e.r,{a[e.p],a[e.q],a[e.r]},
        {a[e.q+1],a[e.r+1],a[e.p+1]},
        fresh.quality-old.quality,fresh.risk-old.risk,fresh.cost-old.cost};
}
void walk(int x){
    if(!x)return;
    auto &v=tree[x];walk(v.parent);
    save(v.edit,tree[v.parent].s,v.s);
}
struct Edge{int to,next;double cap;};
vector<Edge> arcs;
int head[MAX],level[MAX],q[MAX],it[MAX];
void join(int x,int y,double cap){
    arcs.push_back({y,head[x],cap});head[x]=arcs.size()-1;
    arcs.push_back({x,head[y],0});head[y]=arcs.size()-1;
}
bool levels(){
    fill_n(level,size+2,-1);
    int length=1;
    level[q[0]=0]=0;
    for(int i=0;i<length;++i){
        int x=q[i];
        for(int k=head[x];k!=-1;k=arcs[k].next){
            Edge e=arcs[k];
            if(e.cap>1.e-9&&level[e.to]<0){
                level[e.to]=level[x]+1;
                q[length++]=e.to;
            }
        }
    }
    return level[size+1]>=0;
}
double flow(int x,double limit){
    if(x==size+1)return limit;
    double used=0;
    for(int &k=it[x];k!=-1;k=arcs[k].next){
        Edge &e=arcs[k];
        if(e.cap<=1.e-9||level[e.to]!=level[x]+1)continue;
        double sent=flow(e.to,min(e.cap,limit-used));
        used+=sent;
        e.cap-=sent;arcs[k^1].cap+=sent;
        if(used+1.e-9>=limit)break;
    }
    return used;
}
void close(int type){
    int update[N]{},stamp[MAX]{};
    ++stats.queries;stats.actions+=size;
    arcs.clear();fill_n(head,size+2,-1);
    for(int i=1;i<=size;++i){
        auto need=[&](int x){
            if(x&&stamp[x]!=i){
                stamp[x]=i;
                ++stats.links;
                join(i,x,1.e12);
            }
        };
        auto &e=logbook[i];
        if(type==1){
            for(int h=e.p;h<=e.r+1;++h)need(update[h]);
            for(int h=e.p+1;h<=e.r;++h)update[h]=i;
        }else{
            for(int x:e.x){need(update[x]);update[x]=i;}
        }
        double gain=(e.gain/double(max(1,anchor.quality))-2.e-6*e.risk-e.cost/double(budget))/edgeScale;
        if(gain>0)join(0,i,gain);else join(i,size+1,-gain);
    }
    while(levels()){
        copy_n(head,size+2,it);flow(0,1.e15);
    }
    Route t=anchor;
    int next[N],missing=0,dispersed=0;
    if(type!=1)for(int j=0;j<=n;++j)next[t.a[j]]=t.a[j+1];
    for(int i=1;i<=size;++i){
        if(level[i]<0){missing=1;continue;}
        auto &e=logbook[i];dispersed|=missing;
        t.cost+=e.cost;t.quality+=e.gain;t.risk+=e.risk;
        if(type==1)rotate(t.a.begin()+e.p+1,t.a.begin()+e.q+1,t.a.begin()+e.r+1);
        else for(int j=0;j<3;++j)next[e.x[j]]=e.y[j];
    }
    if(!dispersed)return;
    ++stats.nonprefix;
    stats.promising+=t.value()>bestValue+1.e-12;
    if(type!=1){
        for(int j=1;j<=n;++j){
            t.a[j]=next[t.a[j-1]];
            if(!t.a[j])return;
        }
        if(next[t.a[n]])return;
    }
    Route real=t;real.measure();
    assert(real.risk==t.risk&&real.quality==t.quality);
    if(type==1)assert(real.cost==t.cost);
    int where[N];
    for(int j=1;j<=n;++j){
        int x=t.a[j];
        if(j<lo[x]||j>hi[x]){assert(type!=1);return;}
        where[x]=j;
    }
    for(int i=1;i<=n;++i)for(int y:succ[i])if(where[i]>=where[y]){assert(type!=1);return;}
    if(real.cost>budget)return;
    ++stats.legal;
    if(real.value()>bestValue+1.e-12){
        ++stats.newBest;
        stats.profit+=(real.value()-bestValue)/edgeScale;
        if(mode!=6)record(real);
    }
}
void tryIt(){
    if(!mode||disabled||size<2)return;
    double t=elapsed();
    if(mode!=2&&mode!=5)close(1);
    if(mode!=1&&mode!=4)close(2);
    stats.duration+=elapsed()-t;
}
}
