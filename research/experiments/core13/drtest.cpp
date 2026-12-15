#define main original_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V12.cpp"
#undef main
#include "doubleroot.hpp"
int main(int,char**argv){
    readInput();prepare();
    Route start;
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();
    double dur=atof(argv[2]);
    int mask=atoi(argv[3]);
    for(int m=0;m<10;++m)if(mask>>m&1){
        cur=best=start;bestValue=start.value();seed=0x8b33e463a91e3391ULL;
        dr::cnt={};
        if(!m)defect::campaign(elapsed()+dur,defect::schedule().bridgeWidth);
        else if(m==9){
            dr::setup(m);
            dr::driver.run(1,3,0,m,100);
        }else dr::run(m,elapsed()+dur);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.quality!=best.quality||q.cost!=best.cost||q.risk!=best.risk)return 3;
        auto &x=dr::cnt;
        cerr<<m<<" "<<x.roots<<" "<<x.steps<<" "<<x.tries<<" "<<x.valid<<" "<<x.wide
            <<" "<<x.macros<<" "<<x.moved<<" "<<x.big<<" "<<x.length<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
