#define main solver_main
#define TWIN_VERIFY
#include "../../solvers/CF2291A-Direct-Budget-Astra-V7.cpp"
#undef main
#include "project.hpp"
int main(){
    readInput();prepare();
    for(int i=0;i<5;++i)for(bool rev:{false,true})construct(rev,i);
    if(best.cost>budget)return 2;
    cur=best;
    if(!project::init())return 3;
    for(int i=0;i<32768;++i)twin::jit[i]=float(-log(-log((i+.5)/32768.)));
    int cold=0,hot=0;
    for(int i=0;i<32000;++i){
        if(!(i%40))project::price();
        twin::temperature=(i%10<6?22:0);
        if(project::step(1+rnd(project::nfree-1),4+rnd(42))){
            if(twin::temperature)++hot;
            else ++cold;
        }
    }
    cerr<<cold<<' '<<hot<<'\n';
    for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    return 0;
}
