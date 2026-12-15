#define main old_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V10.cpp"
#undef main
#include "inverted.hpp"
int main(int,char**argv){
    readInput();prepare();
    Route start;
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();
    int mask=atoi(argv[3]);
    cur=best;refresh(1,n);
    defect::priceEdges(cur.quality);
    for(int it=0;it<400;++it){
        int w=min(n,2+rnd(45)),p=rnd(n+1-w);
        inverted::sweep(p,p+w,0,true);
    }
    for(int i=0;i<6;++i)if(mask>>i&1){
        cur=best=start;bestValue=start.value();seed=0xfacfe7103ad5f875ULL;
        double end=elapsed()+atof(argv[2]);
        if(i==0)defect::surge(end,defect::schedule().bridgeWidth);
        if(i==1)inverted::run(end,16,.26);
        if(i==2)inverted::run(end,32,.24);
        if(i==3)inverted::run(end,48,.15);
        if(i==4)inverted::run(end,64,0);
        if(i==5)inverted::run(end,12,.12);
        using namespace inverted;
        if(!rescue13::valid(best)||best.cost>budget)return 3;
        if(!i)cerr<<i<<"\n";
        else cerr<<i<<" "<<trials<<" "<<seams<<" "<<hits<<" "<<longest<<" "<<changes<<" "<<inverted::real<<"\n";
        for(int j=1;j<=n;++j)cout<<best.a[j]<<(j==n?'\n':' ');
    }
}
