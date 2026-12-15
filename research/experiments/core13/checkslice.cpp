#define main solver_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V14.cpp"
#undef main
#include "slice.hpp"
#include "surface.hpp"
int main(){
    int changed=0;
    for(int run=0;run<500;++run){
        n=(run%17==0)?500:3+rnd(135);
        budget=200000000000000LL;fixedCost=0;
        qsum=30000*n;
        Route a,b;
        for(int j=1;j<=n;++j){
            a.a[j]=b.a[j]=j;
            len[j]=rnd(50001);price[j]=rnd(10000)+1;
            pred[j].clear();succ[j].clear();
            for(int k=1;k<=n;++k)edge[j][k]={rnd(100001),rnd(1001)};
        }
        if(run%17==0)reverse(b.a.begin()+1,b.a.begin()+n+1);
        else for(int j=n;j>1;--j)swap(b.a[j],b.a[1+rnd(j)]);
        int loc[N];
        for(int i=1;i<=n;++i)loc[b.a[i]]=i;
        for(int i=1;i<=n;++i){
            lo[i]=1+rnd(min(i,loc[i]));hi[i]=n-rnd(n+1-max(i,loc[i]));
            for(int j=i+1;j<=n;++j)if(loc[i]<loc[j]&&!rnd(13)){
                pred[j].push_back(i);succ[i].push_back(j);
            }
        }
        a.measure();b.measure();
        surface::init(a);surface::reduce(b,1);
        Route answer=surface::project(a.quality);
        bestValue=-INF;
        slice::join(a,b);
        assert(answer.a==best.a&&best.cost==answer.cost);
        changed+=answer.a!=a.a&&answer.a!=b.a;
    }
    cout<<"500 "<<changed<<'\n';
}
