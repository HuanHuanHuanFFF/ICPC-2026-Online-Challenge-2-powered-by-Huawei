// Fixed-work driver. Only for locally compiled measurements, no clock exits.
// Compile after the solver without main. Calls the same search kernels.
int main(int argc,char **argv) {
    readInput();
    if(argc!=3||n<=10)return 1;
    seed=strtoull(argv[1],nullptr,10);
    const int div=atoi(argv[2]);
    timeLimit=1.e6;
    softBudget=double(budget);
    double begin=elapsed();
    prepare();
    for(int j=0;j<5;j++)for(bool b:{false,true})construct(b,j);
    if(best.cost>budget) return 2;
    globalSearch::priceArcs();
    double t=elapsed();
    auto stamp=[&](const char *name,int rounds){
        Route check=cur;check.measure();
        if(!rescue13::valid(check)||check.cost!=cur.cost||check.quality!=cur.quality||check.risk!=cur.risk||check.cost>budget)abort();
        uint64_t sig=seed;for(int x:cur.a) sig=sig*13331+x;
        double now=elapsed();
        cout<<name<<' '<<rounds<<' '<<setprecision(9)<<(now-t)<<' '<<sig<<' '<<check.cost<<' '<<check.quality<<' '<<check.risk<<'\n';
        t=elapsed();
    };
    Route origin=best;
    cur=origin;t=begin;stamp("init",1);
    chainPath::solve(false,40,timeLimit);
    chainPath::solve(true,40,timeLimit);
    cur=best;stamp("chains",2);
    cur=origin;refresh(1,n);
    for(int i=0;i<32768;i++)twin::jit[i]=float(-log(-log((i+.5)/32768.)));
    twin::price();twin::temperature=3.5;
    t=elapsed();
    for(int i=0;i<48000/div;i++){
        int j=1+rnd(n-1),v=rnd(20);
        int r=v<5?5:v<11?11:v<16?22:v<19?40:85;
        twin::draw(j,r,v>=16&&rnd(2)?5:r);
    }
    stamp("twin",48000/div);
    cur=origin;refresh(1,n);defect::priceEdges(cur.quality);
    t=elapsed();
    for(int i=0;i<6;i++)defect::rescale(i%2);
    stamp("scale",6);
    for(int k:{0,3}){
        cur=origin;refresh(1,n);
        int iters=6000/div;
        t=elapsed();
        for(int i=0;i<iters;++i){
            int h=defect::choose(0,n),v=rnd(12),r=v==0?43:v<6?18:10;
            if(!k&&v<4)r=-1-rnd(5);
            defect::descend<true>(h,13,r,.85,.06,.15,k);
        }
        stamp(k?"bridge":"orbit",iters);
    }
    cur=origin;refresh(1,n);
    t=elapsed();
    for(int i=0;i<120000/div;i++){
        if(!rnd(5))pivot::sample(1+rnd(n-1),22,.09*edgeScale,-1.);
        else propose(.09*edgeScale,-1.,false);
    }
    stamp("pivot",120000/div);
}
