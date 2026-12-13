// Tiny-instance check: enumerate every admissible sequence of block lengths;
// the verifier never uses the DP's window/precedence masks or incremental cost.
#define main_macro_for_test
#include "carry.cpp"
long long tried;
double benchmark;
void naive(Route s,int i,int d,int width){
    for(int u=1;u<=min(n-i-1,width);++u){
        for(int v=1;v<=min(n-i-u,width);++v){
            Route t=s;
            int r=i+u+v;
            rotate(t.a.begin()+i-d+1,t.a.begin()+i+u+1,t.a.begin()+r+1);
            ++tried;
            t.measure();
            bool ok=true;
            int at[N];
            for(int j=1;j<=n;++j){
                int x=t.a[j];at[x]=j;
                if(j<lo[x]||hi[x]<j)ok=false;
            }
            for(int x=1;x<=n;++x)for(int y:pred[x])if(at[y]>=at[x])ok=false;
            if(ok){
                double gain=(t.quality-cur.quality)/double(cur.quality)
                           -(t.risk-cur.risk)*2.e-6-(t.cost-cur.cost)/double(budget);
                benchmark=max(benchmark,gain);
            }
            naive(t,r,u,width);
        }
    }
}
int main(){
    int multi=0;
    for(int run=1;run<=600;++run){
        n=5+rnd(8);qsum=40000*n;
        int width=1+rnd(6);
        budget=100000000000LL;
        fixedCost=0;
        for(int i=1;i<=n;++i){
            len[i]=rnd(50001);price[i]=1+rnd(10000);
            lo[i]=(run%2)?1:i-rnd(i);
            hi[i]=(run%2)?n:i+rnd(n+1-i);
            pred[i].clear();
            for(int j=1;j<i;++j)if((run%3)&&!rnd(6))pred[i].push_back(j);
            for(int j=1;j<=n;++j)edge[i][j]={rnd(100001),rnd(1001)};
        }
        cur={};
        iota(cur.a.begin()+1,cur.a.begin()+n+1,1);
        cur.measure();refresh(1,n);
        benchmark=0;
        for(int i=1;i<=n;++i)for(int d=1;d<=min(i,width);++d)naive(cur,i,d,width);
        carry::init(width);
        auto bestMove=carry::solve(width);
        Route result;
        multi+=carry::restore(bestMove,result)>=2;
        if(abs(bestMove.gain-benchmark)>1e-10){
            cerr<<run<<" "<<n<<" "<<width<<" "<<benchmark<<" "<<bestMove.gain<<"\n";
            return 1;
        }
    }
    cout<<"600 "<<tried<<" "<<multi<<"\n";
}
