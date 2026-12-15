// Replay a single frozen solution. The caller also runs the official scorer.
#define main archive_main
#include "../../solvers/CF2291A-Fusion-Slots-Astra-V20.2.cpp"
#undef main
#include "cut.hpp"
#include "clip.hpp"
#include "star.hpp"
#include "swaps.hpp"
#include "domino.hpp"
#include "front.hpp"
#include "escape.hpp"
#include "search.hpp"
int main(int argc,char **argv){
    if(argc!=5)return 1;
    readInput();
    prepare();
    Route s;
    ifstream input(argv[1]);
    for(int j=1;j<=n;++j)if(!(input>>s.a[j]))return 2;
    if(!rescue13::valid(s))return 3;
    s.measure();
    bool costs=s.cost>budget;
    double duration=stod(argv[2]);
    int count=stoi(argv[4]);
    for(int i=0;i<count;++i){
        int mode=argv[3][i]-'0';
        cross13::Stats stats;
        double beg=elapsed();
        Route r=cross13::improve(s,mode,costs,beg+duration,stats);
        double took=elapsed()-beg;
        if(!rescue13::valid(r))return 4;
        auto audit=r;audit.measure();
        if(audit.cost!=r.cost||audit.quality!=r.quality||audit.risk!=r.risk)return 5;
        cout<<mode<<' '<<stats.calls<<' '<<stats.choices<<' '<<stats.steps<<' '
            <<setprecision(9)<<took<<' '<<s.cost-budget<<' '<<r.cost-budget<<' '
            <<r.quality-s.quality<<' '<<r.risk-s.risk<<' '<<stats.room;
        for(int j=1;j<=n;++j)cout<<' '<<r.a[j];
        cout<<'\n';
    }
}
