namespace RankLoss{
int mode;
double w[N],q[N],f[N],s[N],t[N],duration,tried,full,hit;
int id[N],lev[N],pen[N][N];
double regret(int a,int b){
    int i=id[a],j=id[b];
    double z=(q[i]+q[j])/(w[i]+w[j]);
    int l=a,r=b;
    while(r-l>1){int m=(l+r)>>1;if(f[id[m]]<=z)l=m;else r=m;}
    return w[i]*(t[l]-t[a])-q[i]*(s[l]-s[a])+q[j]*(s[b]-s[l])-w[j]*(t[b]-t[l]);
}
void prior(){
    if(!mode)return;
    double start=cpu();Density::compute();double scale=(mode<=2?1.:.2);
    for(int i=1;i<=n;i++){
        w[i]=mode<=2?V[i].p:V[i].o+5*V[i].p;
        double r=Density::pr[i];f[i]=mode==1?double(V[i].o)/V[i].p:mode==2?5*(1-r)/r:1-r;
        q[i]=w[i]*f[i];id[i]=i;
    }
    sort(id+1,id+n+1,[](int i,int j){return f[i]<f[j];});
    for(int k=1;k<=n;k++){
        int i=id[k];lev[i]=k;s[k]=s[k-1]+w[i];t[k]=t[k-1]+q[i];
    }
    for(int a=1;a<=n;a++)for(int b=a+1;b<=n;b++){
        int i=id[a],j=id[b];
        double internal=mode==8?0.:w[i]*q[j]-q[i]*w[j];
        double other=mode==7?0.:max(0.,regret(a,b));
        double coeff=price*invB*scale*(mode==4?.25:mode==5?.65:mode==11?.05:.125);
        int cap=lround((mode==11?.27:.72)*edgeScale);
        int x=min<long long>(cap,llround(other*coeff)),y=min<long long>(cap,llround((other+internal)*coeff));
        if(mode==6)x=-x,y=-y;
        pen[i][j]=x;pen[j][i]=y;
        full+=x+y;hit+=(x==cap)+(y==cap);tried+=2;
    }
    duration=cpu()-start;
}
inline int correction(int i,int j){return mode&&mode!=12?pen[i][j]:0;}
}
