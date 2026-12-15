#define main v5_entry
#include "../../solvers/CF2291A-Legacy-Start-Unknown-V5.cpp"
#undef main
#define ORBIT_CHECK
#include "orbits.hpp"
int main(int argc,char**argv){
    if(argc<4)return 1;
    readInput();
    prepare();
    Route s;
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>s.a[i];
    if(!f)return 2;
    s.measure();
    record(s);
    globalSearch::priceArcs();
    double dur=atof(argv[2]);
    for(int i=0;i<5;++i)if(atoi(argv[3])>>i&1){
        best=s;bestValue=s.value();
        seed=0x123456789abcdefULL;
        orbits::calls=orbits::wins=orbits::reopened=0;
        if(i==4)relink::search(elapsed()+dur);
        else orbits::run(elapsed()+dur,i>0,i!=2,i==3?6:4);
        cerr<<i<<" "<<orbits::calls<<" "<<orbits::wins<<" "<<orbits::reopened<<"\n";
        for(int v=1;v<=n;++v)cout<<best.a[v]<<(v==n?'\n':' ');
    }
}
