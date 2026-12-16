namespace Live{
Ribbon::Solver r;
int arm,cap=250,loK=5,hiK=16;
ll calls,good,rec,total,active,greater,improved,charged;
double own,saved;
int follow;
void init(int argc,char**argv){
    if(argc<4)abort();
    LIMIT=atof(argv[1]);seed=strtoull(argv[2],nullptr,10);arm=atoi(argv[3]);
    if(argc>4)cap=atoi(argv[4]);
}
void report(){
    fprintf(stderr,"LIVE %lld %lld %lld %.8f %.14f %lld %lld %lld %lld %lld %lld %lld %lld %.10f %.10f\n",
        chains,steps,scanned,cpu(),bestVal,calls,good,rec,total,active,greater,improved,charged,own,saved);
}
void refine(int& changed,const Plan&origin,Plan& keep,double&kbest,double prog,int&lo,int&hi){
    if(!arm||!changed)return;
    ++active;
    int succ[N]={},cuts[N],z=0;
    for(int i=1;i<n;i++)succ[keep.a[i]]=keep.a[i+1];
    for(int i=1;i<n;i++)if(succ[origin.a[i]]!=origin.a[i+1])cuts[z++]=i;
    if(z<loK||z>hiK)return;
    Plan alt;
    bool ok=r.solve(origin,alt,z,cuts,cap);
    ++calls;charged+=z;total+=r.nodes;
    if(!ok)return;
    ++good;
    double v=alt.value(),m=max(origin.value(),kbest);
    if(v<=m+1.e-14)return;
    ++greater;own+=100.*(exp(v)-exp(m))/(Q+100000.*(n-1));
    if(v>bestVal+1.e-14){
        ++rec;saved+=100.*(exp(v)-exp(bestVal))/(Q+100000.*(n-1));
        if(arm!=1){bestVal=v;best=alt;}
    }
    if(arm==3){
        ++improved;
        keep=alt;kbest=v;lo=0;hi=n;
    }
}
}
