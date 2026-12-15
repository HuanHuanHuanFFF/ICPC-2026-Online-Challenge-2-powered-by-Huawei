#define main old_main
#include "../../solvers/CF2291A-Direct-Budget-Astra-V7.cpp"
#undef main
#include "iso.hpp"
int main(int argc,char** argv){
    readInput();prepare();
    for(int i=0;i<5;++i)for(bool rev:{false,true})construct(rev,i);
    double t=elapsed();
    auto pct=[](){return 100*exp(bestValue)/(qsum+100000.*(n-1));};
    double c0=double(cheapest.cost)/budget,s0=pct();
    iso13::Projection p;p.init();
    ll low=LLONG_MAX;
    for(bool rev:{false,true})for(int mode:{0,1}){
        Route v=p.generate(rev,0,mode);
        assert(rescue13::valid(v));low=min(low,v.cost);record(v);
    }
    double t1=elapsed()-t;
    for(bool rev:{false,true})for(double f:{.05,.15,.35,.65,1.,2.}){
        Route v=p.generate(rev,f);assert(rescue13::valid(v));record(v);
    }
    cerr<<fixed<<setprecision(6)<<p.pure<<' '<<c0<<' '<<low/double(budget)<<' '<<s0<<' '<<pct()<<' '<<t1<<' '<<elapsed()-t<<'\n';
    for(int i=1;i<=n;++i)cout<<best.a[i]<<" \n"[i==n];
}
