#define main unused_entry_v7
#include "../../solvers/CF2291A-Direct-Budget-Astra-V7.cpp"
#undef main
#define ASSEMBLE_VERIFY
#include "coupled.hpp"
// Synthetic mathematical examples are constructed in memory, with the same
// integer scale as the contest. Pass 2 or 3 as the desired component count.
int main(int argc,char**argv) {
    bool two=argc>1&&atoi(argv[1])==2;
    vector<int> target=two?vector<int>{3,2,1}:vector<int>{1,6,5,4,7,3,2,8};
    n=int(target.size());budget=1000;fixedCost=n*2;
    Route r;
    for(int i=1;i<=n;i++) {
        lo[i]=1;hi[i]=n;
        len[i]=price[i]=1;
        r.a[i]=i;
        if(i>1) {
            edge[i-1][i].gain=two?60000:90000;
            edge[target[i-2]][target[i-1]].gain=two?90000:91000;
        }
    }
    if(!two)hi[1]=1,lo[n]=n;
    r.measure();record(r);
    prepare();
    globalSearch::priceArcs();
    int improvements=0;
    do {
        if(rescue13::valid(r)) {
            r.measure();
            if(r.value()>bestValue) {
                ++improvements;
                assert(equal(target.begin(),target.end(),r.a.begin()+1));
            }
        }
    }while(next_permutation(r.a.begin()+1,r.a.begin()+n+1));
    assert(improvements==1);
    int cuts[10];iota(cuts,cuts+10,two?1:2);
    int old=best.quality;
    coupled::region(cuts,two?3:6,1);
    assert(coupled::nComponents==(two?2:3));
    assert(equal(target.begin(),target.end(),best.a.begin()+1));
    cout<<"checked="<<(two?6:40320)<<" improving="<<improvements
        <<" components="<<coupled::nComponents<<" cuts="<<coupled::nSol
        <<" before="<<old/1000<<" after="<<best.quality/1000<<"\n";
}
