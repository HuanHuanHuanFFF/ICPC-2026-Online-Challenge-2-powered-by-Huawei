#define main oldmain
#include "../../solvers/CF2291A-Relay-Search-Astra-V16.cpp"
#undef main
#include "shuttle.hpp"
int main(int,char **argv){
    readInput();prepare();Route start;
    ifstream f(argv[1]);for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();chainPath::reverseOrder=true;chainPath::cover();
    using namespace defect;
    int width=schedule().bridgeWidth;
    lens::style=globalSearch::numArcs>.859*n*(n-1)&&chainPath::chains.size()>.55*n&&!width;
    double dur=atof(argv[2]);int mask=atoi(argv[3]);
    for(int i=0;i<10;++i)if(mask>>i&1){
        best=cur=start;bestValue=start.value();seed=0xb5d3995b8d96d5efULL;
        auto &b=shuttle::logbook;b={};
        if(!i)orbit(elapsed()+dur,width);
        else shuttle::run(elapsed()+dur,width,i);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.cost>budget||q.cost!=best.cost||q.quality!=best.quality||q.risk!=best.risk)return 3;
        cerr<<i<<" "<<b.roots<<" "<<b.layers<<" "<<b.valid<<" "<<b.accepted<<" "
            <<b.progress<<" "<<b.multi<<" "<<b.steps<<" "<<b.attempts<<" "<<b.high<<" "<<b.cum<<"\n";
        for(int j=1;j<=n;++j)cout<<best.a[j]<<(j==n?'\n':' ');
    }
}
