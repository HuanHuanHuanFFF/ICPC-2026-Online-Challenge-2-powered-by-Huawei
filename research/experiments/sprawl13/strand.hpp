int strandMode;
// Continue an open walk without creating siblings. Remember the cheapest
// feasible closure over its lifetime, and allow the live seam to fall behind
// that closure temporarily. The walk may consume many net new arcs.
inline int strand(int root,int limit,double discount,double jitter,double temp){
    Move end;
    Route initial=cur,tail;
    double score=0,cutoff=-temp*noise[rnd(16384)],high=cutoff;
    int h=root,left=n+1,right=0,depth=0,used=0;
    Removed seen[300];
    int maxSteps=2*limit;
    double window=.4;
    if(strandMode==43)window=.25;
    if(strandMode==44)window=.60;
    if(strandMode==42)maxSteps=4*limit;
#ifdef CUSTOM_REPLAY
    ++roots;
#endif
    for(int at=0;at<maxSteps;++at){
#ifdef CUSTOM_REPLAY
        ++states;
#endif
        Selector take{discount,jitter,score,{},{}};
        take.close.rank=high;
        take.next.rank=high-window;
        neighbors(h,4,take);
        fillPorts(h,take,5,4,4);
        if(take.close.rank>high){
            tail=cur;
            high=take.close.rank;
            end=take.close;
            depth=at+1;
        }
        if(high>1.e-6&&strandMode!=42)break;
        Move e=take.branch[0];
        if(e.rank<high-window)break;
        for(int j:{e.p,e.q,e.r}){
            auto &arc=tab[cur.a[j]][cur.a[j+1]];
            seen[used++]={&arc,arc.credit};
            arc.credit=-1;
        }
        if(!e.apply())break;
        h=e.h;
        left=min(left,e.p+1);right=max(right,e.r);
        score=e.plain;
    }
    while(used){
        auto p=seen[--used];
        p.edge->credit=p.credit;
    }
    cur=depth?tail:initial;refresh(left,right);
    if(depth)end.apply();
#ifdef CUSTOM_REPLAY
    moveds+=depth!=0;levels+=depth;
#endif
    return depth;
}
