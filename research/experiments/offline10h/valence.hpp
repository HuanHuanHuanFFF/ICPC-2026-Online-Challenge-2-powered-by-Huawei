// Probe only. Read coefficients but no reference permutation. A single tangent
// quality and the entire price computation remain outside of the measured budget.
namespace Valence{
int mode,rounds;
double start,sec,next,adjust,total;
float L[N][N],R[N][N],u[N],v[N],pr[N][N];
int U[N],V0[N],dx[N],dy[N];
void open(){
    start=cpu();
    auto f=fopen(getenv("PORTS"),"rb");if(!f)abort();
    auto read=[&](float *x){if(fread(x,4,n+1,f)!=size_t(n+1))abort();};
    read(u);read(v);
    for(int i=0;i<=n;i++)read(L[i]),read(R[i]),read(pr[i]);
    if(fgetc(f)!=EOF)abort();fclose(f);
    for(int i=0;i<=n;i++){
        U[i]=W[i][0]-W[0][0];V0[i]=W[0][i];
    }
    sec+=cpu()-start;
}
void tick(double f){
    if(!mode||next>f)return;
    start=cpu();rounds++;
    next=mode==1||mode==7||mode==8||mode==9?2.:f+.12;
    const int *p=mode==6?best.a:cur.a;
    double a[N],b[N],m=0.,h=0.;
    for(int i=0;i<=n;i++){
        int x=p[i];
        double left=0.,right=0.;
        for(int k=1;k<=(i?i:n);k++){
            int y=p[k];
            if(i)right+=R[x][y];
            left+=L[x][y];
        }
        a[x]=price*(u[x]-right)-U[x];
        b[x]=price*(v[x]-left)-V0[x];
        m+=a[x];h+=b[x];
    }
    m/=n+1;h/=n+1;
    int x[N],y[N];
    double weight=mode==4?-.6:mode==3?.28:mode==5?1.:mode==10?.0:.6;
    if(mode>=7&&mode<=9)weight=0.;
    for(int i=0;i<=n;i++){
        int A=int(round(weight*clamp(a[i]-(mode==5?0.:m),-1.8*edgeScale,1.8*edgeScale)));
        int B0=int(round(weight*clamp(b[i]-(mode==5?0.:h),-1.8*edgeScale,1.8*edgeScale)));
        total+=fabs(a[i]-m)+fabs(b[i]-h);
        x[i]=A-dx[i];y[i]=B0-dy[i];dx[i]=A;dy[i]=B0;
    }
    for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
        int amount=x[i]+y[j];
        if(mode==7||mode==8||mode==9)amount=int(lround((mode==7?1.:mode==8?.5:-1.)*edgeScale*pr[i][j]));
        W[i][j]+=amount;Learn::prior[i][j]+=amount;
    }
    for(int i=0;i<=n;i++)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
    sec+=cpu()-start;
}
}
