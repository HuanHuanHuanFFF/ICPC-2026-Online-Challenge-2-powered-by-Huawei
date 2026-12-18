// C30. Optimize an interpolation and one continuation pivot together.
namespace FloatPath {
struct Choice{
    int tail,pivot;
    double closed,open;
};
struct State{
    ll output;
    int size;
    Choice f[2];
};
struct Engine{
    Tide::Sweep sweep;
    State row[2][Tide::H];
    unsigned trace[N][4*Tide::H];
    int labels;
    double projected;
    int solve(const Plan&p,const Plan&q,Plan&answer,int old[],int fresh[],bool restricted,double beta){
        double risk=.000002*price,fee=price*invB;
        sweep.init(p,q);labels=0;
        row[0][0]={0,1,{{0,-1,0.,-1.e80}}};
        for(int t=0;t<n;t++){
            State*prev=row[t&1],*next=row[1-(t&1)];
            int k=sweep.advance(p.a[t+1],q.a[t+1],t);
            for(int j=0;j<=sweep.w;j++)next[j].size=0;
            for(int i=0;i<=k;i++){
                auto&a=prev[i];
                for(int r=0;r<sweep.count[i];r++){
                    auto [dest,x]=sweep.edge[i][r];auto&z=next[dest];
                    int d=z.size++;z.output=a.output+V[x].o;
                    Choice c={x,-1,-1.e80,-1.e80};int lo=-1,hi=-1;
                    double toll=fee*(a.output*V[x].p);
                    for(int h=0;h<a.size;h++){
                        auto&b=a.f[h];int v=b.tail,at=i*4+h*2;
                        auto e=E[v][x];double arc=e.g-risk*e.e-toll;
                        double value=b.closed+arc;
                        if(value>c.closed)c.closed=value,lo=at;
                        double extension=b.open+arc;
                        if(extension>c.open)c.open=extension,c.pivot=b.pivot,hi=at+1;
                        int w=W[v][x];
                        if(v&&w<0&&w>-Ledger::S/2&&old[v]!=x&&(!restricted||fresh[v]==x)){
                            double offer=value-beta*w;
                            if(offer>c.open)c.open=offer,c.pivot=v,hi=at;
                        }
                    }
                    int key=dest*4+d*2;
                    z.f[d]=c;trace[t][key]=(lo<<9)|x;
                    if(hi>=0)trace[t][key+1]=(hi<<9)|x;
                    ++labels;
                }
            }
        }
        auto&a=row[n&1][0];
        int best=a.size==2&&a.f[1].open>a.f[0].open;
        int pivot=a.f[best].pivot;
        if(pivot<0)return -1;
        projected=a.f[best].open;
        answer=p;
        for(int t=n-1,at=best*2+1;t>=0;t--){
            unsigned h=trace[t][at];
            answer.a[t+1]=h&511;at=h>>9;
        }
        answer.assess();
        return pivot;
    }
};
}
