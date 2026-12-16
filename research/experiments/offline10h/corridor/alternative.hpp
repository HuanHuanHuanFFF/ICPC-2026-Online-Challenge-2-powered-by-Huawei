namespace Alter{
Tide::Engine d;
Plan first;
bool tap=false;
FILE*file;
int period;
struct Row{
    int depth,kind,distance;
    double progress,initial,left,right,before,result;
};
Row trial[64];
int count=0;
void open(int argc,char**argv){
    if(argc<5)abort();
    LIMIT=atof(argv[1]);seed=strtoull(argv[2],nullptr,10);period=atoi(argv[3]);
    file=fopen(argv[4],"w");if(!file)abort();
    fprintf(file,"chain,depth,kind,width,progress,origin,first,second,before,score,peak,greatest\n");
}
void close(){fclose(file);}
double pts(double v){return 100.*exp(v)/(Q+100000.*(n-1));}
void examine(const Plan&origin,int k,double progress){
    for(int mode=0;mode<3;mode++){
        const auto&p=mode?origin:first;const auto&q=mode==1?first:cur;
        Plan a,b;
        d.solve(p,q,a);d.solve(q,p,b);
        double val=max(a.c<=B?pts(a.value()):0.,b.c<=B?pts(b.value()):0.);
        assert(count<64);
        trial[count++]={k,mode,d.sweep.width,progress,pts(origin.value()),pts(first.value()),pts(cur.value()),pts(bestVal),val};
    }
    tap=false;
}
void finish(double top){
    for(int j=0;j<count;j++){
        auto&v=trial[j];
        fprintf(file,"%lld,%d,%d,%d,%.5f,%.12f,%.12f,%.12f,%.12f,%.12f,%.12f,%.12f\n",chains,v.depth,v.kind,v.distance,v.progress,v.initial,v.left,v.right,v.before,v.result,pts(top),pts(bestVal));
    }
    count=0;
}
}
