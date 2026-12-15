#define main ignored_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V9.cpp"
#undef main
#include "grove.hpp"
int main(int,char **argv){
    readInput();
    prepare();
    ifstream f(argv[1]);
    Route start;
    for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f || n<8)return 2;
    start.measure();
    record(start);
    softBudget=budget;
    globalSearch::priceArcs();
    int mask=atoi(argv[3]);
    for(int i=0;i<15;++i)if((mask>>i)&1){
        seed=0xfacfe7103ad5f875ULL;
        best=cur=start;bestValue=start.value();
        using namespace grove;
        scanned=states=merged=expanded=accepted=deep=tried=0;
        double until=elapsed()+atof(argv[2]);
        if(i==0)defect::campaign(until,defect::schedule().bridgeWidth);
        if(i==1)grove::run(until,8,3,45,1);
        if(i==2)grove::run(until,8,4,45,1);
        if(i==3)grove::run(until,8,5,45,1);
        if(i==4)grove::run(until,8,3,45,0);
        if(i==5)grove::run(until,8,4,45,0);
        if(i==6)grove::run(until,12,4,24,1);
        if(i==7)grove::run(until,6,3,62,1);
        if(i==8)grove::run(until,2,4,45,1);
        if(i==9)grove::run(until,8,3,45,3);
        if(i==10)grove::run(until,8,4,45,3);
        if(i==11)grove::run(until,8,5,45,3);
        if(i==12)grove::run(until,12,4,24,3);
        if(i==13)grove::run(until,6,3,62,3);
        if(i==14)grove::run(until,18,3,45,2);
        if(!rescue13::valid(best)||best.cost>budget)return 3;
        cerr<<i<<" "<<tried<<" "<<expanded<<" "<<scanned<<" "<<states<<" "
            <<merged<<" "<<accepted<<" "<<deep<<"\n";
        for(int j=1;j<=n;++j)cout<<best.a[j]<<(j==n?'\n':' ');
    }
}
