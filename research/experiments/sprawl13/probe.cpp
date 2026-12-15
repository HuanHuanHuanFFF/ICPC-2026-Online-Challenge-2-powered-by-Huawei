#define main original
#include "../../solvers/CF2291A-Relay-Search-Astra-V16.cpp"
#undef main

double points(const Route&s){return 100*exp(s.value())/(qsum+1e5*(n-1));}

int main(int argc,char**argv) {
    readInput();
    softBudget=double(budget);
    prepare();
    for(int i=0;i<5;i++)for(bool rev:{false,true})construct(rev,i);
    globalSearch::priceArcs();
    chainPath::prepareChains(false);
    int pins=0,m=0;
    double freedom=double(globalSearch::numArcs)/n/(n-1),w=double(chainPath::chains.size())/n;
    ll windows=0;
    for(int i=1;i<=n;++i){
        pins+=lo[i]==hi[i];
        m+=succ[i].size();
        windows+=hi[i]-lo[i];
    }
    if(argc==1){
        printf("%d\t%d\t%.3f\t%.3f\t%.3f\t%d\t%.3f\t%.3f\t%.3f\t%.4f\t%d\n",
            n,m,freedom,w,double(windows)/n/n,pins,best.cost/double(budget),edgeScale*1000,
            n*costScale/edgeScale,points(best),unrestricted);
        return 0;
    }
}
