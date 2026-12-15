#define main old_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V10.cpp"
#undef main
#include "reflect.hpp"
int main(int,char**argv){
    readInput();
    prepare();
    Route start;
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);
    softBudget=budget;
    globalSearch::priceArcs();
    chainPath::cover();
    int mask=atoi(argv[3]);
    for(int mode=0;mode<4;++mode)if(mask>>mode&1){
        seed=0xfacfe7103ad5f875ULL;
        cur=best=start;bestValue=best.value();
        auto &s=reflect13::solver;
        double until=elapsed()+atof(argv[2]);
        if(mode==3)defect::campaign(until,defect::schedule().bridgeWidth);
        else s.run(until,mode);
        if(!rescue13::valid(best)||best.cost>budget)return 3;
        if(mode==3)cerr<<mode<<"\n";
        else cerr<<mode<<" "<<s.rounds<<" "<<s.passes<<" "<<s.met<<" "<<s.conflicts
                 <<" "<<s.legal<<" "<<s.derived<<" "<<s.updates<<" "<<s.topWalk-start.value()
                 <<" "<<s.topDecoded-start.value()<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
