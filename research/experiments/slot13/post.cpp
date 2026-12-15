// Offline harness only: read the exact same V5 incumbent for each post-pass.
#define main v5_unused_entry
#include "../../solvers/CF2291A-Legacy-Start-Unknown-V5.cpp"
#undef main
#include "slot13.hpp"

int main(int argc,char** argv) {
    if(argc<5) return 2;
    readInput();
    prepare();
    ifstream route(argv[1]);
    Route s;
    for(int i=1;i<=n;++i) if(!(route>>s.a[i])) return 3;
    s.measure();
    if(s.cost>budget) return 4;
    record(s);
    string pick=argv[2];
    int ms=atoi(argv[3]);
    slot13::Options opt;
    opt.pick=pick=="blind" ? slot13::Blind : pick=="live" ? slot13::Live : slot13::Structured;
    opt.maxRounds=atoi(argv[4]);
    opt.subsets=pick!="full";
    opt.blocks=pick!="unit";
    if(argc>=6) opt.rng=unsigned(atoi(argv[5]));
    double t=elapsed();
    auto h=slot13::run(t+ms*.001,opt);
    double sec=elapsed()-t;
    cerr<<"t="<<round(sec*1e6)/1000<<" passes="<<h.passes<<" active="<<h.active
        <<" live="<<h.live<<" span="<<h.span<<" components="<<h.components
        <<" match="<<h.match<<" wins="<<h.wins<<" arcs="<<h.arcs
        <<" moves="<<h.moves<<" cycles="<<h.cycles<<" maxCycle="<<h.maxCycle
        <<" far="<<h.far<<" over="<<h.wholeOver<<" subset="<<h.subset
        <<" maxCross="<<h.maxCross<<" maxError2="<<h.maxError2;
    for(int i=1;i<=n;++i) cout<<best.a[i]<<(i==n?'\n':' ');
}
