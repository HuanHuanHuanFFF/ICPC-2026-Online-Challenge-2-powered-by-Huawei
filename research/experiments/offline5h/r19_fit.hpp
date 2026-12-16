namespace Drift {
void fit(){
    if(!mode)return;
    double start=cpu(),sum[N]={},mu[N]={},cdf[N]={},corr[N]={};
    for(int i=1;i<=n;i++)for(int t=Cal::L[i];t<=Cal::R[i];t++){
        double v=Cal::prob[i][t];sum[t]+=v;mu[i]+=t*v;
    }
    double mass=.5;for(int t=1;t<=n;t++){cdf[t]=mass+.5*sum[t]-t;mass+=sum[t];}
    for(int i=1;i<=n;i++)for(int t=Cal::L[i];t<=Cal::R[i];t++)corr[i]+=cdf[t]*Cal::prob[i][t];
    double so[N]={},si[N]={},co[N]={},ci[N]={};
    if(mode>=3){
        for(int i=1;i<=n;i++)for(int k=0;k<topK[i];k++){
            int j=nbr[i][k];
            double w=Signal::P[i][j]*Signal::U[i]*Signal::V0[j];if(!(w>.001))continue;
            int l=max(Cal::L[i],Cal::L[j]-1),r=min(Cal::R[i],Cal::R[j]-1);
            double a=0,b=0;
            for(int t=l;t<=r;t++){
                double m=Cal::prob[i][t]*Cal::prob[j][t+1];a+=m;b+=t*m;
            }
            if(a<1.e-20)continue;
            ++edges;w*=sqrt(w);
            double mid=b/a;
            so[i]+=w*(mid-mu[i]);co[i]+=w;
            si[j]+=w*(mid+1-mu[j]);ci[j]+=w;
        }
    }
    for(int x=1;x<=n;x++){
        double k=mu[x];
        if(mode!=1&&mode!=3)k+=corr[x];
        if(mode>=3)k+=.48*(so[x]/max(co[x],1.e-18)+si[x]/max(ci[x],1.e-18));
        guide[x]=lround(clamp(k,1.,double(n)));
    }
    for(int i=1;i<=n;i++)H[i]=H[i-1]+guide[cur.a[i]];
    cap=.60*ES;
    timecost=cpu()-start;
}
void tick(double f){
    c=(!mode||mode==8||!cap)?0.:ES*(mode==7?-.00016:mode==5?.00042:.00018)*clamp((.74-f)*4.,0.,1.);
}
}
