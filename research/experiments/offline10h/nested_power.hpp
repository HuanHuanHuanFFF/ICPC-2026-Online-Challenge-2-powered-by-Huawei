namespace Motion{
void start(){
    if(!mode)return;
    double t=cpu();
    int at[N];for(int i=1;i<=n;i++)at[cur.a[i]]=i;
    using namespace Nested;
    for(int i=1;i<=n;i++){
        conn[i].clear();mass[i]=V[i].o+5*V[i].p;
        double mid=.5*(V[i].l+V[i].r),restriction=1.-double(V[i].r-V[i].l)/n;
        double a=mode==1||mode==10?0.:mode==6?.5:mode==11?.9:.80;
        double b=mode==6?.28:mode==11?.65:0.;
        fee[i]=V[i].o+lround(mass[i]*(a*restriction*mid+b*at[i])/n);
    }
    if(mode!=1&&mode!=2){
        double r=mode==3?.025:mode==4?.08:mode==5?.20:.075;
        for(int i=1;i<=n;i++){
            if(mode==7){
                if(at[i]<n)Nested::add(i,cur.a[at[i]+1],lround(50000*r));
                continue;
            }
            int k=0,best0=-100000000;double z=0;
            int y[16];double p[16];
            for(int j=0;j<topK[i]&&k<16;j++){
                int u=nbr[i][j];y[k++]=u;best0=max(best0,W[i][u]);
            }
            for(int j=0;j<k;j++)z+=p[j]=exp(max(-36.,(W[i][y[j]]-best0)/(.125*max(1.,edgeScale))));
            for(int j=0;j<k;j++)Nested::add(i,y[j],lround(50000*r*p[j]/z));
        }
    }
    Nested::compute();
    for(int i=1;i<=n;i++){
        int x=cur.a[i];Motion::guide[x]=clamp(int(lround(Nested::guide[x])),V[x].l,V[x].r);
        pref[i]=pref[i-1]+Motion::guide[x];
    }
    sec=cpu()-t;
}
}
