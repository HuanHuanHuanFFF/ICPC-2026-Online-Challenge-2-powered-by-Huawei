#define main original_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V13.cpp"
#undef main
#include "dwell.hpp"
int main(int,char**argv){
    readInput();prepare();Route start;
    ifstream f(argv[1]);for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();
    chainPath::reverseOrder=true;chainPath::cover();
    using namespace defect;
    int width=schedule().bridgeWidth;
    lens::style=globalSearch::numArcs>.859*n*(n-1)&&chainPath::chains.size()>.55*n&&!width;
    double dur=atof(argv[2]);int mask=atoi(argv[3]);
    for(int m=0;m<13;++m)if(mask>>m&1){
        cur=best=start;bestValue=start.value();seed=0xe7c3832700af6496ULL;
        dwell::ticks=dwell::returns=dwell::migrations=dwell::expansions=dwell::land=0;
        if(m)dwell::run(elapsed()+dur,width,m);
        else if(width||lens::style)campaign(elapsed()+dur,width);else tide(elapsed()+dur,width);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.cost!=best.cost||q.quality!=best.quality||q.risk!=best.risk)return 3;
        cerr<<m<<" "<<dwell::ticks<<" "<<dwell::returns<<" "<<dwell::migrations<<" "<<dwell::expansions
            <<" "<<dwell::land<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
