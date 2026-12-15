#define main original_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V14.cpp"
#undef main
#include "endcaps.hpp"
int main(int,char**argv){
    readInput();prepare();Route start;
    ifstream f(argv[1]);for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();chainPath::reverseOrder=true;chainPath::cover();
    using namespace defect;
    int width=schedule().bridgeWidth;
    lens::style=globalSearch::numArcs>.859*n*(n-1)&&chainPath::chains.size()>.55*n&&!width;
    double dur=atof(argv[2]);int mask=atoi(argv[3]);
    using namespace caps;
    for(int m=0;m<12;++m)if(mask>>m&1){
        cur=best=start;bestValue=start.value();seed=0x6ac3e6d543447f03ULL;
        frames=expanded=offered=joined=taken=depthSum=both=0;
        if(m==0)orbit(elapsed()+dur,width);
        else if(m==11)twin::run(elapsed()+dur);
        else caps::run(elapsed()+dur,m,width);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.cost>budget||q.cost!=best.cost||q.quality!=best.quality||q.risk!=best.risk)return 3;
        cerr<<m<<" "<<frames<<" "<<expanded<<" "<<offered<<" "<<joined<<" "<<taken<<" "<<depthSum<<" "<<both<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
