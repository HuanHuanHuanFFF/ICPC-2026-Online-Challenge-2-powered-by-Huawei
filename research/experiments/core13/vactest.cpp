#define main original_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V14.cpp"
#undef main
#include "vacancy.hpp"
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
    for(int m=0;m<12;++m)if(mask>>m&1){
        cur=best=start;bestValue=start.value();seed=0xe7c3832700af6496ULL;
        vacancy::c={};
        if(!m)campaign(elapsed()+dur,width);
        else if(m==11)orbit(elapsed()+dur,width);
        else vacancy::run(elapsed()+dur,width,m);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.cost!=best.cost||q.quality!=best.quality||q.risk!=best.risk)return 3;
        for(int i=0;i<=n;++i)for(int j=0;j<=n;++j)if(tab[i][j].credit<0)abort();
        auto &r=vacancy::c;
        cerr<<m<<" "<<r.lines<<" "<<r.states<<" "<<r.moved<<" "<<r.paid<<" "<<r.maxDepth
            <<" "<<r.stepsAtClose<<" "<<r.wins<<" "<<r.large<<" "<<r.gain<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
