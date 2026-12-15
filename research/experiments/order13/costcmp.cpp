#define main old_main
#include "../../solvers/CF2291A-Direct-Budget-Astra-V7.cpp"
#undef main
#include "iso.hpp"
#define WAVE_FORCE
#include "wave.hpp"
// Equal proposal counts even when the original budgets are loose. The normal
// V7 anneal would exit immediately after noticing a budget-feasible best.
static void replay(){
    cur=cheapest;refresh(1,n);
    for(int t=0;t<320;++t){
        double temp=costScale*2*exp(-3.7*t/320.);
        for(int j=0;j<4096;++j)propose(temp,0,true);
    }
}
int main(int argc,char**argv){
    readInput();prepare();timeLimit=4.20;softBudget=double(budget);
    for(int i=0;i<5;++i)for(bool rev:{false,true})construct(rev,i);
    Route h=cheapest;
    auto fraction=[](){return double(cheapest.cost)/budget;};
    double first=fraction(),t=elapsed();
    bandDP(cheapest,5,true);
    double vBand=fraction(),vTime=elapsed()-t;
    auto random=seed;
    replay();
    double vS=fraction();bandDP(cheapest,6,true);
    double vTail=fraction();
    cheapest=h;seed=random;
    t=elapsed();
    iso13::propose(false);
    double iso=fraction(),it=elapsed()-t;
    bandDP(cheapest,5,true);
    double iBand=fraction();
    replay();
    double iS=fraction();bandDP(cheapest,6,true);
    double iTail=fraction();
    cerr<<fixed<<setprecision(8)<<first<<' '<<vBand<<' '<<vS<<' '<<vTail<<' '<<iso<<' '<<iBand<<' '<<iS<<' '<<iTail<<' '<<it<<' '<<vTime<<'\n';
    for(int i=1;i<=n;++i)cout<<cheapest.a[i]<<" \n"[i==n];
}
