// No pin gate: the complete transposition neighborhood, including adjacent pairs.
namespace pair13 {
struct Index {
    int at[N],pre[N]{},post[N];
    ll o[N]{},p[N]{};
    explicit Index(const Route &s){
        for(int i=1;i<=n;++i){
            int x=s.a[i];at[x]=i;post[x]=n+1;
            o[i]=o[i-1]+len[x];p[i]=p[i-1]+price[x];
        }
        for(int x=1;x<=n;++x)for(int y:succ[x]){
            pre[y]=max(pre[y],at[x]);post[x]=min(post[x],at[y]);
        }
    }
    ll delta(int a,int b,int x,int y)const{
        return (len[y]-len[x])*(p[b-1]-p[a-1])-(price[y]-price[x])*(o[b-1]-o[a-1]);
    }
};
Route swapBest(const Route &s,bool costs){
    Index index(s);
    auto &p=s.a;
    Route z=s;
    int a=0,b=0;
    for(int i=1;i<n;++i){
        int x=p[i],r=min(hi[x],index.post[x]-1);
        for(int j=i+1;j<=r;++j){
            int y=p[j];
            if(lo[y]>i||index.pre[y]>=i)continue;
            ll nc=s.cost+index.delta(i,j,x,y);
            if(costs){
                if(nc<z.cost)z.cost=nc,a=i,b=j;
                continue;
            }
            if(nc>budget)continue;
            int q=s.quality,e=s.risk;
            auto change=[&](int u,int v,int f,int g){
                q+=edge[f][g].gain-edge[u][v].gain;
                e+=edge[f][g].risk-edge[u][v].risk;
            };
            change(p[i-1],x,p[i-1],y);change(y,p[j+1],x,p[j+1]);
            if(i+1==j)change(x,y,y,x);
            else{change(x,p[i+1],y,p[i+1]);change(p[j-1],y,p[j-1],x);}
            if(q<=0)continue;
            if(z.quality>0&&(q-z.quality)/double(z.quality)-2e-6*(e-z.risk)
                    -(nc-z.cost)/double(budget)<-1e-13)continue;
            if(log(double(q))-2e-6*e-nc/double(budget)>z.value()+1e-13)
                a=i,b=j,z.quality=q,z.risk=e,z.cost=nc;
        }
    }
    if(a){swap(z.a[a],z.a[b]);z.measure();}
    return z;
}
}
