// A bank of previous moves rather than previous tours. Arcs refer to
// tasks, never to start times. A replay is atomic: only its final tour
// has to satisfy all hard conditions in its new environment.
namespace library13 {
constexpr int CAP=50,SLOTS=8;
struct Patch{int x,old,other;};
struct Action{
    Patch patch[CAP];
    int size;
    ll delta;
    double key,source;
    uint64_t context;
};
struct Used{
    Route target;
    Action action;
};
struct Counts{
    long long saved,requested,match,legal,cross,reverse,extend,kept;
    double gain;
} stat[4];
Action bank[N][SLOTS];
Used picked[SLOTS+1];
int ctx[N],next[N],stamp,epoch[N],endpoints[N],startpos[N];
uint64_t signature;
int code(int size){return (size>4)+(size>8)+(size>16);}
inline void start(){
    signature=0;
    for(int i=0;i<=n;++i){
        int x=cur.a[i],y=cur.a[i+1];
        next[x]=y;startpos[x]=i;
        signature+=globalSearch::fingerprint[x]*(2*y+1);
    }
}
inline void save(int root,int at,const Move &m){
    if(m.rank<-INF/2||m.replay)return;
    if(!at&&profile==6)return;
    ++stamp;
    int k=0;
    auto put=[&](int x,int y){
        if(epoch[x]==stamp)return;
        epoch[x]=stamp;
        if(y!=next[x]){
            endpoints[k++]=x;
            ctx[x]=y;
        }
    };
    auto &a=cur.a;
    int p=m.p,q=m.q,r=m.r,g=m.gap;
    put(a[p],a[q+g+1]);put(a[q],a[r+1]);
    put(a[r],g?a[q+1]:a[p+1]);
    if(g)put(a[q+g],a[p+1]);
    for(int j=at;j;j=tree[j].parent){
        const Move &e=tree[j].edit;
        if(e.replay)return;
        const auto &t=tree[tree[j].parent].s.a;
        auto look=[&](int h){int x=t[h];put(x,a[pos[x]+1]);};
        look(e.p);look(e.q);look(e.r);if(e.gap)look(e.q+e.gap);
    }
    if(k<3||k>CAP||epoch[root]!=stamp)return;
    ll la=sumLen[q]-sumLen[p],lb=sumLen[r]-sumLen[q+g],lm=sumLen[q+g]-sumLen[q];
    ll pa=sumPrice[q]-sumPrice[p],pb=sumPrice[r]-sumPrice[q+g],pm=sumPrice[q+g]-sumPrice[q];
    ll dc=lb*(pa+pm)-pb*(la+lm)+lm*pa-pm*la+cur.cost-tree[0].s.cost;
    int dg=0,dr=0;
    bool found=false;
    for(int i=0;i<k;++i){
        int x=endpoints[i];found|=x==root;
        dg+=edge[x][ctx[x]].gain-edge[x][next[x]].gain;
        dr+=edge[x][ctx[x]].risk-edge[x][next[x]].risk;
    }
    if(!found)return;
    double arc=(log1p(dg/double(max(1,tree[0].s.quality)))-2e-6*dr)/edgeScale;
    double gain=arc-dc*unitCost;
    if(gain>=1.e-8&&profile!=5)return;
    int c=code(k);
    for(int j=0;j<2;++j){
        Action &v=bank[root][2*c+j];
        double key=j?arc:gain;
        if(v.size&&v.key>key&&profile!=4)continue;
        v.size=k;v.delta=dc;v.source=gain;v.key=key;
        v.context=signature;
        for(int i=0;i<k;++i){
            int x=endpoints[i];v.patch[i]={x,next[x],ctx[x]};
        }
        ++stat[c].saved;
    }
}
inline void replay(int root,Selector<true> &take){
    int ver[N]={};
    int perm[N];
    for(int j=0;j<SLOTS;++j){
        auto &s=bank[root][j];
        if(!s.size)continue;
        Counts &c=stat[j/2];++c.requested;
        bool same=s.context==signature;
        if(profile==1&&!same)continue;
        if(profile==2&&same)continue;
        bool ok=true;
        for(int i=0;i<s.size;++i){
            auto p=s.patch[i];
            if(next[p.x]!=p.old){ok=false;break;}
        }
        if(!ok){s.size=0;continue;}
        ++c.match;
        if(j%2&&bank[root][j-1].size==s.size&&s.delta==bank[root][j-1].delta)continue;
        int h=0,x=0;
        double edgeGain=0;
        float credit=-1;
        for(int i=0;i<s.size;++i){
            auto p=s.patch[i];next[p.x]=p.other;
            auto now=tab[p.x][p.other];
            edgeGain+=now.value-tab[p.x][p.old].value;
            if(now.credit>credit)credit=now.credit,h=p.x;
        }
        Route &t=picked[j+1].target;
        for(int i=1;i<=n;++i){
            x=next[x];
            if(!x||i<lo[x]||i>hi[x]){ok=false;break;}
            for(int y:pred[x])if(ver[y]!=j+1){ok=false;break;}
            if(!ok)break;
            ver[x]=j+1;perm[x]=i;
            t.a[i]=x;
        }
        if(next[x]!=0)ok=false;
        for(int i=0;i<s.size;++i)next[s.patch[i].x]=s.patch[i].old;
        if(!ok)continue;
        t.measure();
        if(t.cost>budget)continue;
        ++c.legal;
        ll dc=t.cost-cur.cost;
        if(dc!=s.delta)++c.cross;
        double tr=(t.value()-cur.value())/edgeScale;
        if(s.source<0&&tr>1.e-7)++c.reverse;
        if(t.value()>bestValue+1e-11){
            ++c.kept;c.gain+=(t.value()-bestValue)/edgeScale;
        }
        record(t);
        if(profile==2)continue;
        picked[j+1].action=s;
        double gain=edgeGain-dc*unitCost;
        if(gain>take.close.rank)take.close={gain,0,0,n,0,0,gain,j+1};
        double priority=gain+take.discount*credit+take.temperature*globalSearch::gumbel[rnd(16384)];
        if(priority>take.next.rank)
            take.keep({priority,0,0,n,h?perm[h]:0,0,gain,j+1});
    }
}
} // namespace library13
