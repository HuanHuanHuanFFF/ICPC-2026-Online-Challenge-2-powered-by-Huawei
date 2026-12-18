namespace Live{
Joint::Batch batch;
int arm,cap=250,step=0,stamp=0,raw=0;
ll calls,good,rec,total,active,greater,improved,charged;
double own,saved;
bool pending=false;
unsigned char f[N][N];
int old[8][N];
void init(int argc,char**argv){
    if(argc<4)abort();
    LIMIT=atof(argv[1]);seed=strtoull(argv[2],nullptr,10);arm=atoi(argv[3]);
    if(argc>4)cap=atoi(argv[4]);
}
void report(){
    fprintf(stderr,"LIVE %lld %lld %lld %.8f %.14f %lld %lld %lld %lld %lld %lld %lld %lld %.10f %.10f\n",
        chains,steps,scanned,cpu(),bestVal,calls,good,rec,total,active,greater,improved,charged,own,saved);
}
void check(double record,double progress,int&lo,int&hi){
    if(!arm||progress>=.835)return;
    if(bestVal>record+1.e-14){
        ++active;
        int*prev=old[raw&7];
        for(int i=1;i<n;i++){
            int x=best.a[i],y=best.a[i+1];++f[x][y];
        }
        for(int x=1;x<=n;x++){
            if(prev[x])--f[x][prev[x]];
            prev[x]=0;
        }
        for(int i=1;i<n;i++)prev[best.a[i]]=best.a[i+1];
        ++raw;stamp=chains;
        pending=arm!=3||!(raw&3);
    }
    if(progress<.09||!pending||(arm!=3&&chains-stamp<6)||raw<3)return;
    pending=false;
    double t=cpu();
    int ids[N],m=(n-1)/6;
    if(m<2)return;
    ++calls;
    long long weight[N];
    for(int i=1;i<n;i++){
        int x=best.a[i],y=best.a[i+1];auto e=E[x][y];
        weight[i]=(arm==5?0LL:1000000000000LL*f[x][y])+500000LL*e.g-ll(best.g)*e.e;
        ids[i-1]=i;
    }
    nth_element(ids,ids+m,ids+n-1,[&](int a,int b){return weight[a]<weight[b]||(weight[a]==weight[b]&&a<b);});
    sort(ids,ids+m);
    Plan ans;
    bool b=batch.solve(best,ans,ids,m,12,cap);
    charged+=batch.work;total+=batch.clip;
    if(b){
        ++good;rec+=batch.sz>1;
        saved+=100.*(exp(ans.value())-exp(bestVal))/(Q+100000.*(n-1));
        if(arm!=1){
            best=ans;bestVal=ans.value();
            if(arm!=4){cur=best;lo=0;hi=n;++improved;}
        }
    }
    own+=cpu()-t;
}
}
