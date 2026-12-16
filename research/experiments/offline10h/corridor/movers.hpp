namespace Movers{
struct Cut{int a,b;ll w;};
struct Provider{
    Gap::Runs dp;
    int var=0,seen=0;
    bool optimize(const Plan&p,const Plan&q,Plan&z,int k,int block){
        int pos[N];
        for(int t=1;t<=n;t++)pos[q.a[t]]=t;
        Cut v[N];int m=0;
        for(int t=1;t<=n;){
            int a=t++,d=pos[p.a[a]]-a;
            if(block)while(t<=n&&pos[p.a[t]]==t+d)++t;
            if(d)v[m++]={a,t-1,ll(d)*d*(t-a)};
        }
        seen=m;
        k=min(k,m);
        if(!k)return false;
        partial_sort(v,v+k,v+m,[](Cut x,Cut y){return x.w!=y.w?x.w>y.w:x.a<y.a;});
        int l[Gap::K],r[Gap::K];var=0;
        for(int j=0;j<k;j++){l[j]=v[j].a;r[j]=v[j].b;var+=r[j]-l[j]+1;}
        return dp.solve(p,k,l,r,z);
    }
};
}
