#define main old_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V9.cpp"
#undef main
#include "unshuffle.hpp"
int main(int,char **argv){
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
    for(int z=0;z<8;++z)if(mask>>z&1){
        seed=0xfacfe7103ad5f875ULL;
        cur=best=start;bestValue=best.value();
        double until=elapsed()+atof(argv[2]);
        if(!z)defect::campaign(until,defect::schedule().bridgeWidth);
        else{
            int width[]={0,3,8,16,6,6,16,28};
            int range[]={0,34,40,58,28,55,28,62};
            unshuffle::run(until,width[z],range[z],z<4?.27:.094);
        }
        if(!rescue13::valid(best)||best.cost>budget)return 3;
        using namespace unshuffle;
        cerr<<z<<' '<<visits<<' '<<attempts<<' '<<accepted<<' '<<united<<' '<<positive<<' '<<maxRuns<<'\n';
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
