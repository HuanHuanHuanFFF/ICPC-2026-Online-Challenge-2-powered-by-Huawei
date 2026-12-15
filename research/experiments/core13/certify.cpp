// Upper envelope for the whole family of disjoint rotations. The identity
// has value 0. The true log improvement is bounded by the tangent; there
// is deliberately no budget cutoff inside the DP.
#define main old_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V10.cpp"
#undef main
namespace certify {
struct Cell{double v;int prev;};
Cell state[N][N],join[N][N];
double w[N][N];
long long total;
double solve(int cap){
    total=0;
    const auto &a=cur.a;
    for(int i=0;i<=n;++i)for(int j=1;j<=n+1;++j){
        auto t=edge[a[i]][a[j]];
        w[i][j]=t.gain/double(cur.quality)-2.e-6*t.risk;
    }
    for(int i=0;i<=n;++i)
        for(int j=0;j<=n;++j)state[i][j]={-INF,-1};
    for(int k=0;k<=n;++k){
        state[k][k]={k?join[k-1][k].v:0,k-1};
        // Boundary choice followed by the best path to the next head.
        for(int i=k+1;i<=min(n+1,k+cap+1);++i){
            Cell opt{-INF,-1};
            for(int j=max(0,k-cap);j<=k;++j)if(state[k][j].v>-INF/2){
                double v=state[k][j].v+(w[j][i]-w[k][k+1]);
                if(v>opt.v)opt={v,j};
            }
            join[k][i]=opt;
        }
        int limit=min(n,k+cap);
        for(int p=k-1;p>=max(0,k-cap);--p){
            int x=a[p+1];
            limit=min(limit,k+hi[x]-p-1);
            for(int y:succ[x])if(pos[y]>k)limit=min(limit,pos[y]-1);
            if(limit<=k)break;
            ll v=sumLen[k]-sumLen[p],u=sumPrice[k]-sumPrice[p];
            double start=join[p][k+1].v;
            for(int r=k+1;r<=limit;++r){
                if(r-k+p<lo[a[r]]){limit=r-1;break;}
                ll dc=(sumLen[r]-sumLen[k])*u-(sumPrice[r]-sumPrice[k])*v;
                double value=start+(w[r][p+1]-w[k][k+1])-dc/double(budget);
                if(value>state[r][k].v)state[r][k]={value,p};
                ++total;
            }
        }
    }
    Route q;
    int count=0;
    for(int r=n,y=n+1;r;){
        int k=join[r][y].prev;
        if(k==r){q.a[r]=a[r];y=r--;continue;}
        int p=state[r][k].prev;
        copy(a.begin()+k+1,a.begin()+r+1,q.a.begin()+p+1);
        copy(a.begin()+p+1,a.begin()+k+1,q.a.begin()+p+1+r-k);
        ++count;
        r=p;y=k+1;
    }
    q.measure();
    assert(rescue13::valid(q));
    double z=(q.quality-cur.quality)/double(cur.quality);
    double ub=z-(q.cost-cur.cost)/double(budget)-2.e-6*(q.risk-cur.risk);
    assert(abs(ub-join[n][n+1].v)<1e-10);
    cerr<<cap<<" "<<count<<" "<<total<<" "<<setprecision(12)<<ub<<" "<<z<<" "
        <<(q.cost<=budget)<<" "<<q.value()-cur.value()<<" ";
    return ub;
}
}
int main(int,char**argv){
    readInput();prepare();
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>cur.a[i];
    if(!f)return 2;
    cur.measure();refresh(1,n);
    double previous=0;
    for(int cap:{11,55,n}){
        double begin=elapsed();
        double ub=certify::solve(min(cap,n));
        assert(ub>=previous-1e-10);
        previous=ub;
        cerr<<elapsed()-begin<<'\n';
    }
}
