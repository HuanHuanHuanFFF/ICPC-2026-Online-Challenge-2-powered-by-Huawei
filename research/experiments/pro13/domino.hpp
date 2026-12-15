// C2. The two positions of a slot are adjacent. Different slots must have
// at least one untouched task between them. All values in input milli-units.
namespace domino13 {
using Wide=__int128_t;
struct Result {Route linear,feasible;};
struct Pair {int first,second;bool both; Wide value;};
Result solve(const Route &s,const vector<int> &slots){
    int h=(int)slots.size(),k=2*h,all=(1<<k)-1;
    if(h<1||h>7||!s.quality||s.cost>budget)return {s,s};
    int bit[N]{},x[14],pre[14]{},l[14],r[14],where[N];
    ll out[N]{},pin[N]{};
    for(int i=0;i<k;++i){
        int j=slots[i/2]+i%2;
        if(j<1||j>n||(i>=2&&slots[i/2]<slots[i/2-1]+3))return {s,s};
        x[i]=s.a[j];bit[x[i]]=1<<i;
    }
    for(int i=1;i<=n;++i){
        int v=s.a[i];where[v]=i;
        out[i]=out[i-1]+(bit[v]?0:len[v]);
        pin[i]=pin[i-1]+(bit[v]?0:price[v]);
    }
    for(int i=0;i<k;++i){
        int v=x[i];l[i]=lo[v];r[i]=hi[v];
        for(int p:pred[v]){
            if(bit[p])pre[i]|=bit[p];
            else l[i]=max(l[i],where[p]+1);
        }
        for(int w:succ[v])if(!bit[w])r[i]=min(r[i],where[w]-1);
    }
    auto joint=[&](int a,int b)->Wide{
        Edge e=edge[a][b];
        return Wide(budget)*(500000LL*e.gain-ll(s.quality)*e.risk);
    };
    const ll rate=500000LL*s.quality;
    const Wide minus=-(Wide(1)<<119);
    Pair table[7][14][14];
    for(int j=0;j<h;++j){
        int t=slots[j];
        auto weight=[&](int i,int b)->Wide{
            if(l[i]>t||t>r[i]||l[b]>t+1||t+1>r[b]||(pre[i]>>b&1))return minus;
            int u=x[i],v=x[b];
            ll c=out[t-1]*(price[u]+price[v])+(pin[n]-pin[t+1])*(len[u]+len[v])+len[u]*price[v];
            return joint(s.a[t-1],u)+joint(u,v)+joint(v,s.a[t+2])-Wide(rate)*c;
        };
        for(int i=0;i<k;++i)for(int b=i+1;b<k;++b){
            Wide u=weight(i,b),v=weight(b,i);
            table[j][i][b]={u>=v?i:b,u>=v?b:i,min(u,v)>minus,max(u,v)};
        }
    }
    vector<Wide> dp(all+1,minus);
    vector<int> parent(all+1),amount(all+1);
    dp[0]=0;
    for(int m=1;m<=all;++m)
        amount[m]=amount[m&(m-1)]+len[x[__builtin_ctz(m)]];
    for(int m=0;m<all;++m)if(dp[m]>minus){
        int t=__builtin_popcount(m)/2;
        for(int a=all^m;a;a&=a-1){
            int i=__builtin_ctz(a);
            for(int q=a&(a-1);q;q&=q-1){
                int j=__builtin_ctz(q),to=m|(1<<i)|(1<<j);
                auto &p=table[t][i][j];
                if(p.value==minus||((pre[i]|pre[j])&~to))continue;
                Wide v=dp[m]+p.value-Wide(rate)*amount[m]*(price[x[i]]+price[x[j]]);
                if(v>dp[to])dp[to]=v,parent[to]=m;
            }
        }
    }
    if(dp[all]==minus)return {s,s};
    Route cur=s;int flip[7],freeCount=0;
    for(int j=h-1,m=all;j>=0;--j,m=parent[m]){
        int pair=m^parent[m],i=__builtin_ctz(pair),b=__builtin_ctz(pair&(pair-1));
        auto &p=table[j][i][b];
        int t=slots[j];
        cur.a[t]=x[p.first];cur.a[t+1]=x[p.second];
        if(p.both)flip[freeCount++]=t;
    }
    cur.measure();
    Result res{cur,s};
    for(int m=0;m<(1<<freeCount);++m){
        if(m){
            int t=flip[__builtin_ctz(m)],u=cur.a[t],v=cur.a[t+1];
            int a=cur.a[t-1],b=cur.a[t+2];
            auto delta=[&](int i,int j,int r0,int s0){
                cur.quality+=edge[i][j].gain-edge[r0][s0].gain;
                cur.risk+=edge[i][j].risk-edge[r0][s0].risk;
            };
            delta(a,v,a,u);delta(v,u,u,v);delta(u,b,v,b);
            cur.cost+=len[v]*price[u]-len[u]*price[v];
            swap(cur.a[t],cur.a[t+1]);
        }
        if(cur.cost<=budget&&cur.value()>res.feasible.value())res.feasible=cur;
    }
    return res;
}
}
