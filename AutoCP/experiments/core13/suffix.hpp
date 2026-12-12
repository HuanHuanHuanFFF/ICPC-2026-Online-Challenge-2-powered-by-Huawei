// Sweep a prefix through an incumbent. After every prefix keep the unconsumed
// tasks in reference order. Pricing this *complete route* makes a prefix
// extension an exact three-seam insertion. Only the new, temporary seams
// between unconsumed runs receive a discounted refund.
namespace sweep13 {
using U=uint64_t;
constexpr int D=64, W=320;
struct Node {
    U rem;
    ll dc;
    int last,prev;
    float gain,refund,priority;
};
struct Sweep {
    int m,l,job[D],low[D],high[D];
    U must[D],due[D];
    ll o[D],p[D];
    float w[D][D],r[D][D];
    Node states[D][W],tmp[W*D];
    int trace[W*D],stamp[W*8]{},epoch=0;
    double cost;
    long long probes=0,built=0,passes=0,hits=0;
    float temp,discount;
    bool back;
    void setUp(int start,int length,bool rev,float pay) {
        ++passes;
        m=length;l=start;back=rev;
        int index[N]{};
        for(int t=0;t<=m+1;++t){
            int x=job[t]=best.a[rev?l+m-t:l+t-1];
            if(t&&t<=m)index[x]=t;
            o[t]=rev?price[x]:len[x];
            p[t]=rev?len[x]:price[x];
            due[t]=must[t]=0;
        }
        for(int i=1;i<=m;++i){
            int x=job[i];
            for(int y:rev?succ[x]:pred[x])if(index[y])must[i]|=1ULL<<index[y];
            low[i]=max(1,rev?l+m-hi[x]:lo[x]-l+1);
            high[i]=min(m,rev?l+m-lo[x]:hi[x]-l+1);
            due[high[i]]|=1ULL<<i;
        }
        for(int i=1;i<=m;++i)due[i]|=due[i-1];
        for(int i=0;i<=m;++i)for(int j=1;j<=m+1;++j){
            int x=job[i],y=job[j];
            auto e=rev?defect::tab[y][x]:defect::tab[x][y];
            w[i][j]=e.value;
            r[i][j]=j==i+1?0.f:pay*e.credit;
        }
        cost=defect::unitCost;
    }
    inline int lowbit(U x)const{return x?__builtin_ctzll(x):m+1;}
    inline void restore(int t,int f,int *ans)const{
        for(int i=t;i;--i){
            ans[i]=states[i][f].last;
            f=states[i][f].prev;
        }
    }
    bool run(int width,double until,float jitter,float bonus){
        int top[D]{};
        double highGain=1e-5;
        int count=1;
        U full=(2ULL<<m)-2;
        states[0][0]={full,0,0,-1,0,0,0};
        for(int t=1;t<=m;++t){
            int cnt=0;
            if(!(t&7)&&elapsed()>until)break;
            for(int f=0;f<count;++f){
                const Node &s=states[t-1][f];
                int h=lowbit(s.rem);
                U urgent=due[t]&s.rem;
                if(urgent&(urgent-1))continue;
                int prev=-1;
                ll vol=0,tax=0;
                for(U todo=s.rem;todo;todo&=todo-1){
                    int x=lowbit(todo);
                    if((!urgent || urgent==(1ULL<<x)) && !(must[x]&s.rem) && low[x]<=t&&t<=high[x]){
                        ++probes;
                        int y=lowbit(todo&(todo-1));
                        ll dc=s.dc+o[x]*tax-p[x]*vol;
                        float gain=s.gain,refund=s.refund;
                        int left=s.last;
                        if(h==x){
                            refund-=r[left][h];
                        }else{
                            gain+=w[left][x]-w[left][h]+w[x][h]-w[x][y]+w[prev][y]-w[prev][x];
                            refund+=r[x][h]-r[x][y]+r[prev][y]-r[prev][x]-r[left][h];
                        }
                        U rem=s.rem^(1ULL<<x);
                        double move=gain-dc*cost;
                        if(move>highGain && dc<=budget-best.cost){
                            int z=t;
                            bool ok=true;
                            for(U u=rem;u;u&=u-1){
                                int q=lowbit(u);
                                if(++z>high[q]){ok=false;break;}
                            }
                            if(ok){
                                highGain=move;
                                restore(t-1,f,top);top[t]=x;z=t;
                                for(U u=rem;u;u&=u-1)top[++z]=lowbit(u);
                            }
                        }
                        if(rem){
                            // The head seam can move immediately. Interior
                            // seams are credited only while they are open.
                            float rank=float(move)+refund+bonus*r[x][lowbit(rem)]
                                +jitter*float(globalSearch::gumbel[rnd(16384)]);
                            tmp[cnt]={rem,dc,x,f,gain,refund,rank};
                            trace[cnt]=cnt;
                            ++cnt;
                        }
                    }
                    vol+=o[x];tax+=p[x];prev=x;
                }
            }
            if(!cnt)break;
            built+=cnt;
            int keep=min(cnt,2*width);
            auto cmp=[&](int i,int j){return tmp[i].priority>tmp[j].priority;};
            if(cnt>keep)nth_element(trace,trace+keep,trace+cnt,cmp);
            sort(trace,trace+keep,cmp);
            ++epoch;
            count=0;
            for(int i=0;i<keep&&count<width;++i){
                const auto &s=tmp[trace[i]];
                U sig=(s.rem^globalSearch::fingerprint[job[s.last]])*0x9e3779b97f4a7c15ULL;
                int h=int((sig>>33)%(W*8));
                if(stamp[h]==epoch)continue;
                stamp[h]=epoch;
                states[t][count++]=s;
            }
        }
        if(!top[1])return false;
        Route q=best;
        for(int j=1;j<=m;++j)q.a[back?l+m-j:l+j-1]=job[top[j]];
        q.measure();
        if(q.cost>budget || !rescue13::valid(q))abort();
        if(q.value()>bestValue){
            record(q);
            ++hits;
            return true;
        }
        return false;
    }
};
static Sweep solver;
void scan(double until,int mode){
    auto &d=solver;
    d.passes=d.probes=d.built=d.hits=0;
    defect::priceEdges(best.quality);
    while(elapsed()<until){
        int m=min(n,mode==4?60:mode==5?22:28+rnd(34));
        int l=1+rnd(n-m+1);
        float discount=mode==0?0:mode==1?.7f:mode==2?.98f:.67f+.03f*rnd(10);
        d.setUp(l,m,rnd(2),discount);
        d.run(mode==3?200:mode==4?26:64,until,.04f+.02f*rnd(6),mode>=6?.26f:0.f);
    }
}
}
