#define main old_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V9.cpp"
#undef main
#include "twogaps.hpp"
int main(int,char**argv){
    readInput();
    prepare();
    Route start;
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();
    record(start);
    softBudget=budget;
    globalSearch::priceArcs();
    int mask=atoi(argv[3]);
    using namespace twoGaps;
    for(int i=0;i<8;++i)if((mask>>i)&1){
        best=cur=start;bestValue=start.value();seed=0xfacfe7103ad5f875ULL;
        double until=elapsed()+atof(argv[2]);
        if(!i)defect::campaign(until,defect::schedule().bridgeWidth);
        if(i>=1&&i<=4)twoGaps::run(until,i-1,6,.21);
        if(i>=5)twoGaps::run(until,i-5,3,.085);
        if(!rescue13::valid(best)||best.cost>budget)return 3;
        cerr<<i<<" "<<tries<<" "<<changes<<" "<<swaps<<" "<<far<<" "<<hasBoth<<" "<<better<<"\n";
        for(int j=1;j<=n;++j)cout<<best.a[j]<<(j==n?'\n':' ');
    }
}
