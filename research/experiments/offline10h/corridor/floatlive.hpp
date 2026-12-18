namespace Latch{
FloatPath::Engine f;
int arm=0,period=6;
ll calls,wins,ready,labels,live,records,adoptions,unpaid;
double clocked,saved;
void open(int argc,char**argv){
    if(argc<4)abort();
    LIMIT=atof(argv[1]);seed=strtoull(argv[2],nullptr,10);arm=atoi(argv[3]);
    if(argc>4&&atoi(argv[4])!=250)period=atoi(argv[4]);
}
void report(){
    fprintf(stderr,"LIVE %lld %lld %lld %.8f %.14f %lld %lld %lld %lld %lld %lld %lld %lld %.10f %.10f\n",
        chains,steps,scanned,cpu(),bestVal,calls,wins,ready,labels,live,records,adoptions,unpaid,clocked,saved);
}
int project(const Plan&root,double threshold,Plan&z){
    double t=cpu();++calls;
    int before[N]={},after[N]={};
    for(int i=1;i<=n;i++){
        before[root.a[i]]=root.a[i+1];after[cur.a[i]]=cur.a[i+1];
    }
    int u=f.solve(cur,root,z,before,after,arm==2,arm==4?.81:1.0);
    labels+=f.labels;
    clocked+=cpu()-t;
    if(u<0||z.c>B)return -1;
    ++wins;
    int j=1;while(j<=n&&z.a[j]!=u)++j;assert(j<n);
    int debt=W[u][z.a[j+1]];
    double residual=(z.value()-root.value())*price-debt;
    if(residual<threshold)return -1;
    ++ready;
    saved+=100.*(exp(z.value())-exp(cur.value()))/(Q+100000.*(n-1));
    if(arm==1||arm==5&&z.value()<=cur.value()+1.e-14)return -1;
    ++adoptions;
    return u;
}
}
