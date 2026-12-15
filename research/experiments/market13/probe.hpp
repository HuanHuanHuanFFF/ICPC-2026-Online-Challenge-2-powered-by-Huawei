// Snapshot test: predict the best affordable one-step repair at each held cut.
void probe(){
    cur=best;
    refresh(1,n);
    double t=elapsed();
    priceEdges(best.quality);
    double tm=elapsed()-t;
    struct Sample {double label,raw,cred;};
    vector<Sample> z;
    for(int h=0;h<=n;++h){
        Select sel{0,0,0,{},{}};
        neighbors(h,36,sel);
        if(sel.close.rank>-1e10){
            Arc a=tab[cur.a[h]][cur.a[h+1]];
            z.push_back({sel.close.rank,-a.value,a.credit});
        }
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
    sort(z.begin(),z.end(),[](Sample a,Sample b){return a.cred>b.cred;});
    double sum=0,mean=0,peak=0,cred=0; int h=q/5;
    for(int i=0;i<q;++i){
        sum+=z[i].label; cred+=z[i].cred;
        if(i<h)mean+=z[i].label;
    }
    sort(z.begin(),z.end(),[](Sample a,Sample b){return a.label>b.label;});
    for(int i=0;i<h;++i)peak+=z[i].label;
    printf("%d %d %.5f %.6f %.6f %.5f %.5f %.5f %.5f %.5f\n",
        marketMode,q,tm,ver,base,sum/q,mean/h,peak/h,cred/q,mean/h-sum/q);
}
