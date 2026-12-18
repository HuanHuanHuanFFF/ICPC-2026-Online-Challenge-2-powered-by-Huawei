// T38. Different time resolutions of the matching price. No file/guide at runtime.
namespace Phase {
constexpr int G=12;
double left[N][G],right[N][G],p[N][G],q[N][G],base[N][N],work[N][N],scratch[N][N];
int mode;
double elapsed,err,high,bonus;
void calendar(){
    Odds::mode=4;Odds::calendar();
    // Retain broad mass outside the incumbent. A small amount of root support
    // helps when an approximate calendar has exact zeros at the wrong time.
    double m[N];
    for(int x=1;x<=n;x++){
        for(int t=Cal::L[x];t<=Cal::R[x];t++)scratch[x][t]=.998*Cal::prob[x][t];
        scratch[x][ix[x]]+=.002;
    }
    for(int r=0;r<5;r++){
        fill(m,m+n+1,0.);
        for(int i=1;i<=n;i++)for(int t=1;t<=n;t++)m[t]+=scratch[i][t];
        for(int i=1;i<=n;i++){
            double a=0;
            for(int t=1;t<=n;t++)a+=scratch[i][t]/=max(m[t],1.e-100);
            for(int t=1;t<=n;t++)scratch[i][t]/=max(a,1.e-100);
        }
    }
    for(int i=1;i<=n;i++)for(int t=1;t<=n;t++){
        left[i][G*t/(n+1)]+=scratch[i][t];right[i][G*(t-1)/(n+1)]+=scratch[i][t];
    }
    left[0][0]=1.;right[0][G*n/(n+1)]=1.;
    for(int i=0;i<=n;i++)for(int k=0;k<G;k++){
        p[i][k]=sqrt(max(0.,left[i][k]));q[i][k]=sqrt(max(0.,right[i][k]));
    }
}
double affinity(int i,int j) {
    if(mode==2||mode==7||mode==8)return 1.;
    double c=0;
    for(int k=0;k<G;k++)c+=p[i][k]*q[j][k];
    c=max(.005,min(1.,c));
    if(mode==3)return c;
    c*=c;c*=c;
    return mode==5?c*c:c;
}
void seed0(){
    for(int i=1;i<=n;i++){
        for(int h=0;h<topK[i];h++){
            int j=nbr[i][h];
            // Phase credit changes only heuristics. Actual permissions stay in the solver.
            base[i][j]=exp(clamp(W[i][j]/(edgeScale*.16),-25.,16.))*affinity(i,j);
        }
        if(V[i].l==1)base[0][i]=affinity(0,i);
        if(V[i].r==n)base[i][0]=affinity(i,0);
    }
}
void channels(){
    auto &z=Odds::edge;
    for(int i=0;i<=n;i++)fill(z[i],z[i]+n+1,0.);
    for(int h=0;h<G;h++){
        double a[N],b[N],col[N];
        double l=0,r=0;
        for(int i=0;i<=n;i++){
            l+=left[i][h];r+=right[i][h];b[i]=right[i][h];
        }
        if(l<=1.e-24||r<=1.e-24)continue;
        for(int it=0;it<5;it++){
            fill(col,col+n+1,0.);
            for(int i=0;i<=n;i++){
                if(left[i][h]<1.e-24){a[i]=0;continue;}
                double x=0;for(int j=0;j<=n;j++)x+=work[i][j]*b[j];
                a[i]=left[i][h]/max(1.e-80,x);
                for(int j=0;j<=n;j++)col[j]+=a[i]*work[i][j];
            }
            for(int j=0;j<=n;j++)b[j]=right[j][h]*l/r/max(1.e-80,col[j]);
        }
        for(int i=0;i<=n;i++)if(a[i]>0)for(int j=0;j<=n;j++)z[i][j]+=a[i]*work[i][j]*b[j];
    }
}
void run(){
    if(!mode||n<2)return;
    double start=cpu();
    if(mode==1){Odds::mode=4;Odds::patch();elapsed=cpu()-start;return;}
    if(mode!=2)calendar();
    seed0();
    auto &z=Odds::edge;
    for(int step=0;step<=int(mode==6||mode==8||mode==11);step++){
        for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
            double v=base[i][j];
            if(step)v/=max(.04,1.-min(z[i][j],1.));
            work[i][j]=v;
        }
        if(mode==7||mode==8)channels();
        else{
            for(int i=0;i<=n;i++)copy_n(work[i],n+1,z[i]);
            Odds::scale();
        }
    }
    double m=0;
    for(int i=0;i<=n;i++){
        double s=0;
        for(int j=0;j<=n;j++){
            double &x=z[i][j];if(x<=0)continue;
            s+=x;high=max(high,x);
            double b=-.16*log(max(.01,1.-x));m+=x*b;x=b;
        }
        err+=fabs(s-1.);
    }
    m/=n+1.;err/=n+1.;
    double w=mode==9?-1.:mode==10||mode==11?.50:mode==12?0.:1.;
    for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)if(z[i][j]>0){
        double v=z[i][j]-m;
        W[i][j]+=lround(edgeScale*w*v);bonus+=v*v;
    }
    elapsed=cpu()-start;
}
}
