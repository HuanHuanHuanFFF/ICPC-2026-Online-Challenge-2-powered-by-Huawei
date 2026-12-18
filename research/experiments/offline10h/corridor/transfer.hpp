namespace Transfer{
Tide::Engine d;
int arm=0,period=19;
ll calls,wins,interior,labels,active,records,adoptions,native;
double clocked=0.,saved=0.;
void open(int argc,char**argv){
    if(argc<4)abort();
    LIMIT=atof(argv[1]);seed=strtoull(argv[2],nullptr,10);arm=atoi(argv[3]);
    if(argc>4&&atoi(argv[4])!=250)period=atoi(argv[4]);
}
void report(){
    fprintf(stderr,"LIVE %lld %lld %lld %.8f %.14f %lld %lld %lld %lld %lld %lld %lld %lld %.10f %.10f\n",
        chains,steps,scanned,cpu(),bestVal,calls,wins,interior,labels,active,records,adoptions,native,clocked,saved);
}
int value(const Plan&Y,const int*ref,int kind){
    int h=0;
    for(int i=1;i<=n;i++)h+=kind==1?abs(ref[Y.a[i]]-i):int(ref[Y.a[i]]!=Y.a[i-1]);
    return h;
}
void act(double progress,int&lo,int&hi){
    if(!arm||progress>=.85||chains%period||cur.value()>=bestVal-1.e-13)return;
    double t=cpu();++active;
    Plan a,b;
    d.solve(cur,best,a);d.solve(best,cur,b);calls+=2;
    bool rev=a.c>B||(b.c<=B&&b.value()>a.value());
    Plan&Y=rev?b:a;
    if(Y.c<=B&&Y.value()>bestVal+1.e-14){
        ++wins;
        Plan child=cur;
        if(arm==3)child=Y;
        else if(arm!=2){
            int kind=arm==5?2:1;
            int ref[N];for(int i=1;i<=n;i++)ref[cur.a[i]]=kind==1?i:cur.a[i-1];
            int dist=value(Y,ref,kind);
            double H=max(1,rev?best.g:cur.g);
            auto ahead=[&](const Plan&u){
                return u.g-cur.g-H*(.000002*(u.e-cur.e)+(u.c-cur.c)*invB);
            };
            double delta=ahead(Y);
            if(dist>0&&delta>0){
                Plan z;
                d.solve(rev?best:cur,rev?cur:best,z,kind,delta/dist,ref);++calls;
                int dz=value(z,ref,kind);
                if(dz>0&&dz<dist)++interior;
                labels+=dist;native+=dz;
                assert(ahead(z)+1.e-4>=dz*(delta/dist));
                if(z.c<=B&&z.value()>cur.value()+1.e-14)child=z;
            }
        }
        if(child.value()>Y.value())Y=child;
        saved+=100.*(exp(Y.value())-exp(bestVal))/(Q+100000.*(n-1));
        if(arm!=1){
            ++records;
            best=Y;bestVal=Y.value();
            if(child.value()>cur.value()+1.e-14){
                ++adoptions;
                cur=child;lo=0;hi=n;
            }
        }
    }
    clocked+=cpu()-t;
}
}
