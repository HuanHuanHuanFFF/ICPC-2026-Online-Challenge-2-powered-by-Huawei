struct Result {
    ll auctions=0,bids=0,live=0,work=0,hit=0,branch=0,above=0;
    double score=0,close=0;
} res[5];
void probeAll() {
    Probe probe;
    priceEdges(best.quality);
    for(int h=0;h<=n;++h)for(int rev:{0,1}){
        if(rev)spokes<true>(h,3,7,probe);
        else spokes<false>(h,3,7,probe);
        double top=-1e20;
        for(int i=0;i<offerCount;++i)top=max(top,offers[i].beam);
        if(offerCount<3||top<-1e10)continue;
        for(int rep=0;rep<32;++rep){
            float noise[24];
            for(int i=0;i<offerCount;++i)noise[i]=.13*globalSearch::gumbel[rnd(16384)];
            for(int k=0;k<5;++k){
                int ids[24];
                iota(ids,ids+offerCount,0);
                partial_sort(ids,ids+3,ids+offerCount,[&](int a,int b){
                    return offers[a].x[k]+noise[a]>offers[b].x[k]+noise[b];
                });
                auto &r=res[k];
                ++r.auctions;
                double chosen=-1e20,closed=-1e20;
                for(int j=0;j<3;++j){
                    auto &o=offers[ids[j]];
                    ++r.bids;
                    r.live+=o.work>0;
                    r.work+=o.work;
                    chosen=max(chosen,o.beam);
                    closed=max(closed,o.close);
                }
                r.hit+=chosen==top;
                // The V11 beam screens below -.35 at a low acceptance temperature.
                r.score+=max(-.35,chosen);
                r.close+=max(-1.5,closed);
                r.branch+=chosen>=-.35;
                r.above+=closed>=0;
            }
        }
    }
    for(int i=0;i<5;++i){
        auto &p=res[i];
        printf("%d %lld %lld %lld %lld %lld %.7lf %.7lf %lld %lld\n",i,p.auctions,p.bids,p.live,p.work,p.hit,p.score,p.close,p.branch,p.above);
    }
}
}
int main(int argc,char **argv){
    readInput(); prepare();
    for(int m=0;m<5;++m) for(bool rev:{false,true})construct(rev,m);
    globalSearch::priceArcs();
    ifstream f(argv[1]);for(int i=1;i<=n;++i)f>>best.a[i];
    best.measure();cur=best;refresh(1,n);
    defect::probeAll();
}
