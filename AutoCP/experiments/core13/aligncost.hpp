// Compute a lower charge for putting i directly before j. In the projection
// onto another chain, i and j must see the *same* head at their common cut.
// Half of a task's projected charge is collected at each adjacent arc.
namespace aligncost {
using namespace chainPath;
ll forwardFee[N][N];
ll priceAt[N][2*N];
int start[N],lb[N][N],ub[N][N],rankIn[N];
int groups;
void preparePrices(){
    prepareChains(false);
    for(int i=1;i<=n;++i)copy_n(fee[i],n+1,forwardFee[i]);
    groups=int(chains.size());
    reverseOrder=true;
    vector<vector<int>> inv=chains;
    for(auto &c:inv)reverse(c.begin(),c.end());
    for(int i=1;i<=n;++i){
        startDate[i]=n+1-hi[i];endDate[i]=n+1-lo[i];
        fill_n(fee[i],n+1,0LL);
    }
    for(int i=0;i<groups;++i)for(int j=0;j<i;++j)project(inv[i],inv[j]);
    reverseOrder=false;
    int z=0;
    for(int c=0;c<groups;++c){
        const auto &seq=chains[c];
        int m=int(seq.size());start[c]=z;
        for(int j=0;j<m;++j)rankIn[seq[j]]=j;
        for(int x=0;x<=n;++x){
            int a=0,b=m;
            for(int j=0;j<m;++j){
                if(forced[x][seq[j]])a=max(a,j+1);
                if(forced[seq[j]][x])b=min(b,j);
            }
            lb[x][c]=a;ub[x][c]=b;
            for(int j=0;j<=m;++j){
                ll u=forwardFee[x][j<m?seq[j]:0];
                ll v=fee[x][j>0?seq[j-1]:0];
                priceAt[x][z+j]=u+v;
            }
        }
        z+=m+1;
    }
}
ll charge4(int x,int y){
    ll sum=0;
    for(int c=0;c<groups;++c){
        int l=max(lb[x][c],lb[y][c]),r=min(ub[x][c],ub[y][c]);
        // For the chain of x the cut lies after x, for y before y.
        if(x&&owner[x]==c)l=max(l,rankIn[x]+1),r=min(r,rankIn[x]+1);
        if(y&&owner[y]==c)l=max(l,rankIn[y]),r=min(r,rankIn[y]);
        if(!x)r=min(r,0);
        if(!y)l=max(l,int(chains[c].size()));
        if(l>r)return big;
        ll val=big;
        for(int j=start[c]+l;j<=start[c]+r;++j)
            val=min(val,priceAt[x][j]+priceAt[y][j]);
        sum+=val;
    }
    return sum;
}
} // namespace aligncost
