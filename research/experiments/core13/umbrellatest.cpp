#define main original_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V13.cpp"
#undef main
#include "umbrella.hpp"
#include "avalanche.hpp"
int main(int,char**argv){
    readInput();prepare();Route start;
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();chainPath::reverseOrder=true;chainPath::cover();
    int width=defect::schedule().bridgeWidth;
    defect::lens::style=globalSearch::numArcs>.859*n*(n-1)&&chainPath::chains.size()>.55*n&&!width;
    double dur=atof(argv[2]);int mask=atoi(argv[3]);
    for(int m=0;m<13;++m)if(mask>>m&1){
        cur=best=start;bestValue=start.value();seed=0x4a2bf7509c1c81afULL;
        umbrella::obs={};
        if(!m)defect::surge(elapsed()+dur,width);
        else if(m==11)avalanche::run(elapsed()+dur,3,width);
        else if(m==12)defect::tide(elapsed()+dur,width);
        else umbrella::run(elapsed()+dur,width,m);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||best.cost>budget||q.risk!=best.risk||q.cost!=best.cost||q.quality!=best.quality)return 4;
        auto &o=umbrella::obs;
        cerr<<m<<" "<<o.rounds<<" "<<o.shellCount<<" "<<o.shellSpan<<" "<<o.hit<<" "
            <<o.large<<" "<<o.accepted<<" "<<o.steps<<" "<<o.deficit<<"\n";
        for(int j=1;j<=n;++j)cout<<best.a[j]<<(j==n?'\n':' ');
    }
}
