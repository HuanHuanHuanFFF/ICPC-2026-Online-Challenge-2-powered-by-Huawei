#define main v5_main
#include "../../solvers/CF2291A-Legacy-Start-Unknown-V5.cpp"
#undef main
#define FAN_CHECK
#include "fan.hpp"
int main(int argc,char **argv){
    readInput();
    prepare();
    Route start;
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();
    record(start);
    globalSearch::priceArcs();
    double dur=argc>=3?atof(argv[2]):0.67;
    int modes=argc>=4?atoi(argv[3]):31;
    for(int i=0;i<6;++i)if(modes>>i&1){
        best=start;
        bestValue=start.value();
        seed=123456789ULL;
        fan::tries=fan::nodes=fan::legal=0;
        fill_n(fan::selected,16,0);
        double stop=elapsed()+dur;
        if(i==5) {
            circuits::search(stop-dur*.6);
            relink::search(stop);
        } else fan::run(stop,i==4?.105:i==0?.185:i==2?.145:.20,i);
        cerr<<i<<" "<<fan::tries<<" "<<fan::nodes<<" "<<fan::legal;
        for(int j=3;j<=11;j+=2)cerr<<" "<<fan::selected[j];
        cerr<<" "<<bestValue-start.value()<<"\n";
        for(int j=1;j<=n;++j)cout<<best.a[j]<<(j==n?'\n':' ');
    }
}
