int main(int argc,char**argv) {
    readInput();prepare();
    Route start;
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    if(!rescue13::valid(best)||best.cost>budget)return 4;
    globalSearch::priceArcs();
    chainPath::cover();
    using namespace defect;
#ifdef PARAMETER_13
    profile13=atoi(argv[5]);
#endif
    int w=defect::schedule().bridgeWidth;
    lens::style=globalSearch::numArcs>.859*n*(n-1)&&chainPath::chains.size()>.55*n&&!w;
    double duration=atof(argv[3]),used;
    bench::target=atoll(argv[2]);
    uint64_t init=0x391b631b26bccbebULL+0xd7ba791d3b64598bULL*atoll(argv[4]);
    auto run=[&] {
        bench::roots=bench::states=bench::totalDepth=bench::applied=bench::accepted=0;
        best=cur=start;bestValue=start.value();seed=init;
        orbit(elapsed()+duration,w);
        used=elapsed()-bench::start;
        Route check=best;check.measure();
        if(!rescue13::valid(best)||best.cost>budget||check.cost!=best.cost||
            check.quality!=best.quality||check.risk!=best.risk)abort();
    };
    cerr<<setprecision(9);
#ifdef PROFILE_13
    saved.reserve(bench::target*15);
    run();
    auto expected=seed;
    auto answer=best;
    for(int k:{1,3,2,4,2,3,1}){
        bench::phase=k==4?1:k;
        bench::profile=k==2||k==4;
        run();
        if(seed!=expected||answer.a!=best.a||bench::states!=(ll)saved.size())return 7;
        cerr<<"time "<<k<<" "<<used<<"\n";
    }
    for(int k=0;k<5;++k){
        auto &m=bench::counts[1][k];
        if(m.nodes==0)continue;
        cerr<<"sector "<<k<<" "<<m.nodes<<" "<<m.tests[0]<<" "<<m.tests[1]<<" "<<m.bridges
            <<" "<<m.kept<<" "<<m.priced<<" "<<m.banned<<" "<<m.checked<<" "<<m.closed
            <<" "<<m.viable<<" "<<m.useful<<" "<<m.either<<"\n";
    }
#else
    run();
#endif
    cerr<<lens::style<<" "<<w<<" "<<start.cost/double(budget)<<" "<<used<<" "<<bench::roots
        <<" "<<bench::states<<" "<<bench::applied<<" "<<bench::accepted<<" "<<bench::totalDepth
        <<" "<<seed<<"\n";
    for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
}
