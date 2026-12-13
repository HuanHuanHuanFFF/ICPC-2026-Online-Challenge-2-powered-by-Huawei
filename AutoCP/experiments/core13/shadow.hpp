// Reversible rollout: use best of a short deterministic arm response to
// price an *unmodified* pending state. No main RNG is consumed by rollouts.
namespace defect {
int shMode;
struct ResponseCounters{
    long long trees,states,sets,tested,responded,recorded,flips,useful,survives;
    double advantage,available;
} sc;
int orig[N];
double response(int steps){
    uint64_t save=seed;
    int hits=twin::hits;
    double value=cur.value();
    int skip[N]{};
    for(int step=0;step<steps;++step){
        int pick=-1;
        double key=-INF;
        for(int h=1;h<n;++h){
            int x=cur.a[h],y=cur.a[h+1];
            if(skip[x])continue;
            double k=tab[x][y].credit+(orig[x]!=y?4.:0.);
            if(k>key||(k==key&&x<cur.a[pick]))key=k,pick=h;
        }
        if(pick<0)break;
        skip[cur.a[pick]]=1;
        Route source=cur;
        int radius=steps==1?9:13;
        twin::draw(pick,radius,radius);
        double newValue=cur.value();
        if(newValue<value){
            cur=source;refresh(1,n);
        }else value=newValue;
    }
    twin::hits=hits;seed=save;
    return value;
}
void evaluate(Move *branches,int at,double discount,double &base){
    uint64_t save=seed;
    Route parent=cur;
    int effort=shMode<=2?1:shMode<=4?3:2;
    if(base<-1.e40){
        cur=tree[0].s;refresh(1,n);
        for(int i=0;i<=n;++i)orig[cur.a[i]]=cur.a[i+1];
        base=response(effort);
        cur=parent;refresh(1,n);
    }
    double first=0,maxNet=-INF,reference=bestValue;
    double mintop=branches[0].rank;
    Move ranked[4];
    int rawcount=0;
    for(int j=0;j<4;++j){
        Move e=branches[j];
        if(e.rank< -1e30)break;
        ++sc.tested;
        bool movedOk=e.apply();
        // The generic exchange kernel draws one acceptance variate even
        // when called with infinite temperature on a negative-gain move.
        seed=save;
        if(!movedOk){cerr<<"failed apply "<<at<<" "<<e.p<<" "<<e.q<<" "<<e.r<<" "<<e.gap<<"\n";abort();}
        Route node=cur;
        double jitter=e.rank-e.plain-discount*tab[cur.a[e.h]][cur.a[e.h+1]].credit;
        double bare=cur.value();
        double final=response(effort);
        sc.responded+=final>bare+1e-12;
        sc.recorded+=final>reference+1.e-12&&final>bare+1.e-12;
        reference=max(reference,final);
        double paid=(final-base)/edgeScale;
        if(!j)first=paid;
        maxNet=max(maxNet,paid);
        float debt=0;
        int pick=e.h;
        for(int i=0;i<=n;++i){
            int x=node.a[i],y=node.a[i+1];
            if(orig[x]==y||cur.a[(x?pos[x]:0)+1]!=y)continue;
            float offer=tab[x][y].credit;
            if(debt<offer)debt=offer,pick=i;
        }
        if(debt>0)++sc.survives;
        if(shMode%2==0||shMode==7){
            e.rank=paid+discount*debt+jitter;
            if(shMode!=7)e.h=pick;
        }
        int k=rawcount++;
        while(k>0&&e.rank>ranked[k-1].rank)ranked[k]=ranked[k-1],--k;
        ranked[k]=e;
        cur=parent;refresh(1,n);
    }
    if(rawcount){
        ++sc.sets;
        sc.flips+=maxNet>first+1.e-6;
        sc.useful+=maxNet>max(0.,first)+1.e-6;
        sc.advantage+=maxNet-first;
        sc.available+=max(0.,maxNet-max(0.,first));
        copy_n(ranked,rawcount,branches);
        if(shMode%2==1&&shMode!=7&&mintop!=branches[0].rank){cerr<<"bad reorder\n";abort();}
    }
    if(seed!=save||cur.a!=tree[at].s.a){cerr<<"restoration "<<(seed!=save)<<" "<<(cur.a!=tree[at].s.a)<<"\n";abort();}
}
}
