// C14-15. A and B are permutations of tasks 1..n. Cut t has states d=0..w_t.
// A_t minus its d worst B ranks, plus d best ranks outside. Two transitions per state.
namespace Tide{
constexpr int H=N/2+2;
struct Gate{int to,item;};
struct Sweep{
    int a[N],b[N];       // positions of tasks in A and B
    int missing[H],excess[H],w=0,width=0,volume=0;
    Gate edge[H][2];int count[H];
    void init(const Plan&p,const Plan&q){
        w=width=volume=0;
        for(int i=1;i<=n;i++){a[p.a[i]]=i;b[q.a[i]]=i;}
    }
    // Build adjacency for old layer, then advance w to the next layer.
    int advance(int x,int y,int t){
        int v=w;
        if(b[x]<=t){v=0;while(missing[v]!=x)++v;}
        int nw=w+int(b[x]>t+1)-int(a[y]<=t);
        for(int d=0;d<=w;d++){
            bool early=v<d;
            int base=d-int(early),z=x;
            if(d&&(early||b[excess[d-1]]<b[x]))z=excess[d-1];
            edge[d][0]={base,z};
            count[d]=1;
            if(base<nw&&(early||d==w||b[x]>b[excess[d]])){
                edge[d][1]={base+1,d==w?y:missing[d]};
                count[d]=2;
            }
        }
        int h=w;
        if(v<w){for(int i=v+1;i<w;i++)missing[i-1]=missing[i];--h;}
        if(a[y]>t+1)missing[h++]=y;
        assert(h==nw);
        h=w;
        if(a[y]<=t){assert(h>0&&excess[h-1]==y);--h;}
        if(b[x]>t+1){
            int j=h++;
            while(j&&b[excess[j-1]]<b[x]){excess[j]=excess[j-1];--j;}
            excess[j]=x;
        }
        assert(h==nw);
        int old=w;w=nw;width=max(width,w);volume+=w;return old;
    }
};
struct Label{ll output;double v;int item;};
struct Node{Label f[2];int size;};
struct Engine{
    Sweep sweep;
    Node row[2][H];
    unsigned track[N][H*2];
    double optimum;
    int states,labels;
    // Tangent value G - H*(risk/500000 + variable_cost/B) using scaled units.
    void solve(const Plan&p,const Plan&q,Plan&result){
        double scale=max(1,p.g),risk=.000002*scale,fee=scale*invB;
        sweep.init(p,q);states=labels=0;
        row[0][0].size=1;row[0][0].f[0]={0,0.,0};
        for(int t=0;t<n;t++){
            Node*prev=row[t&1],*next=row[1-(t&1)];
            int old=sweep.advance(p.a[t+1],q.a[t+1],t);
            for(int j=0;j<=sweep.w;j++)next[j].size=0;
            for(int i=0;i<=old;i++){
                ++states;
                auto&u=prev[i];
                for(int j=0;j<sweep.count[i];j++){
                    auto [dest,z]=sweep.edge[i][j];
                    double best=-1.e100;int at=0;
                    for(int h=0;h<u.size;h++){
                        auto&v=u.f[h];auto edge=E[v.item][z];
                        double a=v.v+edge.g-risk*edge.e;
                        if(a>best){best=a;at=2*i+h;}
                    }
                    ll current=u.f[0].output;
                    auto&v=next[dest];
                    assert(v.size<2);
                    track[t][2*dest+v.size]=(at<<9)|z;
                    v.f[v.size++]={current+V[z].o,best-fee*(current*V[z].p),z};
                    ++labels;
                }
            }
        }
        auto&last=row[n&1][0];
        int at=last.size==2&&last.f[1].v>last.f[0].v;
        optimum=last.f[at].v;
        result=p;
        for(int i=n-1;i>=0;i--){
            unsigned e=track[i][at];at=e>>9;
            result.a[i+1]=e&511;
        }
        result.assess();
    }
};
}
