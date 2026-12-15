// Local experiment with paired starts; not a submission.
#define main v9main
#include "../../solvers/CF2291A-Relay-Search-Astra-V9.cpp"
#undef main
#define DEBT_VERIFY
#include "debt.hpp"
#include "relay.hpp"
#include "coupled.hpp"
#include "super.hpp"
#include "ports.hpp"
#include "dual.hpp"
#include "infeas13.hpp"
int main(int argc,char **argv){
    readInput();
    string method=argv[1];
    stringstream ss(method);
    string which;
    getline(ss,which,':');
    int ms=500;
    ss>>ms;
    vector<int> args;
    for(int i;ss.ignore()>>i;)args.push_back(i);
    timeLimit=4.2;
    softBudget=double(budget);
    prepare();
    ifstream fi(argv[2]);
    if(fi){
        Route s;
        for(int i=1;i<=n;++i)fi>>s.a[i];
        if(!rescue13::valid(s))abort();
        s.measure();record(s);
    }else if(which=="id"){
        Route s;
        iota(s.a.begin()+1,s.a.begin()+n+1,1);
        s.measure();record(s);
    }else{
        for (int mode=0;mode<5;++mode)
            for(bool rev:{false,true}) construct(rev,mode);
        if(best.cost>budget)bandDP(cheapest,5,true);
        for(int z=0;best.cost>budget && elapsed()<1.;++z)
            anneal(cheapest,elapsed()+.2,costScale*(z%2?9:2),0,true);
    }
    if(best.cost>budget)abort();
    if(which!="v9"){
        globalSearch::priceArcs();
        chainPath::prepareChains(true);
    }
    double initial=bestValue;
    Route original=best;
    double t=elapsed(),end=t+ms*.001;
    coupled13::Stats amp;
    twinprice13::Stats dt;
    timeLimit=end;
    if(which=="v9")optimizeRoute();
    else if(which=="x1"||which=="x2"){
        int count=args.empty()?1:args[0];
        for(int i=0;i<count && elapsed()<end;++i){
            double v=bestValue;
            debt13::run(which=="x1"?1:2,end);
            if(v==bestValue)break;
        }
    }else if(which=="rw"){
        args.resize(4,-1);
        waiver13::run(end,args[0]<0?4:args[0],args[1]<0?20:args[1],args[2]<0?16:args[2],args[3]<0?100:args[3]);
    }else if(which=="cpl")amp=coupled13::run(end,args.empty()?4096:args[0],args.size()<2?192:args[1]);
    else if(which=="sd")super13::run(end,args.size()?args[0]:6,args.size()<2?14:args[1],
        args.size()<3?0:args[2],args.size()<4?127:args[3]);
    else if(which=="ports")amp=ports13::run(end,args.empty()?2048:args[0],
        args.size()<2?40:args[1],args.size()<3?1:args[2]);
    else if(which=="dual")dt=twinprice13::solver.run(end,args.empty()?192:args[0],
        args.size()<2?8:args[1],args.size()<3?-1:args[2],args.size()<4?50000:args[3]);
    else if(which=="candidate")infeas13::run(end);
    else if(which=="newtail"){
        infeas13::run(min(end,t+.075));slot13::tail(end);
    }
    else if(which=="backtail"){
        if(infeas13::eligible()){
            slot13::tail(max(t,end-.075));
            infeas13::run(end);
            if(elapsed()<end)slot13::run(end);
        }else slot13::tail(end);
    }
    else if(which=="tail")slot13::tail(end);
    else if(which=="pivot"){
        cur=best;
        pivot::run(t+(end-t)*.49,0,t,end);
        pivot::run(t+(end-t)*.81,1,t,end);
        pivot::run(end,2,t,end);
    }else if(which=="twin")twin::run(end);
    else if(which=="polish")relink::polish(end,true);
    else if(which=="defect")defect::campaign(end,defect::schedule().bridgeWidth);
    else if(which=="slot")slot13::run(end);
    else if(which!="id")abort();
    auto &st=debt13::st;
    int changes=0,lag=0;
    for(int i=1;i<=n;++i)pos[original.a[i]]=i;
    for(int i=1;i<=n;++i)changes+=(original.a[i]!=best.a[i]),lag=max(lag,abs(pos[best.a[i]]-i));
    cerr<<fixed<<setprecision(4)<<elapsed()-t<<" "<<changes<<"@"<<lag<<" f="<<st.within<<"/"<<st.calls
        <<" step="<<st.steps<<" n="<<st.nodes<<" edits="<<st.transitions<<" w="<<st.maxLayer
        <<" widths="<<chainPath::chains.size()<<" cost="<<best.cost/double(budget)
        <<" v="<<setprecision(7)<<bestValue-initial<<" linear="<<st.val;
    if(which=="rw"){
        auto s=waiver13::counters;
        cerr<<" M="<<s.moves<<"/"<<s.tries<<" C="<<s.closed<<"/"<<s.started<<" pins="<<s.pin<<" depth="<<s.depth;
    }
    if(which=="cpl"||which=="ports")cerr<<" passes="<<amp.rounds<<" nodes="<<amp.nodes<<" b="<<amp.branches
        <<" f="<<amp.feasible<<" improve="<<amp.wins<<"/"<<amp.coupled<<" depth="<<amp.depth<<" relaxed="<<setprecision(13)<<amp.val;
    if(which=="sd")cerr<<" sweeps="<<super13::steps<<" changed="<<super13::changes
        <<" bad="<<super13::viol<<" wins="<<super13::imp;
    if(which=="dual")cerr<<" runs="<<dt.calls<<" layers="<<dt.layers<<" states="<<dt.states
        <<" wins="<<dt.wins<<" lower="<<dt.lower;
    cerr<<endl;
    best.measure(); if(best.cost>budget||!rescue13::valid(best))abort();
    for(int i=1;i<=n;++i)cout<<best.a[i]<<" \n"[i==n];
}
