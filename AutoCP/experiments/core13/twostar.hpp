// One pivot, two adjacent rotations. Keep a paid and a discounted witness
// for every exposed split port, then let both arms fork within a V12 tree.
struct Witness {
    double key,gain;
    ll dc;
    int cut,pivot;
};
struct Splice {
    Witness paid,carry;
};
template<bool left>
struct Options {
    int h;
    double discount;
    Splice bestAt[46];
    int ids[46],count=0;
    Options(int t,int span,double factor):h(t),discount(factor){
        for(int j=1;j<=span;++j)bestAt[j].paid.key=bestAt[j].carry.key=-INF;
    }
    inline void operator()(int p,int q,int r) {
        auto &a=cur.a;
        const int d=abs(h-q);
        int j=left?p:r;
        ll dc=(sumLen[r]-sumLen[q])*(sumPrice[q]-sumPrice[p])
            -(sumLen[q]-sumLen[p])*(sumPrice[r]-sumPrice[q]);
        Arc b=left?tab[a[p]][a[q+1]]:tab[a[q]][a[r+1]],c=tab[a[r]][a[p+1]];
        if(min(b.credit,c.credit)<0)return;
        double gain=(b.value-tab[a[q]][a[q+1]].value)+(c.value-tab[a[j]][a[j+1]].value)
            -dc*unitCost;
        auto &e=bestAt[d];
        if(e.paid.key<-INF/2)ids[count++]=d;
        if(gain>e.paid.key)e.paid={gain,gain,dc,j,-1};
        double key=gain+discount*max(b.credit,c.credit);
        if(key>e.carry.key)e.carry={key,gain,dc,j,b.credit>=c.credit?j:p+r-q};
    }
};
template<class Visit>
inline void braid(int h,int span,Visit &take){
    if(h<2||h+2>n)return;
    Options<true> left(h,span,take.discount);
    outside<true>(h,span,left);
    if(!left.count)return;
    Options<false> right(h,span,take.discount);
    outside<false>(h,span,right);
    if(!right.count)return;
    auto &a=cur.a;
    double v=take.prefix-tab[a[h]][a[h+1]].value;
    for(int i=0;i<left.count;++i){
        int u=left.ids[i],x=h-u;
        const auto &L=left.bestAt[u];
        for(int j=0;j<right.count;++j){
            int w=right.ids[j],y=h+w;
            const auto &R=right.bestAt[w];
            Arc b=tab[a[x]][a[y+1]];
            if(b.credit<0)continue;
            double base=v+b.value;
            double paid=base+L.paid.key+R.paid.key;
            if(paid>take.close.rank&&L.paid.dc+R.paid.dc<=budget-cur.cost)
                take.close={paid,L.paid.cut,h,R.paid.cut,0,0,paid,x,y};
            double debt=paid+take.discount*b.credit;
            double a1=base+L.carry.key+R.paid.key,b1=base+L.paid.key+R.carry.key;
            double top=max(debt,max(a1,b1));
            double priority=top+take.temperature*globalSearch::gumbel[rnd(16384)];
            if(priority<=take.next.rank)continue;
            auto &p=top==a1?L.carry:L.paid;
            auto &q=top==b1?R.carry:R.paid;
            if(p.dc+q.dc>budget-cur.cost)continue;
            int z=top==debt?h:top==a1?p.pivot:q.pivot;
            take.keep({priority,p.cut,h,q.cut,z,0,base+p.gain+q.gain,x,y});
        }
    }
}
