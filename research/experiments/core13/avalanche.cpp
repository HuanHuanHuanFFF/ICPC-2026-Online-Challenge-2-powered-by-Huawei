#define main original_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V13.cpp"
#undef main
#include "avalanche.hpp"
int main(int,char**argv){
    readInput();prepare();
    Route start;
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();
    chainPath::reverseOrder=true;chainPath::cover();
    int width=defect::schedule().bridgeWidth;
    defect::lens::style=globalSearch::numArcs>.859*n*(n-1)&&chainPath::chains.size()>.55*n&&!width;
    double dur=atof(argv[2]);int mask=atoi(argv[3]);
    for(int m=0;m<10;++m)if(mask>>m&1){
        cur=best=start;bestValue=start.value();seed=0x382551369ba100afULL;
        avalanche::meter={};
        if(m)avalanche::run(elapsed()+dur,m,width);
        else defect::surge(elapsed()+dur,width);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||best.cost>budget||q.risk!=best.risk||q.cost!=best.cost||q.quality!=best.quality)return 4;
        auto &z=avalanche::meter;
        cerr<<m<<" "<<z.attacks<<" "<<z.tried<<" "<<z.success<<" "<<z.landed<<" "
            <<z.large<<" "<<z.peak<<" "<<z.closed<<" "<<z.work<<" "<<z.gain<<"\n";
        for(int j=1;j<=n;++j)cout<<best.a[j]<<(j==n?'\n':' ');
    }
}
