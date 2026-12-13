// Offline sensitivity experiment. Rows and columns of a square assignment
// are indexed 0..n. Columns are relabelled by their owner in the optimum.
namespace paired {
double c[N][N],w[N][N],d[N][N];
int nxt[N][N],row[N];
void preparePrice(){
    AssignmentDual dual;
    auto match=minAssignment(n+1,[](int i,int j){return c[i][j];},&dual);
    for(int j=0;j<=n;++j){
        row[j]=match.second[j];
        for(int i=0;i<=n;++i){
            int k=row[j];
            w[i][k]=d[i][k]=i==k?0.:max(0.,c[i][j]-dual.u[i]-dual.v[j]);
            nxt[i][k]=k;
        }
    }
    for(int k=0;k<=n;++k)for(int i=0;i<=n;++i){
        double z=d[i][k];int v=nxt[i][k];
        if(k==i)continue;
        for(int j=0;j<=n;++j)if(z+d[k][j]<d[i][j]-1e-12){
            d[i][j]=z+d[k][j];nxt[i][j]=v;
        }
    }
}
struct Result{double first,second,both,interaction;};
Result query(int a,int col1,int b,int col2){
    assert(a!=b&&col1!=col2);
    int x=row[col1],y=row[col2];
    double e=w[a][x]+d[x][a],f=w[b][y]+d[y][b];
    // Modify the optimum along x -> ... -> a. Row a and column x
    // are reserved. The other matched arcs have zero reweighted cost
    // w(i,j)+d(j,a)-d(i,a). Forcing the second arc needs one more path.
    int owner[N];iota(owner,owner+n+1,0);
    int steps=0;
    for(int t=x;t!=a;t=nxt[t][a]){
        owner[nxt[t][a]]=t;assert(++steps<=n);
    }
    double dist[N];fill_n(dist,n+1,INF);
    bool used[N]{};
    dist[owner[y]]=0;
    for(int z=0;z<n;++z){
        int i=-1;
        for(int j=0;j<=n;++j)if(!used[j]&&(i<0||dist[j]<dist[i]))i=j;
        assert(i>=0&&i!=a&&dist[i]<INF);
        if(i==b)break;
        used[i]=true;
        double delta=dist[i]-d[i][a];
        for(int j=0;j<=n;++j)if(j!=x){
            int v=owner[j];
            dist[v]=min(dist[v],delta+w[i][j]+d[j][a]);
        }
    }
    double both=e+w[b][y]+d[y][a]-d[b][a]+dist[b];
    return {e,f,both,both-e-f};
}
void exactTest(){
    mt19937 rng(1763);
    int count=0;
    for(n=2;n<=6;++n)for(int rep=0;rep<16;++rep){
        int p[8];iota(p,p+n+1,0);
        for(int i=0;i<=n;++i)for(int j=0;j<=n;++j)
            c[i][j]=int(rng()%7)-4+(rep&1?(rng()%113)*.001:0.);
        preparePrice();
        double one[8][8],two[8][8][8][8],base=INF;
        for(int i=0;i<=n;++i)for(int j=0;j<=n;++j){
            one[i][j]=INF;
            for(int k=0;k<=n;++k)fill_n(two[i][j][k],n+1,INF);
        }
        do{
            double v=0;
            for(int i=0;i<=n;++i)v+=c[i][p[i]];
            base=min(base,v);
            for(int i=0;i<=n;++i){
                one[i][p[i]]=min(one[i][p[i]],v);
                for(int j=0;j<=n;++j){
                    double &q=two[i][p[i]][j][p[j]];
                    q=min(q,v);
                }
            }
        }while(next_permutation(p,p+n+1));
        for(int i=0;i<=n;++i)for(int j=0;j<=n;++j)if(i!=j)
        for(int a=0;a<=n;++a)for(int b=0;b<=n;++b)if(a!=b){
            auto x=query(i,a,j,b);
            assert(abs(x.first+base-one[i][a])<1e-8&&abs(x.second+base-one[j][b])<1e-8);
            assert(abs(x.both+base-two[i][a][j][b])<1e-8);++count;
        }
    }
    cerr<<"exhaustive checks "<<count<<"\n";
}
}
