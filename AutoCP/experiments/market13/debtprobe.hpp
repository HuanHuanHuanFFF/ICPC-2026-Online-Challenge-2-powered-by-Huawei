// Unbiased labels from a fixed pool of first moves. Forbid re-using any
// of the three deleted arcs. The opening and closing neighborhoods
// are the same across modes; only the prediction changes.
void probe(){
    cur=best; refresh(1,n);
    double t=elapsed();
    priceEdges(best.quality);
    double tm=elapsed()-t;
    int mode=marketMode;
    struct Sample {double label,raw,cred;};
    vector<Sample> z;
    int qs=0; double peak=0,actual=0,mean=0,plain=0;
    Route orig=best;
    for(int h=0;h<=n;++h){
        marketMode=0;
        Selector<true> sel{.9,.075,0,{},{}};
        neighbors(h,22,sel);
        marketMode=mode;
        double top=-1e50,truth=top,linear=top,p=0,sum=0;
        int n0=0;
        for(auto e:sel.branch){
            if(e.rank<-1e20)break;
            cur=orig; refresh(1,n);
            if(!e.apply())abort();
            int x=cur.a[e.h],y=cur.a[e.h+1];
            float old=tab[x][y].credit;
            float pred=market::credit(x,y,e.h,old);
            Select r{0,0,0,{},{}};
            struct Block {
                const Route &o;
                const Move &e;
                Select &target;
                void operator()(int p,int q,int r){
                    for(int h:{e.p,e.q,e.r})
                        for(auto [i,j]:{pair(p,q),pair(q,r),pair(r,p)})
                            if(o.a[h]==cur.a[i] && o.a[h+1]==cur.a[j+1])return;
                    target(p,q,r);
                }
            } forbid{orig,e,r};
            neighbors(e.h,22,forbid);
            if(r.close.rank<-1e20)continue;
            double label=r.close.rank;
            z.push_back({label,old,pred});
            double f=e.plain+label,g=e.plain+.90*pred;
            if(g>top)top=g,p=f;
            truth=max(truth,f);
            sum+=f; ++n0;
        }
        cur=best=orig; bestValue=best.value(); refresh(1,n);
        if(n0>=2){peak+=truth;mean+=sum/n0;actual+=p;++qs;}
    }
    int q=z.size();
    auto correlate=[&](auto fun){
        double x=0,y=0,a=0,b=0,c=0;
        for(Sample s:z){
            double u=fun(s), v=s.label;
            x+=u; y+=v; a+=u*u; b+=v*v; c+=u*v;
        }
        return (c*q-x*y)/sqrt(max(1e-13,(a*q-x*x)*(b*q-y*y)));
    };
    double base=correlate([](Sample s){return s.raw;});
    double ver=correlate([](Sample s){return s.cred;});
    qs=max(qs,1);
    printf("%d %d %.5f %.6f %.6f %.5f %.5f %.5f %d %.5f\n",
        marketMode,q,tm,ver,base,mean/qs,actual/qs,peak/qs,qs,(actual-mean)/qs);
}
