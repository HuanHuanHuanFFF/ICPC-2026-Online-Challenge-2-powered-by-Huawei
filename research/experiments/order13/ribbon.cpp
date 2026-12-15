#define main old_main
#include "../../solvers/CF2291A-Direct-Budget-Astra-V7.cpp"
#undef main
#include "ribbon.hpp"
int main(int argc,char** argv){
    readInput();prepare();
    for(int i=0;i<5;++i)for(bool j:{false,true})construct(j,i);
    if(argc>2&&argv[2][0]!='-'){
        ifstream f(argv[2]);Route v;
        for(int i=1;i<=n;++i)f>>v.a[i];v.measure();record(v);
    }
    const double start=elapsed(),span=atof(argv[1]);
    auto pts=[](){return exp(best.value())*100/(qsum+100000.*(n-1));};
    double in=pts();
    if(argc>3&&argv[3][0]=='x')twin::run(start+span);
    else ribbon13::run(start+span,argc>3?atof(argv[3]):1.,argc>4?atof(argv[4]):1.,argc>5?atof(argv[5]):1.);
    cerr<<fixed<<setprecision(5)<<in<<" -> "<<pts()<<" d "<<pts()-in<<" s "<<ribbon13::sweeps<<" ch "<<ribbon13::changed<<" mx "<<ribbon13::largest<<" of "<<ribbon13::offset<<"\n";
    assert(rescue13::valid(best));
    for(int i=1;i<=n;++i)cout<<best.a[i]<<" \n"[i==n];
}
