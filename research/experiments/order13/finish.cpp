#define main old_main
#include "../../solvers/CF2291A-Direct-Budget-Astra-V7.cpp"
#undef main
#include "wake.hpp"
int main(int argc,char**argv){
    readInput();prepare();
    Route r;ifstream f(argv[2]);
    for(int i=1;i<=n;++i)f>>r.a[i];
    r.measure();record(r);
    auto pts=[](){return exp(best.value())*100/(qsum+100000.*(n-1));};
    double in=pts();
    double begin=elapsed();
    wake13::run(begin+atof(argv[1]),argc-3,argv+3);
    assert(rescue13::valid(best));
    cerr<<fixed<<setprecision(6)<<in<<" "<<pts()<<" "<<pts()-in<<" sec "<<elapsed()-begin<<'\n';
    for(int i=1;i<=n;++i)cout<<best.a[i]<<" \n"[i==n];
}
