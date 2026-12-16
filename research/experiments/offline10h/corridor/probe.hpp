namespace Probe {
FILE* stream;
int period=8;
int stages[]={3,6,10,16,24,35};
using Cut=unsigned short;
Cut who[N],cuts[9][N];
bool tap=false;
template<class T>void put(T v){fwrite(&v,sizeof v,1,stream);}
void open(int argc,char**argv){
    if(argc!=5)abort();
    LIMIT=atof(argv[1]);seed=strtoull(argv[2],nullptr,10);period=atoi(argv[3]);
    stream=fopen(argv[4],"wb");if(!stream)abort();
}
void close(){
    put(-1);fclose(stream);
    fprintf(stderr,"SUMMARY %lld %lld %lld %.8f %.14f\n",chains,steps,scanned,cpu(),bestVal);
}
void begin(const Plan&a,double progress){
    tap=(chains%period==1%period);
    if(!tap)return;
    for(int i=1;i<=n;i++)who[a.a[i]]=i;
    for(auto&c:cuts)c[0]=0;
}
void extract(Cut*r,const Plan&b){
    int c=0;
    for(int i=1;i<=n;i++){
        int x=who[b.a[i]];
        if(x<n&&who[b.a[i+1]]!=x+1)r[++c]=x;
    }
    r[0]=c;sort(r+1,r+c+1);
}
void snapshot(int k,const Plan&b){
    if(!tap)return;
    for(int i=0;i<6;i++)if(k==stages[i])extract(cuts[i],b);
}
void finish(const Plan&a,const Plan&b,int improved,const Plan&c,double kv,double top,double prior,double temp,double progress){
    if(!tap)return;
    if(improved)extract(cuts[6],b);
    extract(cuts[7],c);
    int i=0;
    for(int k=0;k<6;k++)if(cuts[k][0]>0&&cuts[k][0]<=14)i=k;
    if(cuts[i][0]){
        auto x=set_union(cuts[i]+1,cuts[i]+1+cuts[i][0],cuts[6]+1,cuts[6]+1+cuts[6][0],cuts[8]+1);
        cuts[8][0]=int(x-cuts[8]-1);
    }
    put(n);put(int(chains));put(progress);put(improved);put(kv);put(top);put(prior);put(temp/price);
    for(int t=1;t<=n;t++)put(Cut(a.a[t]));
    for(auto&item:cuts)fwrite(item,sizeof(Cut),item[0]+1,stream);
}
}
