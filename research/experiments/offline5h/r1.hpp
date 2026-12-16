namespace Joint {
int mode,rounds,pv[N],rw[N],cl[N],seen[N],changed;
double next,spent;
void refresh(double pct){
    if(!mode||pct<next||pct>.968)return;
    double begin=cpu();
    if(!rounds)Locks::init();
    ++rounds;next=rounds*(1./16);
    Locks::project(12,482058219121ULL+rounds*7493);
    double avg=0,val[N]={};
    for(int i=1;i<n;i++){
        val[i]=clamp((Locks::dense[i]+Locks::lag[i])*(.2*price*invB),0.,.64*edgeScale);
        avg+=val[i];
    }
    avg/=n+1;
    for(int i=0;i<=n;i++){
        int x=cur.a[i],y=cur.a[i+1];
        seen[x]=y;
        pv[x]=lround(val[i]-avg);
        if(mode==2||mode==3)rw[x]=cl[y]=lround((mode==2?1.:-1.)*(val[i]-avg)*.5);
    }
    spent+=cpu()-begin;
}
inline int key(int i){
    int x=cur.a[i],y=cur.a[i+1];
    return W[x][y]-(mode==1&&seen[x]==y?pv[x]:0);
}
}
