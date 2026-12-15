// 从互不相邻的真实位置取槽。池内无直接依赖，池外任务不动。
// 以费用平面上的基点线性化，精确上界用于判定这个池是否还有机会。
namespace Pool {
using Big=__int128_t;
constexpr int T=97;
const Big huge=Big(1)<<110;
Big w[T][T];
int match[T],prevCol[T];
void assign(int k){
    Big u[T]={},v[T]={};
    fill(match,match+k+1,0);
    for(int i=1;i<=k;i++){
        int j=0;
        match[0]=i;
        bool used[T]={};
        Big dist[T];
        fill(dist,dist+k+1,huge);
        do{
            int x=match[j],next=0;
            used[j]=true;
            Big step=huge;
            for(int t=1;t<=k;t++)if(!used[t]){
                Big value=w[x][t]-u[x]-v[t];
                if(value<dist[t])dist[t]=value,prevCol[t]=j;
                if(dist[t]<step)step=dist[t],next=t;
            }
            assert(next && step<huge/4);
            for(int t=0;t<=k;t++)
                if(used[t])u[match[t]]+=step,v[t]-=step;
                else dist[t]-=step;
            j=next;
        }while(match[j]);
        while(j){
            int h=prevCol[j];
            match[j]=match[h];j=h;
        }
    }
}
ll det(int x,int y,int z){
    return 1LL*(O[x]-O[z])*(P[y]-P[z])-1LL*(O[y]-O[z])*(P[x]-P[z]);
}
struct Trial {
    int k=0,mobile=0,moved=0; double span=0,bound=0,gain=0,loggain=0; bool valid=false;
};
Trial run(const Route& base,int cap,bool line,Route& sol){
    Trial t; sol=base;
    if(base.g<=0||n<3)return t;
    int a=1+pick(n),b=1+pick(n);
    pair<ll,int> order[N];
    for(int i=1;i<=n;i++)order[i]={line?abs(det(a,base.a[i],b)):ll(rnd()),i};
    sort(order+1,order+n+1);
    bool blocked[N+1]={};
    int k=0,x[T],pos[T],low[T],high[T],beforeO[T],afterP[T];
    for(int i=1;i<=n && k<cap;i++){
        int p=order[i].second,z=base.a[p];
        if(blocked[p] || L[z]==H[z])continue;
        pos[++k]=p;
        blocked[p-1]=blocked[p+1]=true;
        for(int h:out[z])blocked[base.pos[h]]=true;
        for(int h:in[z])blocked[base.pos[h]]=true;
    }
    if(k<2)return t;
    sort(pos+1,pos+k+1);
    t.k=k;
    int o=0,p=0;
    for(int i=1;i<=k;i++){
        x[i]=base.a[pos[i]];
        low[i]=L[x[i]];high[i]=H[x[i]];
        for(int h:in[x[i]])low[i]=max(low[i],base.pos[h]+1);
        for(int h:out[x[i]])high[i]=min(high[i],base.pos[h]-1);
        beforeO[i]=base.u[pos[i]-1]-o;
        afterP[i]=base.v[pos[i]-1]-p;
        o+=O[x[i]];p+=P[x[i]];
    }
    // 在可替换图里，只有位于有向环上的非原位边能进入完美匹配。
    bitset<T> reach[T];
    for(int i=1;i<=k;i++)for(int j=1;j<=k;j++)
        if(low[i]<=pos[j]&&pos[j]<=high[i])reach[i].set(j);
    for(int h=1;h<=k;h++)for(int i=1;i<=k;i++)if(reach[i][h])reach[i]|=reach[h];
    for(int i=1;i<=k;i++)for(int j=1;j<=k;j++)
        if(i!=j && reach[i][j] && reach[j][i]){++t.mobile;break;}
    if(t.mobile<2)return t;
    int z=x[1];
    ll span=LLONG_MAX,over=0;
    for(int h=1;h<=k;h++){
        ll s=0,left=0;
        for(int i=1;i<=k;i++)for(int j=i+1;j<=k;j++){
            ll delta=det(x[i],x[j],x[h]);
            s+=abs(delta);left+=max(0LL,delta);
        }
        if(s<span)span=s,z=x[h],over=left;
    }
    // 不同强连通分量不能交换槽，但可以跨越另一分量的槽，残差仍应计入。
    over=span=0;
    for(int i=1;i<=k;i++)for(int j=i+1;j<=k;j++){
        ll delta=det(x[i],x[j],z);
        over+=max(0LL,delta);span+=abs(delta);
    }
    t.span=double(span)/B;
    for(int i=1;i<=k;i++)for(int j=1;j<=k;j++){
        w[i][j]=huge/2;
        if(!reach[j][i]||pos[j]<low[i]||pos[j]>high[i])continue;
        int y=x[i],l=base.a[pos[j]-1],r=base.a[pos[j]+1];
        ll c=1LL*P[y]*(beforeO[j]+(j-1)*O[z])+1LL*O[y]*(base.v[n]-p-afterP[j]+(k-j)*P[z]);
        ll g=S[l][y]+S[y][r],e=R[l][y]+R[y][r];
        w[i][j]=Big(base.g)*(Big(c)*500000+Big(B)*e)-Big(g)*B*500000;
    }
    assign(k);
    Big u=Big(base.g)*over*500000;
    for(int j=1;j<=k;j++){
        assert(w[match[j]][j]<huge/4);
        u+=w[j][j]-w[match[j]][j];
        sol.a[pos[j]]=x[match[j]];
        t.moved+=match[j]!=j;
    }
    assert(u>=0);
    t.bound=double(u)/base.g/B/500000;
    sol.count();
    assert(legal(sol));
    t.loggain=sol.value()>0?log(sol.value()/base.value()):-1e20;
    assert(t.loggain<=t.bound+1e-10);
    t.valid=sol.c<=B;
    if(t.valid)t.gain=sol.value()-base.value();
    return t;
}
}

