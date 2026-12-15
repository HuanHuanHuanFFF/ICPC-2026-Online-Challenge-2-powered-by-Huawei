// Offline bound on the log gap to a feasible incumbent. Pay a nonnegative
// toll in the assignment if a successor link crosses chains. Refund it for
// the same link in the two-chain projection, even if another chain intervenes.
#define main competition_main
#include "../../solvers/CF2291A-Fusion-Slots-Astra-V21.cpp"
#undef main

namespace adjacent {
using namespace chainPath;
double arc[N][N],toll[N][N],dist[N][N][2],unit;
bool refunded[N][N];
unsigned char pathSide[N][N][2];

double cost(const vector<int>& a,const vector<int>& b){
    const int h=int(a.size()),w=int(b.size());
    const int spare=n-h-w;
    for(int i=h;i>=0;--i)for(int j=w;j>=0;--j){
        int x=i<h?a[i]:0,y=j<w?b[j]:0;
        int t=i+j+1;
        if(!x&&!y){dist[i][j][0]=dist[i][j][1]=0.;continue;}
        double u=INF,v=INF;
        if(x&&!earlier(y,x)&&t<=hi[x]&&t+spare>=lo[x])
            u=dist[i+1][j][0]+fee[x][y]*unit;
        if(y&&!earlier(x,y)&&t<=hi[y]&&t+spare>=lo[y])
            v=dist[i][j+1][1]+fee[y][x]*unit;
        double p=v-(i && y?toll[a[i-1]][y]:0.);
        double q=u-(j && x?toll[b[j-1]][x]:0.);
        dist[i][j][0]=min(u,p);pathSide[i][j][0]=p<u;
        dist[i][j][1]=min(q,v);pathSide[i][j][1]=v<q;
    }
    assert(dist[0][0][0]<INF/2);
    int i=0,j=0,last=0,side=0;
    while(i<h||j<w){
        int next=pathSide[i][j][side];
        int x=next?b[j++]:a[i++];
        if(last&&next!=side)refunded[last][x]=true;
        side=next;last=x;
    }
    return dist[0][0][0];
}

void run(int passes,double scale){
    prepareChains(false);
    assert(trace(best)==best.cost&&lower<=best.cost);
    unit=1./(budget*edgeScale);
    double gain=1./(best.quality*edgeScale),risk=2.e-6/edgeScale;
    for(int i=0;i<=n;++i)for(int j=0;j<=n;++j){
        arc[i][j]=globalSearch::loss[i][j]>1.e20?INF:risk*edge[i][j].risk-gain*edge[i][j].gain;
    }
    double value=0;
    for(int i=0;i<=n;++i)value+=arc[best.a[i]][best.a[i+1]];
    assert(abs(value)<1.e25);
    double headroom=(best.cost-lower)*unit,root=0.,strong=INF;
    cout<<setprecision(11);
    for(int it=0;it<passes;++it){
        memset(refunded,0,sizeof refunded);
        auto [v,match]=minAssignment(n+1,[](int i,int j){return arc[i][j]+toll[i][j];});
        double refund=0;
        for(int i=0;i<int(chains.size());++i)
            for(int j=0;j<i;++j)refund+=cost(chains[i],chains[j]);
        if(!it){assert(abs(refund)<1e-6);root=value-v;}
        double gap=value+headroom-v-refund;
        assert(gap>=-1e-5);
        // A path of the original problem must receive at least all of
        // its crossing-link tolls in the projected walks.
        double check=headroom;
        for(int i=1;i<n;++i)check-=toll[best.a[i]][best.a[i+1]];
        assert(refund<=check+1.e-5);
        strong=min(strong,gap);
        if(it==0||it+1==passes||it==7||it==15)
            cout<<it<<","<<chains.size()<<","<<edgeScale*headroom<<","<<edgeScale*root<<","
                <<edgeScale*gap<<","<<edgeScale*strong<<","<<elapsed()<<"\n";
        double step=scale/sqrt(1.+it);
        for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)if(owner[i]!=owner[j]){
            int signal=(match[j]==i)-int(refunded[i][j]);
            toll[i][j]=max(0.,toll[i][j]+step*signal);
        }
    }
}
}

int main(int argc,char**argv){
    if(argc!=4)return 1;
    readInput();prepare();Route r;
    ifstream f(argv[1]);for(int i=1;i<=n;++i)f>>r.a[i];
    if(!f)return 2;
    r.measure();record(r);
    assert(rescue13::valid(best)&&best.cost<=budget&&best.quality>0);
    globalSearch::priceArcs();
    adjacent::run(atoi(argv[2]),atof(argv[3]));
}
