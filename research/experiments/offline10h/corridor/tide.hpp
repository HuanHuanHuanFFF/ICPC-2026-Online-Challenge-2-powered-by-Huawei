namespace Track{
Tide::Engine d;
int arm=0,fill=0;
Plan hist[4];
ll calls,improvs,rounds,labels,above,adopted;
double clocked,saved;
void open(int argc,char**argv){
    if(argc<4)abort();
    LIMIT=atof(argv[1]);seed=strtoull(argv[2],nullptr,10);arm=atoi(argv[3]);
}
void report(){
    fprintf(stderr,"LIVE %lld %lld %lld %.8f %.14f %lld %lld %d %lld %lld %lld %lld 0 %.9f %.10f\n",
        chains,steps,scanned,cpu(),bestVal,calls,improvs,fill,labels,rounds,above,adopted,clocked,saved);
}
void note(){if(arm&&bestVal>-1e50)hist[fill++&3]=best;}
void finish(Plan&keep,double&kbest,double record,double prog,int&lo,int&hi){
    if(!arm||!fill||bestVal<=record+1.e-14||prog>.85)return;
    ++rounds;double t=cpu();Plan win=best;
    auto pair=[&](const Plan&old){
        Plan z;
        for(int j=0;j<2;j++){
            ++calls;
            if(j)d.solve(old,best,z);else d.solve(best,old,z);
            labels+=d.labels;
            if(z.c<=B&&z.value()>bestVal+1.e-14){
                ++improvs;
                if(z.value()>win.value())win=z;
            }
        }
    };
    if(arm!=3||fill<4)pair(hist[(fill-1)&3]);
    if((arm==3||arm==5)&&fill>=4)pair(hist[(fill-4)&3]);
    if(win.value()>bestVal+1.e-14){
        ++above;
        saved+=100.*(exp(win.value())-exp(bestVal))/(Q+100000.*(n-1));
        if(arm!=1){
            best=win;bestVal=win.value();
            if(arm!=4){keep=win;kbest=bestVal;lo=0;hi=n;++adopted;}
        }
    }
    clocked+=cpu()-t;
}
}
