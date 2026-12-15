#define main old_main
#include "../../solvers/CF2291A-Direct-Budget-Astra-V7.cpp"
#undef main
#include "pressure.hpp"
int main(int argc,char**argv){
    readInput();prepare();Route s;ifstream f(argv[2]);
    for(int i=1;i<=n;++i)f>>s.a[i];
    s.measure();record(s);
    pressure13::run(elapsed()+atof(argv[1]),argc-3,argv+3);
    assert(rescue13::valid(best));
    using namespace pressure13;
    cerr<<tests<<' '<<hits<<' '<<cnt<<' '<<temp0<<' '<<100*(exp(best.value())-exp(s.value()))/(qsum+100000.*(n-1))<<'\n';
    for(int i=1;i<=n;++i)cout<<best.a[i]<<" \n"[i==n];
}
