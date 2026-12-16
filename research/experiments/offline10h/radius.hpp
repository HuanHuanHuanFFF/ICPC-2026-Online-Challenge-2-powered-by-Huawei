// Conditional uniform interpolation for successor matchings. The teacher is off-line only.
namespace Motion{
int mode,guide[N],pref[N],cycle[N],idx[N],size[N],inv[N],goal[N],old[N],target[N],age;
double weight,scale,prob[N][N];
void enter(){
    auto f=fopen(getenv("GUIDE"),"r");if(!f)abort();
    for(int k=0;k<2;k++){
        int prev=0;
        for(int t=1;t<=n;t++){
            int x;if(fscanf(f,"%d",&x)!=1||x<1||x>n)abort();
            if(k==(mode==8||mode==9)){goal[x]=t;target[prev]=x;prev=x;}
        }
    }
    fclose(f);
    double q[N]={0.};
    for(int k=1;k<=n+1;k++){
        q[k]=q[k-1]+log((4.*k-2)/(k+1.));
        for(int r=1;r<=k;r++)prob[k][r]=exp(q[r-1]+q[k-r]-q[k]);
    }
}
void tick(double p){
    weight=0;
    double w=edgeScale*clamp((.78-p)*4.,0.,1.);
    if(!mode||w==0.)return;
    if(mode==1){
        if(!age++)for(int i=1;i<=n;i++){
            int x=cur.a[i];guide[x]=goal[x];
            pref[i]=pref[i-1]+goal[x];
        }
        weight=.0006*w;return;
    }
    weight=w*(mode==4?.36:mode==6?.6:mode==7?.085:mode>=10?.085:.22);
    if(age++%64)return;
    if(mode>=10)for(int i=0;i<=n;i++)target[best.a[i]]=best.a[i+1];
    for(int i=0;i<=n;i++){
        int x=cur.a[i],y=cur.a[i+1];old[x]=y;inv[y]=x;cycle[i]=-1;
    }
    for(int i=0;i<=n;i++)if(cycle[i]<0){
        int x=i,k=0;
        do{cycle[x]=i;idx[x]=k++;x=inv[target[x]];}while(x!=i);
        size[i]=k;
    }
}
inline double term(int x,int y){
    if(mode==2||mode==8||mode==10)return target[x]==y;
    if(mode==5)return target[x]==y&&old[x]==y;
    int id=cycle[x],z=inv[y];
    if(cycle[z]!=id)return 0.;
    if(mode==3||mode==4||mode==7||mode==9||mode==11)return 1.;
    int k=size[id],r=idx[z]-idx[x];return prob[k][r>0?r:r+k];
}
inline double tilt(int a,int b,int c,int d){
    if(!weight)return 0.;
    if(mode==1){
        int t=(pref[b]-pref[a])*(d-b)+(pref[c]-pref[b])*(d-c-b+a)-(pref[d]-pref[c])*(c-a);
        return clamp(weight*t,-.95*edgeScale,.95*edgeScale);
    }
    int *p=cur.a;
    auto diff=[&](int i,int j){return term(p[i],p[j+1])-term(p[i],p[i+1]);};
    double d0=diff(a,c)+diff(d,b)+diff(c,a);
    if(b!=c)d0+=diff(b,d);
    // For a single rotation the original b becomes the tail of the second new block.
    if(b==c)d0=diff(a,b)+diff(b,d)+diff(d,a);
    scale+=mode==13?d0:0.;
    return mode==13?0.:weight*d0;
}
}
