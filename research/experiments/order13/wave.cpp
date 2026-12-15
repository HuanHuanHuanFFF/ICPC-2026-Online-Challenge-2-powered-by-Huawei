#define main old_main
#include "../../solvers/CF2291A-Direct-Budget-Astra-V7.cpp"
#undef main
#include "iso.hpp"
#define ORDER13_VERIFY
#include "wave.hpp"
int main(int argc,char**argv){
    readInput();prepare();
    for(int i=0;i<5;++i)for(bool rev:{false,true})construct(rev,i);
    auto pts=[](){return 100.*exp(bestValue)/(qsum+100000.*(n-1));};
    globalSearch::priceArcs();
    int width=argc>1?atoi(argv[1]):76;
    double t=elapsed();
    chainPath::solve(false,width,10);chainPath::solve(true,width,10);
    double sc=pts(),tc=elapsed()-t;
    bestValue=-INF;cheapest=best=Route{};
    iso13::Projection p;p.init(argc>2&&atoi(argv[2]));
    double st=elapsed();
    wave13::grow(p,false,1.,width,10.);
    wave13::grow(p,true,1.,width,10.);
    double sw=pts(),tw=elapsed()-st;
    double w=elapsed();
    wave13::grow(p,false,0.,width,10.,false);
    wave13::grow(p,true,0.,width,10.,false);
    cerr<<fixed<<setprecision(6)<<sc<<' '<<sw<<' '<<sw-sc<<' '<<tc<<' '<<tw<<' '<<double(cheapest.cost)/budget<<' '<<elapsed()-w<<'\n';
    for(int i=1;i<=n;++i)cout<<best.a[i]<<" \n"[i==n];
}
