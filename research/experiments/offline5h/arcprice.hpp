namespace ArcPrice {
int mode;
const int INF=800000000;
int A[N][N],D[N][N],row[N],slot[N],prev[N],u[N],v[N],pot[N];
double used;
ll tight,regret;
void init(){
    if(!mode)return;
    double now=cpu();
    for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)A[i][j]=INF;
    for(int i=1;i<=n;i++){
        if(V[i].l==1&&V[i].pre.empty())A[0][i]=0;
        if(V[i].r==n&&V[i].suc.empty())A[i][0]=0;
        for(int k=0;k<topK[i];k++){
            int j=nbr[i][k];
            A[i][j]=wk[i][j]-E[i][j].g+int(lround(.000002*price*E[i][j].e));
        }
    }
    fill_n(row,n+1,-1);
    for(int i=0;i<=n;i++){
        int j=n+1,d[N];row[j]=i;
        bool done[N]={};fill_n(d,n+1,INF);
        while(row[j]>=0){
            int x=row[j],jump=INF,next=-1;done[j]=true;
            for(int k=0;k<=n;k++)if(!done[k]){
                if(A[x][k]<INF){
                    int z=A[x][k]-u[x]-v[k];
                    if(z<d[k])d[k]=z,prev[k]=j;
                }
                if(d[k]<jump||(d[k]==jump&&row[k]<0))jump=d[k],next=k;
            }
            if(jump==INF)return;
            u[i]+=jump;
            for(int k=0;k<=n;k++){
                if(done[k])u[row[k]]+=jump,v[k]-=jump;
                else if(d[k]<INF)d[k]-=jump;
            }
            j=next;
        }
        do{int k=prev[j];row[j]=row[k];slot[row[j]]=j;j=k;}while(j<=n);
    }
    for(int k=0;k<=n;k++){
        int i=row[k];
        for(int j=0;j<=n;j++){
            D[k][j]=A[i][j]==INF?INF:A[i][j]-u[i]-v[j];
            if(D[k][j]<0||(k==j&&D[k][j]))abort();
        }
    }
    for(int k=0;k<=n;k++)for(int i=0;i<=n;i++)if(D[i][k]<INF&&i!=k){
        int z=D[i][k];
        for(int j=0;j<=n;j++)D[i][j]=min(D[i][j],z+D[k][j]);
    }
    int cap=int(4.*edgeScale);
    if(mode!=4)for(int k=0;k<=n;k++){
        ll s=0;for(int i=0;i<=n;i++)s+=min(cap,D[i][k])-min(cap,D[k][i]);
        pot[k]=int(lround(double(s)/(2*n+2)));
    }
    double a=0,b=0;int x[N],y[N];
    for(int i=0;i<=n;i++){
        a+=(x[i]=-W[i][0]+u[i]-pot[slot[i]]);
        b+=(y[i]=-W[0][i]+W[0][0]+v[i]+pot[i]);
    }
    a/=n+1;b/=n+1;
    double alpha=mode==2||mode==4?1.:mode==3||mode==8?.5:mode==5?-.5:0.;
    double beta=mode==6||mode==8?.25:mode==7?-.25:mode==9?.10:0.;
    for(int i=0;i<=n;i++){
        x[i]=int(lround(alpha*clamp(x[i]-a,-.85*edgeScale,.85*edgeScale)));
        y[i]=int(lround(alpha*clamp(y[i]-b,-.85*edgeScale,.85*edgeScale)));
    }
    for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
        int z=0;
        if(A[i][j]<INF){
            int k=slot[i],r=A[i][j]-u[i]-v[j]+pot[k]-pot[j],d=D[j][k]+pot[j]-pot[k];
            if(r<0||d<0||(j==k&&r))abort();
            if(!r)++tight;
            if(d<INF/2)regret+=d;
            z=int(lround(beta*min(1.2*edgeScale,double(d+(mode==9?r:0)))));
        }
        W[i][j]+=x[i]+y[j]-z;
    }
    used=cpu()-now;
}
}
