// Fixed center plus disjoint, non-crossing leaves that cross the center.
// Minimize integer cost in exactly this family. Return a sentinel if infeasible.
namespace star13 {
constexpr ll big=1LL<<59;
Route repair(const Route &s,int l,int r){
    int u=s.a[l],v=s.a[r];
    if(hi[u]<r||lo[v]>l)return {};
    Route z=s;swap(z.a[l],z.a[r]);
    int at[N],pre[N]{},post[N],cutLo=l,cutHi=r-1;
    ll O[N]{},P[N]{};
    bool must[N]{};
    for(int i=1;i<=n;++i){
        int x=z.a[i];at[x]=i;
        O[i]=O[i-1]+len[x];P[i]=P[i-1]+price[x];
        post[x]=n+1;
    }
    for(int x=1;x<=n;++x)for(int y:succ[x]){
        pre[y]=max(pre[y],at[x]);post[x]=min(post[x],at[y]);
        if(at[x]<at[y])continue;
        if(x==u&&y==v)return {};
        if(x==u){must[at[y]]=true;cutHi=min(cutHi,at[y]-1);}
        else {must[at[x]]=true;cutLo=max(cutLo,at[x]);}
    }
    if(cutLo>cutHi)return {};
    // Once the center is fixed, no two leaves have a nonzero cost interaction.
    auto allowed=[&](int x,int i){
        return lo[x]<=i&&i<=hi[x]&&pre[x]<i&&i<post[x];
    };
    int d=r-l-1;
    ll f[2][N];
    vector<unsigned char> par[2];
    for(int side:{0,1}){
        int w=side?n-r:l-1;
        par[side].resize((w+1)*(d+1));
        ll row[N]{};
        f[side][0]=0;
        for(int t=1;t<=d;++t){
            int i=side?r-t:l+t;
            ll diag=row[0];
            if(must[i])row[0]=big;
            for(int j=1;j<=w;++j){
                int h=side?r+j:l-j;
                int a=min(i,h),b=max(i,h),x=z.a[a],y=z.a[b];
                ll old=row[j],opt=row[j-1];
                unsigned char action=1;
                if(!must[i]&&old<opt)opt=old,action=0;
                if(diag<big&&allowed(x,b)&&allowed(y,a)){
                    ll v2=diag+(len[y]-len[x])*(P[b-1]-P[a-1])
                              -(price[y]-price[x])*(O[b-1]-O[a-1]);
                    if(v2<opt)opt=v2,action=2;
                }
                diag=old;row[j]=opt;
                par[side][t*(w+1)+j]=action;
            }
            f[side][t]=row[w];
        }
    }
    ll top=big;int pivot=-1;
    for(int c=cutLo;c<=cutHi;++c){
        ll a=f[0][c-l],b=f[1][r-1-c];
        if(a<big&&b<big&&a+b<top)top=a+b,pivot=c;
    }
    if(pivot<0)return {};
    for(int side:{0,1}){
        int w=side?n-r:l-1;
        int t=side?r-1-pivot:pivot-l,j=w;
        while(t&&j){
            int a=par[side][t*(w+1)+j];
            if(a==2)swap(z.a[side?r-t:l+t],z.a[side?r+j:l-j]);
            t-=a!=1;j-=a!=0;
        }
    }
    z.measure();
    return z;
}
}
