namespace Pocket{
int mode,visits;
double elapsed,tag,mu[N],var[N],M[N][N],u[N],v[N],a[N];
void patch(){
    if(!mode||n<2)return;
    double tick=cpu();
    double factor=(mode==7?-1.:mode==8?0.:mode==9?.45:mode==10?1.65:1.);
    double t=mode==11?.22:.16,lambda=mode==3?.13:.30;
    if(mode==6){Odds::mode=4;Odds::patch();elapsed=Odds::sec;return;}
    for(int x=1;x<=n;x++){
        double lo=le(x),hi=ri(x);
        mu[x]=ix[x];var[x]=900.;
        if(mode==1||mode==7||mode==8||mode==9||mode==10||mode==11){
            var[x]=clamp((hi-lo)*13.,100.,2100.);
        }
        if(mode==4){
            mu[x]=.5*(lo+hi);
            var[x]=min(1600.,(hi-lo)*(hi-lo)/12.);
        }
        if(mode==5){
            mu[x]=.65*ix[x]+.175*(lo+hi);
            var[x]=clamp((hi-lo)*18.,120.,2200.);
        }
    }
    for(int i=0;i<=n;i++){
        a[i]=1.;
        if(!i)continue;
        auto cost=[&](double d,double rho){return lambda*min(12.,d*d/rho);};
        for(int k=0;k<topK[i];k++){
            int j=nbr[i][k];
            M[i][j]=exp(clamp((W[i][j]/edgeScale-cost(mu[i]+1-mu[j],var[i]+var[j]+100.))/t,-23.,16.));
        }
        if(V[i].l==1)M[0][i]=exp(-cost(mu[i]-1.,var[i]+100.)/t);
        if(V[i].r==n)M[i][0]=exp(-cost(n-mu[i],var[i]+100.)/t);
    }
    for(int h=0;h<9;h++){
        fill(v,v+n+1,0.);
        for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)v[j]+=a[i]*M[i][j];
        for(int i=0;i<=n;i++)v[i]=1./max(v[i],1.e-60);
        if(h==8)break;
        for(int i=0;i<=n;i++){
            double s=0;for(int j=0;j<=n;j++)s+=M[i][j]*v[j];
            u[i]=a[i]*s;
        }
        for(int i=1;i<=n;i++)a[i]*=exp(-.75*clamp(log(max(u[i],1.e-70)/max(u[0],1.e-70)),-2.5,2.5));
    }
    double mean=0;
    for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
        double q=M[i][j]*a[i]*v[j];M[i][j]=-t*log(max(.01,1.-q));mean+=q*M[i][j];
    }
    mean/=n+1;
    for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
        double q=M[i][j]-mean;
        W[i][j]+=lround(factor*edgeScale*q);
        tag+=q*q;visits+=q>.14;
    }
    elapsed=cpu()-tick;
}
}
