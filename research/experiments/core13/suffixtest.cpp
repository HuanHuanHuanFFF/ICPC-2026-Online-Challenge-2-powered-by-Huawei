#define main old_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V10.cpp"
#undef main
#include "suffix.hpp"
int main(int,char**argv){
    readInput();prepare();
    Route start;
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();
    int mask=atoi(argv[3]);
    for(int i=0;i<9;++i)if(mask>>i&1){
        cur=best=start;bestValue=start.value();seed=0xfacfe7103ad5f875ULL;
        double end=elapsed()+atof(argv[2]);
        if(i==7)defect::surge(end,defect::schedule().bridgeWidth);
        else if(i==8)relink::polish(end,true);
        else sweep13::scan(end,i);
        auto &s=sweep13::solver;
        if(!rescue13::valid(best)||best.cost>budget)return 3;
        if(i>=7)cerr<<i<<"\n";
        else cerr<<i<<" "<<s.passes<<" "<<s.hits<<" "<<s.built<<" "<<s.probes<<"\n";
        for(int j=1;j<=n;++j)cout<<best.a[j]<<(j==n?'\n':' ');
    }
}
