struct Offer {
    float x[5];
    double beam=-1e20,close=-1e20;
    int work=0;
} offers[24];
int offerCount,active;
struct Probe {
    void operator()(int p,int q,int r){
        const auto &a=cur.a;
        ll dc=(sumLen[r]-sumLen[q])*(sumPrice[q]-sumPrice[p])
             -(sumLen[q]-sumLen[p])*(sumPrice[r]-sumPrice[q]);
        if(dc>budget-cur.cost)return;
        int x=a[p],y=a[q],z=a[r],i=a[p+1],j=a[q+1],k=a[r+1];
        Arc l=tab[x][j],m=tab[z][i],d=tab[y][k];
        double g=-dc*unitCost+(l.value-tab[x][i].value)+(m.value-tab[z][k].value)+(d.value-tab[y][j].value);
        Offer &o=offers[active];
        o.beam=max(o.beam,g+.85*max({l.credit,m.credit,d.credit}));
        o.close=max(o.close,g);
        ++o.work;
    }
};
