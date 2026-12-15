// Replay only the deterministic prefix, before any time-limited search.
// When a budget-feasible route already exists, the new rescue is unreachable.
#define main archived_entry
#include "../../solvers/CF2291A-Direct-ProReview-Codex-V22.cpp"
#undef main
int main(){
    readInput();
    if(n<=10){cout<<"enumerated\n";return 0;}
    prepare();
    for(int mode=0;mode<5;++mode)for(bool rev:{false,true})construct(rev,mode);
    if(!rescue13::valid(cheapest))return 2;
    cout<<n<<' '<<budget<<' '<<cheapest.cost<<' '<<(best.cost<=budget)<<'\n';
}
