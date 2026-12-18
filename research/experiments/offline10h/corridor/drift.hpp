namespace Drift {
int arm=0,epoch=0,basis[N][N],d[N][N],u[N],v[N];
double cut[6]={.065,.21,.38,.57,.74,.855},inv,scale,dt=0.,toll=0.;
double b[N],mu[N];ll work=0,done=0;int R;
void open(int argc,char**argv){
    if(argc<4)abort();
    LIMIT=atof(argv[1]);seed=strtoull(argv[2],nullptr,10);arm=atoi(argv[3]);
}
void report(){
    fprintf(stderr,"LIVE %lld %lld %lld %.8f %.14f %d %lld 0 %lld 0 0 0 0 %.9f %.9f\n",
        chains,steps,scanned,cpu(),bestVal,epoch,work,done,dt,toll);
}
int lo[N],hi[N];
struct Max {
    int a,b,c,e,k;
    inline void offer(int x){
        ++k;if(x<=e)return;
        e=c;if(x<=c){e=x;return;}
        c=b;if(x<=b){c=x;return;}
        b=a;if(x<=a){b=x;return;}
        a=x;
    }
    void clear(){a=b=c=e=-100000000;k=0;}
    int get(){return k==0?0:k<6?a:k<11?b:k<16?c:e;}
};
void refresh(double prog){
    if(!arm||epoch>=6||prog<cut[epoch])return;
    double t0=cpu();
    if(!epoch)memcpy(basis,Learn::prior,sizeof basis);
    ++epoch;
    ll so=0,sp=0;
    for(int i=1;i<=n;i++){so+=V[i].o;sp+=V[i].p;}
    scale=.05*edgeScale/1024.;
    for(int i=1;i<=n;i++){
        b[i]=(arm==3?0.:.20)*price*invB*(V[i].p*so-V[i].o*sp)/n;
        mu[i]=ix[i]-b[i]/(2*scale);
        lo[i]=V[i].l;hi[i]=V[i].r;
    }
    Max col[N];for(int j=1;j<=n;j++)col[j].clear();
    int lim=int(edgeScale*.75);
    for(int i=1;i<=n;i++){
        Max row;row.clear();
        for(int q=0;q<topK[i];q++){
            int j=nbr[i][q];
            double t=clamp((mu[i]+mu[j]-1.)*.5,double(max(lo[i],lo[j]-1)),double(min(hi[i],hi[j]-1)));
            double x=t-ix[i],y=t+1.-ix[j];
            d[i][j]=int(clamp(scale*(x*x+y*y)+b[i]*x+b[j]*y,-double(lim),double(lim)));
            row.offer(basis[i][j]-d[i][j]);
        }
        u[i]=row.get();
        for(int q=0;q<topK[i];q++){
            int j=nbr[i][q];col[j].offer(basis[i][j]-d[i][j]-u[i]);
        }
        work+=topK[i];
    }
    for(int j=1;j<=n;j++)v[j]=col[j].get();
    auto center=[&](int*h){
        int avg=accumulate(h+1,h+n+1,0LL)/n;
        for(int i=1;i<=n;i++)h[i]=clamp(h[i]-avg,-lim,lim);
    };
    center(u);center(v);
    double f=arm==5?-.60:arm==4?0.:.60;
    double g=arm==4?.24:arm==6?.12:0.;
    if(epoch==6||arm==1)f=g=0.;
    for(int i=0;i<=n;i++){
        u[i]=int(f*u[i]);v[i]=int(f*v[i]);
    }
    double acc=0.;
    for(int x=0;x<=n;x++)for(int y=0;y<=n;y++){
        int pay=u[x]+v[y]+int(g*d[x][y]);
        W[x][y]-=Learn::prior[x][y]-basis[x][y]+pay;
        Learn::prior[x][y]=basis[x][y]-pay;
        acc+=abs(pay);
    }
    ++done;toll+=acc/(n+1)/(n+1)/edgeScale;
    int*p=cur.a;for(int i=0;i<=n;i++)oldW[p[i]]=W[p[i]][p[i+1]];
    dt+=cpu()-t0;
}
}
