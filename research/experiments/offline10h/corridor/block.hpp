// C32. Dynamic candidate rank d in piece counts. Physical deadlines use used task length, not d.
namespace Pieces{
struct Block{
    int start,stop,head,tail,l,r,output,price;
};
struct Label{
    int last,pivot;
    double low,high;
};
struct Row{Label f[2];int count,len;ll output;};
struct Solver{
    Tide::Sweep sweep;
    Block b[N];
    int who[N],a[N],q[N],size,labels;
    unsigned trace[N][4*Tide::H];
    Row row[2][Tide::H];
    double optimum,extra;
    void setup(const Plan&p,const Plan&other,int split){
        int rank[N];
        for(int i=1;i<=n;i++)rank[other.a[i]]=i;
        size=0;b[0]={};
        for(int i=1;i<=n;){
            int start=i++,delta=rank[p.a[start]]-start;
            while(i<=n&&rank[p.a[i]]==i+delta)++i;
            int t=start;
            while(t<i){
                int end=i;
                if(split>0&&delta){
                    if(t-start<split||i-t<=split)end=t+1;
                    else end=i-split;
                }
                auto&v=b[++size];
                v={t,end-1,p.a[t],p.a[end-1],1,n,0,0};
                for(int j=t;j<end;j++){
                    int x=p.a[j];who[x]=size;
                    v.output+=V[x].o;v.price+=V[x].p;
                    v.l=max(v.l,V[x].l-j+t);v.r=min(v.r,V[x].r-j+t);
                }
                t=end;
            }
        }
        int prev=0,z=0;
        sweep.w=sweep.width=sweep.volume=0;
        for(int i=1;i<=n;i++){
            int x=who[other.a[i]];
            if(x!=prev){
                q[++z]=x;prev=x;sweep.a[z]=z;sweep.b[x]=z;
            }
        }
        assert(z==size);
    }
    // p is the donor whose actual new seams can be credited. If open=false optimize closed value.
    bool solve(const Plan&p,const Plan&other,Plan&answer,double H,int&pivot,bool open,double beta,int split=0){
        double risk=.000002*H,fee=H*invB;
        setup(p,other,split);labels=0;
        row[0][0].f[0]={0,-1,0.,-1.e80};
        row[0][0].count=1;row[0][0].len=0;row[0][0].output=0;
        for(int t=0;t<size;t++){
            Row *src=row[t&1],*dst=row[1-(t&1)];
            int k=sweep.advance(t+1,q[t+1],t);
            for(int i=0;i<=sweep.w;i++)dst[i].count=0;
            for(int i=0;i<=k;i++){
                auto&u=src[i];if(!u.count)continue;
                for(int j=0;j<sweep.count[i];j++){
                    auto [e,x]=sweep.edge[i][j];
                    const auto&blk=b[x];
                    int r=u.len+1;
                    if(r<blk.l||r>blk.r)continue;
                    auto&v=dst[e];int slot=v.count++;
                    v.len=u.len+blk.stop-blk.start+1;
                    v.output=u.output+blk.output;
                    auto&c=v.f[slot];
                    c={x,-1,-1.e80,-1.e80};
                    double toll=fee*(u.output*blk.price);
                    int from=-1,bonus=-1;
                    for(int h=0;h<u.count;h++){
                        auto&f=u.f[h];
                        int left=b[f.last].tail,right=blk.head;
                        auto arc=E[left][right];int prev=4*i+2*h;
                        double change=arc.g-risk*arc.e-toll;
                        double score=f.low+change;
                        if(score>c.low)c.low=score,from=prev;
                        if(!open)continue;
                        double keep=f.high+change;
                        if(keep>c.high)c.high=keep,c.pivot=f.pivot,bonus=prev+1;
                        if(left&&x==f.last+1&&sweep.b[x]!=sweep.b[f.last]+1){
                            int debt=W[left][right];
                            if(debt<0&&debt>-Ledger::S/2&&score-beta*debt>c.high)
                                c.high=score-beta*debt,c.pivot=left,bonus=prev;
                        }
                    }
                    int id=4*e+2*slot;
                    trace[t][id]=(from<<9)|x;
                    if(bonus>=0)trace[t][id+1]=(bonus<<9)|x;
                    ++labels;
                }
            }
        }
        auto&end=row[size&1][0];assert(end.count);
        int best=-1;optimum=-1.e80;
        for(int i=0;i<end.count;i++){
            double now=open?end.f[i].high:end.f[i].low;
            if(now>optimum)best=i,optimum=now;
        }
        if(best<0)return false;
        pivot=end.f[best].pivot;int at=2*best+open,next=n+1;
        answer.a[0]=answer.a[n+1]=0;
        for(int t=size-1;t>=0;t--){
            unsigned z=trace[t][at];at=z>>9;
            auto&v=b[z&511];int count=v.stop-v.start+1;
            next-=count;copy_n(p.a+v.start,count,answer.a+next);
        }
        assert(next==1);answer.assess();return true;
    }
};
}
