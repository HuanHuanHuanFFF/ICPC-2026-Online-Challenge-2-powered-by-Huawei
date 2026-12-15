double points(const Route &s){return 100*exp(s.value())/(qsum+1e5*(n-1));}
int main(int argc,char**argv){
    readInput();
    softBudget=double(budget);
    prepare();
    for(int i=0;i<5;i++)for(bool rev:{false,true})construct(rev,i);
    globalSearch::priceArcs();
    chainPath::prepareChains(false);
    Route start;
    ifstream file(argv[1]);
    for(int i=1;i<=n;++i)if(!(file>>start.a[i]))return 2;
    start.measure();
    if(!rescue13::valid(start)||start.cost>budget)return 3;
    best=cur=cheapest=start;
    bestValue=start.value();
    int mode=atoi(argv[3]);
    seed=0x2f23b81e79eb5483ULL+0x8920a5bb478e8219ULL*atoi(argv[5]);
    defect::lens::style=1;
    double begin=elapsed();
    timeLimit=begin+atof(argv[2]);
    if(mode==0)defect::orbit(timeLimit,0);
    else if(mode==1)defect::tide(timeLimit,0);
    else if(mode==2)defect::campaign(timeLimit,0);
#ifdef CUSTOM_REPLAY
    else custom(mode);
#endif
    double t=elapsed()-begin;
    best.measure();
    if(!rescue13::valid(best)||best.cost>budget||best.value()<start.value())return 4;
    ofstream out(argv[4]);
    for(int i=1;i<=n;++i)out<<best.a[i]<<(i<n?' ':'\n');
    int nex[N],dist=0;
    for(int i=0;i<=n;++i)nex[start.a[i]]=start.a[i+1];
    for(int i=0;i<=n;++i)dist+=nex[best.a[i]]!=best.a[i+1];
    printf("%.6f\t%.8f\t%.8f\t%.8f\t%lld\t%lld\t%lld\t%lld\t%d\n",t,points(start),points(best),points(best)-points(start),roots,moveds,levels,states,dist);
}
