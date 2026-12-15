#define main oldmain
#include "../../solvers/CF2291A-Relay-Search-Astra-V12.2.cpp"
#undef main
#include "aligncost.hpp"
int main(int,char**argv){
    readInput();prepare();
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>best.a[i];
    if(!f)return 2;
    best.measure();assert(rescue13::valid(best));
    double sec=elapsed();
    aligncost::preparePrices();
    const ll floor=chainPath::lower;
    int count[N]={};
    ll total=0;
    for(int i=1;i<=n;++i){
        int x=best.a[i];
        for(int c=0;c<aligncost::groups;++c)
            total+=aligncost::priceAt[x][aligncost::start[c]+count[c]];
        ++count[chainPath::owner[x]];
    }
    assert(floor*2+total==2*best.cost);
    static ll fees[N][N];
    for(int x=0;x<=n;++x)fill_n(fees[x],n+1,chainPath::big);
    for(int x=1;x<=n;++x){
        if(lo[x]==1)fees[0][x]=aligncost::charge4(0,x);
        if(hi[x]==n)fees[x][0]=aligncost::charge4(x,0);
        for(int y:goodNext[x])fees[x][y]=aligncost::charge4(x,y);
    }
    double tp=elapsed();
    ll used=0;
    for(int i=0;i<=n;++i){
        int x=best.a[i],y=best.a[i+1];
        assert(fees[x][y]<chainPath::big);
        used+=fees[x][y];
    }
    assert(used<=2*total);
    double points=1.e2*exp(best.value())/(qsum+1.e5*(n-1));
    for(int k=0;k<2;++k){
        auto price=[&](int i,int j){
            if(fees[i][j]>=chainPath::big)return 1e9;
            return edge[i][j].risk*2.e-6-edge[i][j].gain/double(best.quality)+
                   k*fees[i][j]*.25/budget;
        };
        auto [low,row]=minAssignment(n+1,price);
        double current=0;
        int hit=0;
        for(int i=0;i<=n;++i){
            int x=best.a[i],y=best.a[i+1];
            current+=price(x,y);
            hit+=row[y]==x;
        }
        double slack=(best.cost-floor-k*used*.25)/budget;
        double delta=current-low+slack;
        cout<<k<<" "<<tp-sec<<" "<<points*expm1(delta)<<" "<<(current-low)*points
            <<" "<<slack*points<<" "<<double(hit)/(n+1)<<" "<<aligncost::groups<<"\n";
    }
}
