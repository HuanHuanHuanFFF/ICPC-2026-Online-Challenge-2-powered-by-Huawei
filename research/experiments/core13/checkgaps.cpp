#define main old_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V9.cpp"
#undef main
#include "twogaps.hpp"
// Compare the best unbudgeted joint transfer under a frozen tangent to
// enumerating, constructing, and independently checking every possible transfer.
int main(){
    using namespace twoGaps;
    long long checked=0,legal=0;
    double err=0;
    budget=10000000000000LL;
    qsum=105000;
    for(int it=0;it<400;++it){
        n=5+rnd(19);
        cur=Route{};
        for(int x=1;x<=n;++x){
            cur.a[x]=x;
            lo[x]=1+rnd(x);hi[x]=x+rnd(n-x+1);
            len[x]=rnd(50001);price[x]=1+rnd(10000);
            pred[x].clear();succ[x].clear();
        }
        for(int i=1;i<=n;++i)for(int j=1;j<=n;++j){
            edge[i][j]={rnd(100001),rnd(1001)};
            if(i<j&&!rnd(12))succ[i].push_back(j),pred[j].push_back(i);
        }
        cur.measure();
        edgeScale=.033;
        defect::priceEdges(cur.quality);unit=defect::unitCost;
        for(int tt=0;tt<50;++tt){
            int l=1+rnd(n),r=1+rnd(n);
            if(!init(l,1+rnd(4),r,1+rnd(4)))continue;
            Choice opt=scan(0,false);
            assert(opt.first>=0);
            Route x;
            rebuild(x,opt.first,opt.i,opt.j);
            assert(rescue13::valid(x)&&x.cost==cur.cost+opt.cost);
            double top=-INF;
            for(int e=0;e<2;++e)for(int i=0;i<=m;++i)for(int j=i;j<=m;++j){
                Route z;
                rebuild(z,e,i,j);
                ++checked;
                if(rescue13::valid(z)){
                    ++legal;
                    double g=(z.quality-cur.quality)/double(cur.quality)-
                        2.e-6*(z.risk-cur.risk)-(z.cost-cur.cost)/double(budget);
                    top=max(top,g/edgeScale);
                }
            }
            err=max(err,abs(top-opt.value));
            assert(err<.00002);
        }
    }
    cout<<checked<<" candidates "<<legal<<" legal, error "<<err<<'\n';
}
