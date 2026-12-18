namespace Tape {
FILE*f;
int period;
bool active=false,have=false;
Plan prior,middle;
template<class T>void put(T a){fwrite(&a,sizeof(a),1,f);}
void open(int argc,char**argv){
    if(argc<5)abort();
    LIMIT=atof(argv[1]);seed=strtoull(argv[2],nullptr,10);period=atoi(argv[3]);
    f=fopen(argv[4],"wb");if(!f)abort();
}
void close(){put(-1);fclose(f);}
void start(){
    active=chains%period==1;
    if(active)prior=best,have=false;
}
void note(int k){if(active&&k==5)middle=cur,have=true;}
void finish(const Plan&origin,const Plan&keep,int depth,double orig,double peak,double temp,double progress){
    if(!active||!depth)return;
    auto key=seed;
    bool accepted=peak>orig+temp/price*logt[rng()&65535];
    seed=key;
    put(int(chains));put(depth);put(int(accepted));put(int(have));put(progress);put(temp/price);put(edgeScale/price);
    const Plan* packets[]={&origin,&keep,&cur,&prior,&middle};
    for(int j=0;j<4+int(have);j++){
        auto&p=*packets[j];put(p.value());
        for(int t=1;t<=n;t++)put((unsigned short)p.a[t]);
    }
}
}
