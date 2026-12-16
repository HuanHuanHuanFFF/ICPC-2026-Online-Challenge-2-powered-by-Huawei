namespace Odds{
int mode;
double sec,edge[N][N],mu[N],var[N],tot,excess;
int trigger;
void calendar(){
    Cal::setup();Cal::fit();
    double s[N]={},target[N]={};
    for(int i=1;i<=n;i++){
        double v=0;
        for(int t=Cal::L[i];t<=Cal::R[i];t++){
            double a=Cal::prob[i][t];
            s[t]+=a;mu[i]+=a*t;v+=t*t*a;
        }
        var[i]=max(16.,v-mu[i]*mu[i]);
    }
    if(mode==3||mode>=4){
        double q=.5;
        for(int i=1;i<=n;i++)q+=s[i],target[i]=q-s[i]*.5;
        for(int i=1;i<=n;i++){
            double t=0;
            for(int j=Cal::L[i];j<=Cal::R[i];j++)t+=target[j]*Cal::prob[i][j];
            mu[i]=.35*mu[i]+.65*t;
        }
    }
}
void scale(){
    double a[N],b[N];
    fill(a,a+n+1,1.);
    for(int h=0;h<=12;h++){
        fill(b,b+n+1,0.);
        for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)b[j]+=edge[i][j]*a[i];
        for(int j=0;j<=n;j++)b[j]=1./max(b[j],1.e-60);
        double c[N]={};
        for(int i=0;i<=n;i++){
            for(int j=0;j<=n;j++){
                double q=edge[i][j]*b[j];
                c[i]+=q;
                if(h==12)edge[i][j]=q*a[i];
            }
            c[i]*=a[i];
        }
        if(h==12){
            for(int i=0;i<=n;i++)excess+=abs(c[i]-1.);
            return;
        }
        for(int i=1;i<=n;i++)a[i]*=exp(-.75*clamp(log(max(c[i],1.e-70)/max(c[0],1.e-70)),-2.5,2.5));
    }
}
void make(){
    for(int i=1;i<=n;i++){
        for(int k=0;k<topK[i];k++){
            int j=nbr[i][k];double t=mu[i]+1.-mu[j];
            double a=mode==1?0.:.3*min(t*t/(100.+var[i]+var[j]),12.);
            edge[i][j]=exp(clamp((W[i][j]/edgeScale-a)/.16,-23.,16.));
        }
        auto endpoint=[&](double d){return mode==1?1.:exp(-1.875*min(12.,d*d/(100.+var[i])));};
        if(V[i].l==1)edge[0][i]=endpoint(mu[i]-1.);
        if(V[i].r==n)edge[i][0]=endpoint(n-mu[i]);
    }
    scale();
}
void patch(){
    if(!mode||n<2)return;
    double start=cpu();
    if(mode!=1)calendar();
    make();
    if(mode>=4){
        double a[N]={};
        for(int i=1;i<=n;i++)for(int k=0;k<topK[i];k++){
            int j=nbr[i][k];
            double q=.55*edge[i][j]*(mu[j]-mu[i]-1)/(var[i]+var[j]+75.);
            a[i]+=var[i]*q;a[j]-=var[j]*q;
        }
        for(int i=1;i<=n;i++)mu[i]=clamp(mu[i]+a[i],1.,double(n));
        make();
    }
    double m=0;
    for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)if(edge[i][j]>0){
        auto &p=edge[i][j];double b=-.16*log(max(.01,1.-p));m+=p*b;p=b;
    }
    m/=n+1.;
    double factor=mode==5?1.8:mode==6?-1.:mode==7?0.:mode==8?.45:1.;
    for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
        double v=edge[i][j]-m;
        if(edge[i][j]>0){W[i][j]+=lround(edgeScale*factor*v);tot+=v*v;trigger+=v>.1;}
    }
    sec=cpu()-start;
}
}
