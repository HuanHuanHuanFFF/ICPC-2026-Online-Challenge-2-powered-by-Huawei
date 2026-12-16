namespace Contact {
int mode;
double incoming[N][N],outgoing[N][N],totalI[N],totalO[N],spent;
long long used,load;
void fit(){
    if(!mode)return;
    using namespace Cal;
    double start=cpu();
    for(int i=1;i<=n;i++)for(int k=0;k<topK[i];k++){
        int j=nbr[i][k];
        if(cl[i]==cl[j]||match[i][j]<1.e-14)continue;
        double q=Signal::P[i][j]*Signal::U[i]*Signal::V0[j];
        if(!(q>.001))continue;
        q=min(q,1.);
        double c=q/match[i][j];
        int l=max(L[i],L[j]-1),r=min(R[i],R[j]-1);
        for(int t=l;t<=r;t++){
            outgoing[i][t]+=c*prob[j][t+1];
            incoming[j][t+1]+=c*prob[i][t];
        }
        totalO[i]+=q;totalI[j]+=q;
    }
    for(int i=1;i<=n;i++)for(int t=L[i];t<=R[i];t++){
        incoming[i][t]=(incoming[i][t]+max(.12,1.-totalI[i]))/max(1.,totalI[i]+.12);
        outgoing[i][t]=(outgoing[i][t]+max(.12,1.-totalO[i]))/max(1.,totalO[i]+.12);
    }
    double u=mode==2?.06:mode==3?-.06:mode==6?.04:mode==8?-.04:0.;
    double v=mode==4?.10:mode==5?-.10:mode==6||mode==8?.08:mode==7?.04:0.;
    for(int i=1;i<=n;i++)for(int k=0;k<topK[i];k++){
        int j=nbr[i][k];
        double h=match[i][j];
        double l=clamp(log(max(1.e-14,n*h)),-3.,3.),d=0.;
        if(cl[i]!=cl[j]&&h>1.e-14&&Signal::P[i][j]*Signal::U[i]*Signal::V0[j]>.0001){
            double p=0;
            int a=max(L[i],L[j]-1),b=min(R[i],R[j]-1);
            for(int t=a;t<=b;t++)p+=prob[i][t]*prob[j][t+1]*incoming[i][t]*outgoing[j][t+1];
            d=clamp(log(max(1.e-14,p/h)),-3.,3.);
            ++used;load+=b-a+1;
        }
        W[i][j]+=int(lround(ES*(u*l+v*d)));
    }
    spent=cpu()-start;
}
}
