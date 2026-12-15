// Entropic assignment in a tube around the current route. The relative
// shift cost and spatial kernel are used only to fit the dual potentials.
// A realized arc has no endpoint displacement and pays no locality tax.
int market;
float rebased[N][N];
double feesTime;
int rounds;
void rescale(int style){
    if(!market)return;
    double start=elapsed();
    ++rounds;
    static float a[N][N];
    double row[N],col[N],mx[N];
    fill_n(row,n+1,1.);fill_n(col,n+1,1.);
    double temp=market==2?.06:market==3?.24:.125;
    double inv=1./temp;
    double cost=market==5||market==6||market==8?1.:0.;
    double local=market==4?0.:market==7?.020:style?.0016:.0065;
    for(int i=0;i<=n;++i){
        int x=cur.a[i];
        double z=-INF;
        for(int j=0;j<=n;++j){
            int y=cur.a[j+1];
            double w=tab[x][y].value-local*abs(i-j);
            if(cost&&i!=j&&x&&y){
                ll dl=sumLen[j]-sumLen[i],dp=sumPrice[j]-sumPrice[i];
                double b=unitCost*min(dl*price[x]-dp*len[x],dp*len[y]-dl*price[y]);
                w-=cost*clamp(b,-.12,1.2);
            }
            z=max(z,w);a[x][y]=w;
        }
        mx[x]=z;
        for(int y=0;y<=n;++y){
            double v=(a[x][y]-z)*inv;
            a[x][y]=v< -22.?0:float(exp(v));
        }
    }
    for(int it=0;it<10;++it){
        double next[N]{};
        for(int x=0;x<=n;++x){
            double sum=0.;
            for(int y=0;y<=n;++y)sum+=a[x][y]*col[y];
            row[x]=1./max(1.e-28,sum);
            for(int y=0;y<=n;++y)next[y]+=a[x][y]*row[x];
        }
        for(int y=0;y<=n;++y)col[y]=1./max(1.e-28,next[y]);
    }
    for(int x=0;x<=n;++x){
        row[x]=mx[x]-temp*log(row[x]);col[x]=-temp*log(col[x]);
    }
    float fraction=market==6?.5f:market==9?0.:1.f;
    for(int x=0;x<=n;++x)for(int y=0;y<=n;++y){
        Arc &e=tab[x][y];
        double value=max(0.,row[x]+col[y]-e.value);
        if(market==8)value=max(.0,value-.15);
        e.credit=(1-fraction)*rebased[x][y]+fraction*float(value);
    }
    feesTime+=elapsed()-start;
}
