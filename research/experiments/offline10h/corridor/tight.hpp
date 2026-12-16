// C17. Minimize total charge on the C15 path graph, then maximize the tangent on its entire optimal face.
namespace Tide{
struct Packed{
    double count=0.,tied=0.;
    ll cost=0;
    Node node;
};
struct Tight{
    Sweep sweep;
    Packed row[2][H];
    unsigned track[N][H*2];
    double optimum,total,tied;
    ll minimum;
    void solve(const Plan&p,const Plan&q,Plan&out){
        double scale=max(1,p.g),risk=.000002*scale;
        sweep.init(p,q);
        row[0][0].tied=row[0][0].count=1.;
        row[0][0].cost=Cbase;
        row[0][0].node.size=1;row[0][0].node.f[0]={0,0.,0};
        for(int t=0;t<n;t++){
            Packed*prev=row[t&1],*next=row[1-(t&1)];
            int old=sweep.advance(p.a[t+1],q.a[t+1],t);
            for(int j=0;j<=sweep.w;j++){
                auto&v=next[j];v.count=v.tied=0.;v.cost=1LL<<61;v.node.size=0;
            }
            for(int i=0;i<=old;i++){
                auto&u=prev[i];
                for(int j=0;j<sweep.count[i];j++){
                    auto [dest,z]=sweep.edge[i][j];auto&v=next[dest];
                    v.count+=u.count;
                    ll current=u.node.f[0].output;
                    ll c=u.cost+current*V[z].p;
                    if(c>v.cost)continue;
                    if(c<v.cost)v.cost=c,v.tied=0.,v.node.size=0;
                    v.tied+=u.tied;
                    double best=-1.e100;int at=0;
                    for(int h=0;h<u.node.size;h++){
                        auto&par=u.node.f[h];auto edge=E[par.item][z];
                        double a=par.v+edge.g-risk*edge.e;
                        if(a>best){best=a;at=2*i+h;}
                    }
                    assert(v.node.size<2);
                    track[t][2*dest+v.node.size]=(at<<9)|z;
                    v.node.f[v.node.size++]={current+V[z].o,best,z};
                }
            }
        }
        auto&last=row[n&1][0];
        int at=last.node.size==2&&last.node.f[1].v>last.node.f[0].v;
        optimum=last.node.f[at].v;
        minimum=last.cost;total=last.count;tied=last.tied;
        out=p;
        for(int i=n-1;i>=0;i--){
            unsigned e=track[i][at];at=e>>9;
            out.a[i+1]=e&511;
        }
        out.assess();
    }
};
}
