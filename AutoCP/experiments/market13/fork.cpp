// Experimental driver: inject this in place of the V11 main.
static void audit() {
    Route s=best;
    s.measure();
    if(!rescue13::valid(s) || s.cost!=best.cost || s.quality!=best.quality ||
       s.risk!=best.risk || s.cost>budget) std::abort();
}
static double points(){
    return 100.*best.quality/(qsum+100000.*(n-1))*exp(-best.cost/double(budget)-2e-6*best.risk);
}
int main(int argc,char **argv) {
    readInput(); prepare();
    softBudget=budget;
    for(int mode=0;mode<5;++mode) for(bool rev:{false,true}) construct(rev,mode);
    globalSearch::priceArcs();
    chainPath::prepareChains(true);
    ifstream f(argv[1]);
    Route a;
    for(int i=1;i<=n;++i) f>>a.a[i];
    a.measure(); best=a; bestValue=best.value(); cur=best; refresh(1,n); audit();
    double freedom=double(globalSearch::numArcs)/n/(n-1);
    bool broad=freedom>.40+.85*.54 && chainPath::chains.size()>.55*n;
    defect::reachPorts=broad;
    int w=defect::schedule().bridgeWidth;
    double period=atof(argv[2]);
    double points0=points();
    uint64_t init=strtoull(argv[3],nullptr,10);
    const auto initSeed=init?init:seed;
    for(int k=4;k<argc;++k){
        best=cur=a; refresh(1,n); bestValue=best.value(); seed=initSeed;
        defect::marketMode=atoi(argv[k]);
        double t=elapsed();
        if(period<0) {
            defect::probe();
        } else {
            if(broad||w)defect::campaign(t+period*.76,w);
            else defect::tide(t+period*.76,w);
            double mid=points();
            defect::surge(t+period,w);
            audit();
            printf("%d %.7f %.7f %.7f %.7f %.5f\n",defect::marketMode,points0,mid-points0,points()-points0,points(),elapsed()-t);
        }
        fflush(stdout);
    }
}
