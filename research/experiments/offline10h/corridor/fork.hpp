namespace Fork {
struct ArmResult{
    int first,changed;
    ll steps,scans;
    uint64_t state,head,last;
    double score,accept,raw,vsbest;
};
int period=37;
FILE*f;
ArmResult ref;
bool sampled;
long long trials=0;
uint64_t code(const Plan&p){
    uint64_t h=124908121;
    for(int i=1;i<=n;i++)h=h*77078099+p.a[i];return h;
}
void open(int argc,char**argv){
    if(argc<6)abort();
    LIMIT=atof(argv[1]);seed=strtoull(argv[2],nullptr,10);Drift::arm=2;period=atoi(argv[4]);
    f=fopen(argv[5],"w");if(!f)abort();
    fprintf(f,"chain,arm,progress,pivot,steps,scans,head,last,bestDepth,best,prob,fromRoot,vsBest\n");
}
void close(){fclose(f);fprintf(stderr,"FORK %lld %lld %lld %.6f\n",trials,steps,chains,cpu());}
ArmResult sim(double blockT,double progress,int fixed){
    auto st=steps,sc=scanned;
    uint64_t head=0;
    FORK_BODY
    double diff=changed?(exp(kbest)-exp(orig))*100./(Q+100000.*(n-1)):0.;
    double p=changed?min(1.,exp(min(0.,(kbest-orig)*price/T))):0.;
    return {initial,changed,steps-st,scanned-sc,seed,head,changed?code(keep):0,
        kbest,p,diff,changed?max(0.,100.*(exp(kbest)-exp(record))/(Q+100000.*(n-1))):0.};
}
void explore(double blockT,double progress){
    sampled=chains%period==0&&progress>=.065&&progress<.82;
    if(!sampled)return;
    assert(!Learn::count);
    double saved[N];copy_n(Site::value,N,saved);double avg=Site::avg;
    int h=arcHistory;
    Plan anchor=cur,top=best,low=cheap;
    ll st=steps,sc=scanned,cs=chains;
    double b=bestVal;
    auto key=seed;
    static int base[N][N];memcpy(base,W,sizeof W);
    for(int a=0;a<5;a++){
        int sign=(a==0)?0:(a&1)?1:-1;
        if(sign)for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)
            W[i][j]=base[i][j]-sign*(Drift::u[i]+Drift::v[j]);
        for(int i=0;i<=n;i++)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
        auto z=sim(blockT,progress,a>2?ref.first:-1);
        if(!a)ref=z;
        fprintf(f,"%lld,%d,%.6f,%d,%lld,%lld,%llu,%llu,%d,%.14f,%.9f,%.12f,%.12f\n",cs,a,progress,z.first,z.steps,z.scans,(unsigned long long)z.head,(unsigned long long)z.last,z.changed,z.score,z.accept,z.raw,z.vsbest);
        steps=st;scanned=sc;chains=cs;seed=key;arcHistory=h;
        copy_n(saved,N,Site::value);Site::avg=avg;
        cur=anchor;best=top;cheap=low;bestVal=b;reset();Learn::count=0;
    }
    memcpy(W,base,sizeof W);for(int i=0;i<=n;i++)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
    ++trials;
}
void check(int changed,double val,const Plan&keep){
    if(!sampled)return;
    assert(ref.state==seed&&ref.changed==changed&&val==ref.score&&(!changed||code(keep)==ref.last));
}
}
