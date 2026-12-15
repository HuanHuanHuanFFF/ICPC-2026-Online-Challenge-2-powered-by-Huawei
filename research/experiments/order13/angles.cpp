#define main old_main
#include "../../solvers/CF2291A-Direct-Budget-Astra-V7.cpp"
#undef main
#include "iso.hpp"
#define WAVE_FORCE
#define ORDER13_VERIFY
#include "wave.hpp"
int main(int argc,char**argv){
    readInput();prepare();
    for(int i=0;i<5;++i)for(bool rev:{false,true})construct(rev,i);
    globalSearch::priceArcs();
    iso13::Projection p;p.init(true);
    auto pts=[](){return 100.*exp(bestValue)/(qsum+100000.*(n-1));};
    auto reset=[](){best=cheapest=Route{};bestValue=-INF;};
    int width=argc>1?atoi(argv[1]):76;
    cerr<<fixed<<setprecision(7);
    Route ans;double hi=0;
    for(double q:{0.,.45,.75,1.,1.35,1.85,2.75}){
        reset();
        double now=elapsed();
        for(bool rev:{false,true})wave13::grow(p,rev,q,width,20.,q>0.);
        cerr<<q<<' '<<pts()<<' '<<best.cost/double(budget)<<' '<<cheapest.cost/double(budget)<<' '<<elapsed()-now<<'\n';
        if(pts()>hi)ans=best,hi=pts();
    }
    for(int i=1;i<=n;++i)cout<<ans.a[i]<<" \n"[i==n];
}
