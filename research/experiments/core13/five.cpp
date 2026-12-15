// Exhaustive restricted 3/4/5-cut probes. All old seams must be replaced.
// The tangent to log is used only as a safe upper bound; improving covers
// are evaluated with true integer costs, quality and risk incl. both anchors.
#define main original_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V12.cpp"
#undef main
double w[N][N];
long long total[10],wins[10];
double peaks[10];
int patterns[10][6]={
    {0,2,1,3},{0,3,2,1,4},
    {0,2,1,4,3,5},{0,2,4,1,3,5},{0,2,4,3,1,5},{0,3,1,4,2,5},
    {0,3,2,4,1,5},{0,4,1,3,2,5},{0,4,2,1,3,5},{0,4,3,2,1,5}
};
int cut[6];
double startScore,peak;
int pick;
template<int k,int idx>
inline void check(){
    auto &ord=patterns[idx];
    double gain=0;
    ll prefix=0,dc=0;
    for(int i=0;i<k;++i){
        int l=cut[ord[i]],r=cut[ord[i+1]-1];
        gain+=w[l][r];
        if(i==k-1)break;
        int e=cut[ord[i+1]];
        dc+=(prefix-sumLen[r])*(sumPrice[e]-sumPrice[r]);
        prefix+=sumLen[e]-sumLen[r];
    }
    dc+=sumLen[cut[0]]*(sumPrice[cut[k-1]]-sumPrice[cut[0]]);
    if(gain<=dc/double(budget)-1e-14||cur.cost+dc>budget)return;
    ++total[idx];
    Route t=cur;
    int dest=cut[0];
    for(int i=1;i<k;++i){
        int a=cut[ord[i]-1],b=cut[ord[i]];
        if(!unrestricted)for(int j=a+1;j<=b;++j){
            int x=cur.a[j],q=dest+j-a;
            if(lo[x]>q||hi[x]<q)return;
        }
        for(int j=a+1;j<=b;++j){
            int x=cur.a[j];t.a[++dest]=x;
            for(int y:pred[x]){
                int p=pos[y];
                if(p<=cut[0]||(p>a&&p<=b))continue;
                bool ok=false;
                for(int u=1;u<i;++u)ok|=p>cut[ord[u]-1]&&p<=cut[ord[u]];
                if(!ok)return;
            }
        }
    }
    t.measure();
    assert(rescue13::valid(t)&&dc==t.cost-cur.cost);
    double delta=startScore*expm1(t.value()-cur.value());
    if(delta>1e-9){
        ++wins[idx];
        peaks[idx]=max(peaks[idx],delta);
        if(delta>peak){
            peak=delta;pick=idx;record(t);
        }
    }
}
int main(int,char**argv) {
    readInput();prepare();
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>cur.a[i];
    if(!f)return 2;
    cur.measure();record(cur);refresh(1,n);
    startScore=1e2*exp(cur.value())/(qsum+1e5*(n-1));
    for(int i=0;i<=n;++i)for(int j=0;j<=n;++j){
        auto a=edge[cur.a[i]][cur.a[j+1]],b=edge[cur.a[i]][cur.a[i+1]];
        w[i][j]=(a.gain-b.gain)/double(cur.quality)-2e-6*(a.risk-b.risk);
    }
    int radius=atoi(argv[2]);
    for(cut[0]=0;cut[0]+2<=n;++cut[0]){
        int end=min(n,cut[0]+radius);
        for(cut[1]=cut[0]+1;cut[1]<end;++cut[1])
        for(cut[2]=cut[1]+1;cut[2]<=end;++cut[2]){
            check<3,0>();
            for(cut[3]=cut[2]+1;cut[3]<=end;++cut[3]){
                check<4,1>();
                for(cut[4]=cut[3]+1;cut[4]<=end;++cut[4]){
                    check<5,2>();check<5,3>();check<5,4>();check<5,5>();
                    check<5,6>();check<5,7>();check<5,8>();check<5,9>();
                }
            }
        }
    }
    cerr<<setprecision(10)<<elapsed()<<" "<<peak<<" "<<pick;
    for(int i=0;i<10;++i)cerr<<" "<<total[i]<<" "<<wins[i]<<" "<<peaks[i];
    cerr<<"\n";
    for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
}
