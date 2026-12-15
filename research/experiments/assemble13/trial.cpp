// Local runner. Inclusion makes initial route and scorer identical to V7.
#define main unused_entry_v7
#include "../../solvers/CF2291A-Direct-Budget-Astra-V7.cpp"
#undef main
#include "tiling.hpp"
#include "braid.hpp"
#include "coupled.hpp"
double points(){
    return best.cost>budget?0.:100*exp(bestValue)/(qsum+100000.*(n-1));
}
void test(double limit,int method,const char* resume) {
    if(n<=10) {solve();return;}
    timeLimit=limit;
    softBudget=budget;
    prepare();
    for(int mode=0;mode<5;mode++)for(bool rev:{false,true})construct(rev,mode);
    if(best.cost>budget&&n<=20)minimumCost();
    if(best.cost>budget)bandDP(cheapest,5,true);
    for(int run=0;best.cost>budget&&elapsed()<timeLimit;++run) {
        anneal(cheapest,min(timeLimit,elapsed()+.20),costScale*(run%2?9:2),0,true);
        if(best.cost>budget)bandDP(cheapest,6,true);
        if(best.cost>budget)rescue13::run(run,timeLimit);
    }
    if(best.cost>budget)return;
    Route fallback=best;
    double st=elapsed(),dt=timeLimit-st;
    globalSearch::priceArcs();
    if(!resume) {
        chainPath::solve(false,76,st+.080*dt);
        chainPath::solve(true,76,st+.160*dt);
    } else {
        ifstream fin(resume);
        for(int i=1;i<=n;i++)fin>>cur.a[i];
        assert(fin && rescue13::valid(cur));
        cur.measure();record(cur);
    }
    auto t0=elapsed();
    auto until=[&](double f){return t0+(timeLimit-t0)*f;};
    double open=clamp((double(globalSearch::numArcs)/n/(n-1)-.40)/.54,0.,1.);
    cerr<<fixed<<setprecision(6)<<"init="<<points()<<" at="<<t0;
    if(method==0)twin::run(until(.79-open*.075));
    if(method==1)tiling::run(until(.79-open*.075));
    if(method==2)tiling::run(timeLimit,4.0,.55,.025);
    if(method==3)tiling::run(timeLimit,1.,.05,.003);
    if(method==4){twin::run(until(.62));tiling::run(until(.87),4.,.65,.022);}
    if(method==5)coupled::search(timeLimit);
    if(method==6){twin::run(until(.79-open*.075));coupled::search(until(.89+open*.035));}
    if(method>=10&&method<100)braid::run(until(.79-open*.075),method);
    cerr<<" main="<<points()<<" at="<<elapsed();
    circuits::search(until(.815+open*.045));
    cerr<<" circuits="<<points();
    slot13::tail(timeLimit);
    best.measure();
    if(!rescue13::valid(best)||best.cost>budget||best.value()<fallback.value())best=fallback;
    cerr<<" final="<<points()<<" at="<<elapsed()<<"\n";
}
int main(int argc,char**argv) {
    readInput();
    if(argc>3)seed+=atoll(argv[3]);
    test(argc>1?atof(argv[1]):4.2,argc>2?atoi(argv[2]):1,argc>4?argv[4]:nullptr);
    auto&ans=best.cost<=budget?best:cheapest;
    for(int i=1;i<=n;i++)cout<<ans.a[i]<<" \n"[i==n];
}
