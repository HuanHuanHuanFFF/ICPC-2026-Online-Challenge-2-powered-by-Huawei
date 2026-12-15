// Exact nonnegative *incremental* cost above a precedence-isotonic relaxation.
// A carried flow i->b pays m_j for jobs j scheduled strictly between i,b.
// If j is a required predecessor of b, prepay the fee already when i is
// scheduled, then cancel the same obligation from the active pressure at j.
namespace wave13 {
using iso13::Projection;
struct Energy {
    double paid[N]{},delta[N]{},mass[N]{},drop[N][N]{};
    int L[N],R[N];
    double base=0;
    bool rev;
    void init(const Projection& p,bool backwards){
        rev=backwards;base=p.pure;
        for(int i=1;i<=n;++i){
            L[i]=rev?n+1-hi[i]:lo[i];
            R[i]=rev?n+1-lo[i]:hi[i];
            mass[i]=p.m[i];
            for(int j=1;j<=n;++j){
                // drop[x][i] is the decrease of the reservation for i on playing x.
                double z=p.D*p.m[i]*p.m[j]*max(0.,rev?p.v[j]-p.v[i]:p.v[i]-p.v[j]);
#ifdef WAVE_FORCE
                if(i!=j&&(rev?(before[i][j]||hi[j]<=lo[i]):(before[j][i]||hi[i]<=lo[j]))){
                    base+=z;z=0;
                }
#endif
                drop[j][i]=z;
                paid[i]+=z;
            }
        }
        for(auto [x,y,f]:p.e)if(f>0){
            int i=rev?y:x,b=rev?x:y;
            f*=p.D;
            delta[i]+=f;
            delta[b]-=f;
            paid[b]-=f*p.m[b];
            const auto &mandatory=rev?after[b]:before[b];
            for(int j=1;j<=n;++j)if(j!=i&&j!=b&&(mandatory[j]||R[j]<=L[b])){
                double cost=f*p.m[j];
                paid[i]+=cost;
                drop[j][i]+=cost;
                drop[i][j]+=cost;
#ifdef WAVE_FORCE
                if((rev?before[i][j]:before[j][i])||R[i]<=L[j]){
                    base+=cost;paid[i]-=cost;
                }
#endif
            }
        }
    }
};
struct Option {
    double score,payment;
    int parent,x;
    uint64_t hash;
};
struct Layer {
    double fixed=0,open=0,score=0;
    double debt[N]{};
    short degree[N]{},deadline[N]{},path[N]{};
    uint64_t hash=0;
};
inline bool grow(const Projection& p,bool rev,double qty,int width,double until,bool limit=true){
    auto cost=make_unique<Energy>();cost->init(p,rev);
    const auto &g=*cost;
    vector<Layer> now(width),next(width);
    static double bias[N][N];
    auto &original=globalSearch::loss;
    auto &charge=globalSearch::charge;
    // Keep the potential in the assignment dual, not its rough estimate
    // of schedule energy: the latter is paid exactly by this beam.
    for(int i=0;i<=n;++i)for(int j=0;j<=n;++j){
        int a=rev?j:i,b=rev?i:j;
        bias[i][j]=qty>0?qty*(original[a][b]-charge[a][b]):0;
    }
    for(int i=1;i<=n;++i){
        now[0].debt[i]=g.paid[i];
        now[0].degree[i]=int((rev?succ[i]:pred[i]).size());
        ++now[0].deadline[g.R[i]];
    }
    static uint64_t rndKey[N];
    for(int i=1;i<=n;++i){
        auto x=i*0x9e3779b97f4a7c15ULL;
        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;
        x=(x^(x>>27))*0x94d049bb133111ebULL;
        rndKey[i]=x^(x>>31);
    }
    vector<Option> cand(width*5);
    uint64_t seen[4096]{};
    int mark[4096]{},cnt=1;
    double bound=limit?1.+1.e-10:max(1.,cheapest.cost/double(budget)+1.e-10);
    for(int k=1;k<=n;++k){
        if((k&15)==1&&elapsed()>=until)return false;
        int size=0;
        for(int h=0;h<cnt;++h){
            auto &u=now[h];
            int t=k,s=u.deadline[k];
            while(t<n&&s<t-k+1)s+=u.deadline[++t];
            int last=u.path[k-1];
            int used=0;
            Option keep[5];
            for(int i=1;i<=n;++i)if(!u.degree[i]&&g.L[i]<=k&&g.R[i]<=t){
                double payment=u.debt[i]+u.open*g.mass[i];
                if(g.base+u.fixed+payment>bound)continue;
                double key=u.score+bias[last][i]+payment;
                if(k==n)key+=bias[i][0];
                if(used==5&&key>=keep[4].score)continue;
                int at=min(4,used);
                while(at&&keep[at-1].score>key)keep[at]=keep[at-1],--at;
                keep[at]={key,payment,h,i,u.hash^rndKey[i]};
                used=min(5,used+1);
            }
            for(int i=0;i<used;++i)cand[size++]=keep[i];
        }
        if(!size)return false;
        sort(cand.begin(),cand.begin()+size,[](const Option& a,const Option& b){return a.score<b.score;});
        cnt=0;
        for(int i=0;i<size;++i){
            auto &e=cand[i];int x=e.x;
            uint64_t key=e.hash+(qty>0?x*0x9e3779b97f4a7c15ULL:0);
            int slot=key&4095;
            while(mark[slot]==k&&seen[slot]!=key)slot=(slot+1)&4095;
            if(mark[slot]==k)continue;
            seen[slot]=key;mark[slot]=k;
            auto &u=next[cnt++];u=now[e.parent];
            u.hash=e.hash;u.fixed+=e.payment;u.score=e.score;
            u.path[k]=x;u.open+=g.delta[x];u.degree[x]=-1;
            --u.deadline[g.R[x]];
            for(int y:(rev?pred[x]:succ[x]))--u.degree[y];
            auto *decrease=g.drop[x];
            for(int j=1;j<=n;++j)u.debt[j]-=decrease[j];
            if(cnt==width)break;
        }
        now.swap(next);
    }
    for(int i=0;i<cnt;++i){
        auto &u=now[i];Route r;
        for(int k=1;k<=n;++k)r.a[rev?n+1-k:k]=u.path[k];
        r.measure();
        if(!rescue13::valid(r))continue;
#ifdef ORDER13_VERIFY
        assert(abs(u.fixed+g.base-double(r.cost)/budget)<1.e-8);
#endif
        record(r);
    }
    return true;
}
}
