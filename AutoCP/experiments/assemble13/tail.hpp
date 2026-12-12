#pragma once
namespace assemble13 {
// Release calls cutover once. The optional measurement build forks ONLY the
// second half of the tail, reconstructs a control, and writes both routes.
#ifdef ASSEMBLE_PAIRED
const char* twinPath;
#endif
// The matching relaxation is particularly loose when most jobs can move a
// few positions only. Estimate that width with neighbours fixed just once;
// this gate does not constrain any subproblem that is actually searched.
bool enoughRoom() {
    int where[N]{},sum=0;
    for(int t=1;t<=n;++t)where[best.a[t]]=t;
    for(int x=1;x<=n;++x) {
        int l=lo[x],r=hi[x];
        for(int y:pred[x])l=max(l,where[y]+1);
        for(int y:succ[x])r=min(r,where[y]-1);
        sum+=r-l;
    }
    return sum>=n*max(16,n/8);
}
void finish(double until,double open) {
    double left=until-elapsed();
    if(left<=.04||best.cost>budget){slot13::tail(until);return;}
#ifndef ASSEMBLE_UNGATED
    if(!enoughRoom()){slot13::tail(until);return;}
#endif
    bool sparse=slot13::probe(best).sparse();
    double last=sparse?.045:0.;
    double forkAt=until-last-left*(.38+open*.26);
    relink::search(forkAt);
#ifdef ASSEMBLE_PAIRED
    auto saved=best,cheap=cheapest;
    auto state=seed;
    double bval=bestValue,started=elapsed();
    slot13::tail(until);
    double extra=elapsed()-started;
    ofstream control(twinPath);
    for(int t=1;t<=n;++t)control<<best.a[t]<<" \n"[t==n];
    control.close();
    cerr<<setprecision(9)<<" prefix="<<100*exp(bval)/(qsum+100000.*(n-1))
        <<" ctrl="<<100*exp(bestValue)/(qsum+100000.*(n-1))
        <<" extra="<<extra;
    seed=state;best=saved;cheapest=cheap;bestValue=bval;
    until+=elapsed()-started;
#endif
    if(elapsed()<until-last) {
        coupled::search(until-last-min(.04,left*.08));
    }
    slot13::tail(until);
#ifdef ASSEMBLE_LOG
    cerr<<" new="<<100*exp(bestValue)/(qsum+100000.*(n-1))<<" total="<<elapsed()<<"\n";
#endif
}
}
