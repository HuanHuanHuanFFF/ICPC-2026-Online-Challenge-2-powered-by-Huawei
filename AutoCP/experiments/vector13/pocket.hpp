// Maximize only the two linear pieces incident on h. Discount the charge
// on the seller already occupying a port. A narrow Cartesian completion
// keeps a chance of repairing both endpoints beyond the local radius.
template<bool rev>
inline int bargains(int h,int radius,int degree,unsigned &cursor,int *ids) {
    const auto &a=cur.a;
    int x=rev?a[h+1]:a[h];
    int begin=max(0,h-radius),end=min(n,h+radius);
    int count=0;
    float score[10];
    for(int t=begin;t<=end;++t) {
        if(abs(h-t)<2)continue;
        int y=a[t],z=a[t+1];
        Arc e=rev?tab[y][x]:tab[x][z];
        if(e.credit<0)continue;
        float key=.86f*tab[y][z].credit-e.credit+.14f*rolls[(cursor++)&16383]-.006f*abs(t-h);
        if(count==degree&&key<=score[count-1])continue;
        int i=min(degree-1,count);
        while(i>0&&key>score[i-1]){
            score[i]=score[i-1];ids[i]=ids[i-1];--i;
        }
        ids[i]=t;score[i]=key;count+=count<degree;
    }
    return count;
}
template<class Visit>
void portal(int h,int radius,int degree,int width,Visit &v){
    int p[10],q[10];
    int np=bargains<false>(h,radius,degree,v.cursor,p);
    int nq=bargains<true>(h,radius,degree,v.cursor,q);
    for(int i=0;i<np;++i){
        auto row=v.line(h,p[i],true);
        lens::complete(h,p[i],width,row);
        for(int j=0;j<nq;++j){
            int u=p[i],w=q[j];
            if(u>h?(w>u+width||w<h-width):(w>u+width&&w<h-width))row(w);
        }
    }
    for(int j=0;j<nq;++j){
        auto row=v.line(q[j],h,true);
        lens::complete(q[j],h,width,row);
    }
}
