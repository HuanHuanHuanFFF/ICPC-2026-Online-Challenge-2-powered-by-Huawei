#define main v5_main
#include "../../solvers/CF2291A-Legacy-Start-Unknown-V5.cpp"
#undef main
#define TILE_VERIFY
#include "tiles.hpp"
int main(int argc, char **argv){
    if(argc<2) return 1;
    readInput();
    prepare();
    ifstream input(argv[1]);
    Route start;
    for(int i=1;i<=n;i++) input>>start.a[i];
    if(!input)return 2;
    start.measure();
    record(start);
    globalSearch::priceArcs();
    for(int mode : {0,1,2,3,4}){
        best=start;
        bestValue=start.value();
        cur=start;
        refresh(1,n);
        seed=345678901;
        tiles::tested=tiles::joined=0;
        double t=elapsed(), dur=argc>2?atof(argv[2]):0.45;
        int calls=0,moves=0;
        double firstScore=0;
        while(elapsed()<t+dur){
            int width=mode==0?100:mode==1?52:mode==2?25:mode==3?42:24;
            int size=mode<2?n:min(n,width+10+rnd(40));
            int l=1+rnd(n-size+1);
            double temp=mode<2?0.:edgeScale*(mode==4?.29:.15)*exp(-2.7*(elapsed()-t)/dur);
            if(tiles::pass(l,l+size-1,width,mode!=0 && mode!=3,temp,1.,t+dur+0.015))++moves;
            if(!calls++)firstScore=bestValue;
            if(mode<2&&moves<calls)break;
            if(mode>=2 && calls%40==0){
                cur=best;
                refresh(1,n);
            }
        }
        cerr<<mode<<" "<<calls<<" "<<moves<<" "<<tiles::tested<<" "<<tiles::joined<<" "<<elapsed()-t<<" "<<firstScore-start.value()<<" "<<bestValue-start.value()<<"\n";
        for(int i=1;i<=n;i++)cout<<best.a[i]<<(i==n?'\n':' ');
    }
    return 0;
}
