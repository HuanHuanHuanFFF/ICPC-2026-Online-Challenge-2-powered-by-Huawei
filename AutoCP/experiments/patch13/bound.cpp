// Offline, not for the 5s binary. Two assignment relaxations in series.
#define PATCH_BOUND
#include "oracle.cpp"
struct Relax {
    static constexpr int H=2*K;
    static constexpr double BIG=1e8;
    int k,count;
    M domain[K],support[K],out;
    double cost[K][K],skew[K][K],arcs[H][H];
    int place[H][H],left[K],right[K],lcount,rcount;
    double arcprice[K][K],sum,dual,initial;
    // Restrict to the matching-supported edges of the residual task/slot graph.
    bool domains(const Engine &e,bool fix){
        k=e.k;
        Match m;iota(m.a,m.a+k,0);
        for(int i=0;i<k;i++)domain[i]=e.fits[i];
        if(fix){
            if(!e.force(m,e.full,e.t,e.A,false))return false;
            int f=find(m.a,m.a+k,e.B)-m.a;
            if(!e.force(m,e.full^bit(e.t),e.t+1,f,false))return false;
            for(int i=0;i<k;i++)domain[i]&=~(bit(e.t)|bit(e.t+1));
            domain[e.A]=bit(e.t);domain[e.B]=bit(e.t+1);
        }
        M reach[K];
        for(int i=0;i<k;i++)reach[i]=domain[m.a[i]];
        for(int j=0;j<k;j++)for(int i=0;i<k;i++)
            if(reach[i]&bit(j))reach[i]|=reach[j];
        for(int i=0;i<k;i++){
            M keep=0;
            for(M z=domain[m.a[i]];z;z&=z-1)if(reach[low(z)]&bit(i))keep|=bit(low(z));
            support[m.a[i]]=keep;
        }
        return true;
    }
    // Fix job i in slot s. Exactly s other free jobs precede it. Neighbors
    // confined to one side are charged accordingly. Put the most advantageous
    // flexible neighbors on the left, ignoring collisions with each other.
    // Half of each incident fee is charged on each endpoint.
    void priceSlots(const Engine &e){
        sum=(e.gain-e.src.quality)*e.inv-2.e-6*(e.risk-e.src.risk)
            +(e.src.cost-e.base)/double(budget);
        out=0;lcount=rcount=0;
        for(int i=0;i<k;i++){
            if(!i||e.p[i-1]+1!=e.p[i])left[lcount++]=i;
            if(i+1==k||e.p[i]+1!=e.p[i+1])right[rcount++]=i;
            else out|=bit(i);
            int x=e.id[i];
            pair<ll,int> del[K];int cnt=0;
            ll init=0;
            for(int j=0;j<k;j++)if(i!=j){
                int y=e.id[j];
                init+=len[x]*price[y];
                del[cnt++]={len[y]*price[x]-len[x]*price[y],j};
                arcprice[i][j]=-e.w(x,y);
            }
            sort(del,del+cnt);
            for(int s=0;s<k;s++){
                cost[i][s]=BIG;skew[i][s]=0.;
                if(!(support[i]&bit(s)))continue;
                int need=s;ll c=init;
                for(int j=0;j<cnt;j++)if(high(support[del[j].second])<=s)
                    c+=del[j].first,--need;
                for(int j=0;j<cnt&&need;j++){
                    M d=support[del[j].second];
                    if(low(d)<s&&high(d)>s)c+=del[j].first,--need;
                }
                if(need)abort();
                cost[i][s]=(e.prefix[s]*price[x]+e.suffix[s]*len[x]+c*.5)/double(budget);
            }
        }
        count=k+lcount;
        AssignmentDual d;
        minAssignment(k,[&](int i,int j){return cost[i][j];},&d);
        dual=accumulate(d.u.begin(),d.u.end(),0.)+accumulate(d.v.begin(),d.v.end(),0.);
        for(int i=0;i<k;i++)for(int j=0;j<k;j++)
            cost[i][j]=(cost[i][j]-d.u[i]-d.v[j])*.5;
    }
    // Every actual route uses exactly one in and one out port per free job
    // and one start/end port per physical run. Drop agreement on the two
    // incident positions and pay a potential of opposite signs for them.
    double bound(const Engine &e,int rounds){
        double best=INF;
        double step=edgeScale*.42;
        for(int it=0;it<rounds;it++){
            for(int i=0;i<count;i++)fill_n(arcs[i],count,BIG);
            for(int i=0;i<k;i++){
                int x=e.id[i];
                for(int u=0;u<lcount;u++){
                    int s=left[u];
                    if(support[i]&bit(s)){
                        arcs[k+u][i]=cost[i][s]+skew[i][s]-e.w(e.src.a[e.p[s]-1],x);
                        place[k+u][i]=s-1;
                    }
                }
                for(int v=0;v<rcount;v++){
                    int s=right[v];
                    if(support[i]&bit(s)){
                        arcs[i][k+v]=cost[i][s]-skew[i][s]-e.w(x,e.src.a[e.p[s]+1]);
                        place[i][k+v]=s;
                    }
                }
                for(int j=0;j<k;j++)if(i!=j){
                    M both=support[i]&(support[j]>>1)&out;
                    for(;both;both&=both-1){
                        int s=low(both);
                        double v=cost[i][s]-skew[i][s]+cost[j][s+1]+skew[j][s+1]+arcprice[i][j];
                        if(v<arcs[i][j])arcs[i][j]=v,place[i][j]=s;
                    }
                }
            }
            auto [a,col]=minAssignment(count,[&](int i,int j){return arcs[i][j];});
            if(a>BIG*.1)abort();
            double upper=sum-dual-a;
            if(!it)initial=upper;
            best=min(best,upper);
            if(best< -1.e-10)break;
            int mismatch=0,inc[K],dec[K];
            for(int i=0;i<count;i++){
                int row=col[i],s=place[row][i];
                if(i<k)inc[i]=s+1;
                if(row<k)dec[row]=s;
            }
            for(int i=0;i<k;i++)if(inc[i]!=dec[i]){
                skew[i][inc[i]]+=step;skew[i][dec[i]]-=step;++mismatch;
            }
            if(!mismatch)break;
            step*=.77;
        }
        return best;
    }
    double run(const Engine &e,bool fix,int rounds){
        initial=-INF;
        if(!domains(e,fix))return -INF;
        priceSlots(e);return bound(e,rounds);
    }
};
void diagnose(string stage,Route ref,int samples,int k){
    Engine e;e.reset(ref);
    static Relax r;
    double base=pts(ref);
    for(int i=0;i<samples;i++){
        if(!e.select(k,false))continue;
        auto rs=seed;
        double exact[3]{};
        auto trial=[&](bool lock){
            double z=r.run(e,lock,8),f=r.initial;
            if(k<=D){
                Match opt;
                double v=optimal(e,lock,opt);
                exact[int(lock)]=v;
                if((z<=-INF)!=(v<=-INF)||v>z+1e-10)abort();
            }
            seed=rs;best=e.src;bestValue=best.value();
            e.st={};e.rebuild(lock,false);
            if(bool(e.st.matched)!=(z>-INF))abort();
            double gain=pts(best)-base,ub=base*expm1(z);
            if(e.st.improved&&gain>ub+1e-9)abort();
            cout<<' '<<base*expm1(f)<<' '<<ub<<' '<<gain;
        };
        cout<<stage<<' '<<k<<' '<<setprecision(12)<<i;
        trial(false);trial(true);
        if(k<=D){
            Match opt;
            exact[2]=optimal(e,2,opt);
            if(exact[0]+1e-10<exact[2]||exact[2]+1e-10<exact[1])abort();
            if(exact[2]>-INF){
                auto r=e.make(opt);int x=e.id[e.A],y=e.id[e.B];
                if(r.a[(find(r.a.begin()+1,r.a.begin()+1+n,x)-r.a.begin())+1]!=y)abort();
            }
        }
        for(double v:exact)cout<<' '<<v;
        cout<<'\n';seed=rs;
    }
}
int main(int argc,char **argv){
    init(argv[1],0);
    Route ref=best,warm;auto rs=seed;
    ifstream f(argv[2]);
    for(int i=1;i<=n;i++)f>>warm.a[i];
    warm.measure();
    if(!f||!rescue13::valid(warm)||warm.cost>budget)abort();
    int count=atoi(argv[3]);
    diagnose("check",ref,180,12);
    seed=rs;diagnose("beam",ref,count,48);
    seed=rs;diagnose("warm",warm,count,48);
}
