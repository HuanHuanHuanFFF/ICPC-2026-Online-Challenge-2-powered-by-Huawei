// Warm-up: price the right to buy back a broken seam in any assignment.
// u(x)+v(y) >= w(x,y), so the gain from reconnecting any K seams
// never exceeds K*eta + sum(max(0,u(x)+v(y)-w(x,y)-eta)).
// eta comes from a sample quantile of the entire current route.
int waiverMode=0;
double priced,expiry;
void waiver(double t) {
    priced=t;
    int mode=waiverMode;
    float row[N],col[N],d[N];
    fill_n(row,n+1,-1e30f);
    fill_n(col,n+1,-1e30f);
    for(int x=0;x<=n;++x)for(int y=0;y<=n;++y){
        if(globalSearch::loss[x][y]>1e20)continue;
        row[x]=max(row[x],tile[x][y]);
        col[y]=max(col[y],tile[x][y]);
    }
    for(int i=0;i<=n;++i){
        int x=cur.a[i],y=cur.a[i+1];
        d[i]=.5f*(row[x]+col[y])-tile[x][y];
    }
    float scale=ref*.001*edgeScale;
    int qty=clamp(int((mode==3?.17:.075)*n),1,n-1);
    nth_element(d,d+n-qty,d+n+1);
    float eta=max(d[n-qty],scale*.15f);
    float rate=mode==1?.53f:mode==2?.86f:mode==3?.65f:mode==4?-.35f:.74f;
    rate*=clamp((.88-t)*4.,0.,1.);
    if(mode==5)rate*=int(20*t)%2;
    for(int x=0;x<=n;++x)for(int y=0;y<=n;++y)
        tile[x][y]+=rate*min(.98f*scale,max(0.f,.5f*(row[x]+col[y])-tile[x][y]-eta));
}
