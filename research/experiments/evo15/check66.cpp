#define main routeSolverMain
#ifdef OLD_ORDER
#include "../../solvers/CF2291A-EvoX-PortA1-Codex-V66.cpp"
#else
#include "../../solvers/CF2291A-EvoX-PortA1-Codex-V66.1.cpp"
#endif
#undef main

// witness/v66_rank.in 的 1234 依次交换第 2、3 项或第 3、4 项。
int main(){
    Route r;
    budget=10000;
    invBudget=1./budget;
    r.cost=344;
    r.gain=100000;
    double first=hardDelta(r,Change{856,10000,0},false);
    double second=hardDelta(r,Change{-100,0,0},false);
    cout<<setprecision(12)<<first<<" "<<second<<"\n";
    if(hardDelta(r,Change{10000,10000,0},false)!=NEG)return 2;
    return second>first?0:1;
}
