#define main cf17_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V17.cpp"
#undef main
#include "patch.hpp"

void init(const char* filename, int rep){
    readInput();prepare();softBudget=budget;
    for(int mode=0;mode<5;mode++)for(bool rev:{false,true})construct(rev,mode);
    globalSearch::priceArcs();
    chainPath::reverseOrder=true;chainPath::cover();
    ifstream f(filename);
    for(int i=1;i<=n;i++)f>>best.a[i];
    if(!f||!rescue13::valid(best))abort();
    best.measure();if(best.cost>budget)abort();
    if(best.cost<cheapest.cost)cheapest=best;
    bestValue=best.value();cur=best;
    for(int i=1;i<=n;i++)seed^=(uint64_t(best.a[i])*(i+1)*0x6c4d534fd3cfe093ULL);
    seed^=0x782b3f57a9c4ebd1ULL*rep;
}
void output(Route s){
    Route check=s;check.measure();
    if(!rescue13::valid(s)||s.cost>budget||check.cost!=s.cost||
        check.quality!=s.quality||check.risk!=s.risk)abort();
    for(int i=1;i<=n;i++)cout<<s.a[i]<<(i==n?'\n':' ');
}
#ifndef PATCH_ORACLE
int main(int argc,char**argv){
    if(argc!=7)return 1;
    init(argv[1],atoi(argv[2]));
    double span=atof(argv[3]);int mode=atoi(argv[4]);
    int k=atoi(argv[5]);double share=atof(argv[6]);
    bool just=span<0;span=abs(span);
    double open=clamp((double(globalSearch::numArcs)/n/(n-1)-.4)/.54,0.,1.);
    auto policy=defect::schedule();
    double routeEnd=.81-open*.07;
    bool tight=best.cost>.984*budget||cheapest.cost>.96*budget;
    double mix=just?1.:(tight?.58:policy.pivotShare)*routeEnd;
    int pins=0;
    for(int i=1;i<=n;i++)pins+=lo[i]==hi[i]&&lo[i]>1&&hi[i]<n;
    bool broad=open>.85&&chainPath::chains.size()>.55*n;
    int width=policy.bridgeWidth;
    defect::lens::style=broad&&!width;
    double start=elapsed();
    timeLimit=start+span;
    auto until=[&](double f){return start+f*span;};
    double end=until(mix);
    patch13::Stats st;
    if(mode){
        auto s=seed;
        st=patch13::run(until(share*mix),mode,k);
        seed=s;
    }
    double warmStart=elapsed();
    Route patch=best;
    if(!mode||share<1){
        if(!tight&&!pins)twin::run(end);
        else{
            cur=best;
            auto band=[] {Route trajectory=cur;bandDP(best,5,false);cur=trajectory;};
            pivot::run(warmStart+(end-warmStart)*.49,0,warmStart,end);band();
            pivot::run(warmStart+(end-warmStart)*.81,1,warmStart,end);band();
            pivot::run(end,2,warmStart,end);
        }
    }
    Route warm=best;
    double warmTime=elapsed();
    if(!just){
        if(tight){flex=true;defect::tide(until(.956),width);flex=false;}
        else if(pins||chainPath::chains.size()<=.15*n){
            if(broad||width)defect::campaign(until(routeEnd),width);
            else defect::tide(until(routeEnd),width);
        }
        if(!tight)defect::orbit(until(width?.876:.948),width);
        slot13::tail(timeLimit);
    }
    cerr<<setprecision(11)<<warmStart-start<<' '<<warmTime-start<<' '<<elapsed()-start<<' '
        <<mix<<' '<<pins<<' '<<tight<<' '<<chainPath::chains.size()<<' '
        <<st.rounds<<' '<<st.offers<<' '<<st.selected<<' '<<st.matched<<' '<<st.paid<<' '
        <<st.improved<<' '<<st.initial<<' '<<st.terminal<<' '<<st.slots<<' '<<st.runs<<' '
        <<st.steps<<' '<<st.options<<' '<<st.changes<<' '<<st.failed<<' '<<st.net<<' '<<st.loss<<'\n';
    output(patch);output(warm);output(best);
}
#endif
