#define main original_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V14.cpp"
#undef main
#include "bottleneck.hpp"
#include "weld.hpp"
int main(int,char**argv){
    readInput();prepare();Route start;
    ifstream f(argv[1]);for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    double dur=atof(argv[2]);int mask=atoi(argv[3]);
    for(int i=0;i<16384;++i)globalSearch::gumbel[i]=-log(noise[i]);
    using namespace bottleneck;
    for(int m=0;m<4;++m)if(mask>>m&1){
        cur=best=start;bestValue=start.value();
        double begin=elapsed();
        if(m)weld::solve(begin+dur,m);else run(begin+dur,m);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.cost!=best.cost||q.quality!=best.quality||q.risk!=best.risk)return 3;
        cerr<<m<<" "<<jump<<" "<<gap<<" "<<tries<<" "<<forced<<" "<<solutions<<" "<<lastChoice
            <<" "<<weld::depthReached<<" "<<elapsed()-begin<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
