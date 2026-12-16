namespace Latch{
Tide::Engine d;
int arm=0,period=4;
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
bool project(const Plan&root,int i,double threshold,Plan&z){
    double t=cpu();
    ++calls;
    int x=cur.a[i],y=cur.a[i+1];
    d.solve(cur,root,z,x,y);labels+=d.labels;
    if(arm!=5){
        Plan q;d.solve(root,cur,q,x,y);labels+=d.labels;
        if(z.c>B||(q.c<=B&&q.value()>z.value()))z=q;
    }
    clocked+=cpu()-t;
    if(z.c>B||z.value()<=cur.value()+1.e-14)return false;
    ++wins;
    saved+=100.*(exp(z.value())-exp(cur.value()))/(Q+100000.*(n-1));
    bool pass=(z.value()-root.value())*price-min(0,W[x][y])>=threshold;
    if(pass)++ready;
    if(arm==1||(!pass&&arm!=4))return false;
    ++adoptions;
    return true;
}
}
