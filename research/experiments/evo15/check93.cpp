// 在同一笔随机预算下比较直接依赖修订版和合流重选版。
#include <cassert>
#include <iostream>
#define SEARCH_MS 1000000
#define main refMain
#define beam baseline
#include "../../solvers/CF2291A-Pro-Beam-Codex-V84.2.cpp"
#undef beam
#undef main
#define main routeMain
#include "../../solvers/CF2291A-Pro-Beam-Codex-V93.cpp"
#undef main

namespace beam {
void example(){
    using namespace paths;
    n=5;Q=10000;base=26;budget=200;floorCost=86;
    o[1]=20;
    for(int i=1;i<=5;i++)p[i]=1;
    p[2]=2;
    edge[1][2]=20000<<10;
    edge[3][4]=edge[4][5]=90000<<10;
    State old{};
    for(int i=1;i<=5;i++)old.seq[i]=i;
    old.cost=126;old.mass=210000;
    save(old);
    double v0=record;
    assert(30000*exp(-.63)>10000*exp(-.43));
    width[1]=width[2]=2;
    graph[1][0]={1,1,40};graph[1][1]={1,2,0};
    graph[2][0]={1,2,0};graph[2][1]={2,1,0};
    for(int k=3;k<=5;k++)width[k]=1,graph[k][0]={k==3?3u:1u,k,0};
    resolve(&old,1);
    assert(best[1]==2 && best[2]==1 && record>v0);
    assert(abs(record-190000*exp(-.43))<1e-6);
    cout<<v0/1000<<" -> "<<record/1000<<"\n";
}

// 重新按输入算费用和路径合法性，不使用图上的累加值。
void verify(){
    ll cost=base,len=0;
    bitset<N> seen;
    int q=Q,e=0;
    for(int k=1;k<=n;k++){
        int j=best[k];
        assert(j>=1 && j<=n && !seen[j] && lo[j]<=k && k<=hi[j]);
        for(int v:out[j])assert(!seen[v]);
        seen.set(j);
        cost+=len*p[j];len+=o[j];
        q+=gain(best[k-1],j);e+=risk(best[k-1],j);
    }
    assert(cost<=budget && abs(q*exp(-double(cost)/budget-.000002*e)-record)<1e-6);
}
// 在更大的图上放宽预算，用主终局处的 log 切线求严格上界。
// V93 的求解器把超预算历史排除了，不能用它返回的值直接作证。
double certificate(int &extraArcs){
    using namespace paths;
    int q=Q,e=0;
    ll c=base,len=0;
    for(int k=1;k<=n;k++){
        int v=baseline::best[k],u=baseline::best[k-1];
        q+=gain(u,v);e+=risk(u,v);c+=len*p[v];len+=o[v];
    }
    assert(q>0 && c<=budget);
    double slope=1.0/q;
    double prev[W]={slope*Q-double(floorCost)/budget},next[W]{};
    for(int k=1;k<=n;k++){
        for(int x=0;x<width[k];x++){
            auto arc=graph[k][x];
            next[x]=-1e100;
            extraArcs+=__builtin_popcount(arc.sources)-1;
            for(uint32_t bits=arc.sources;bits;bits&=bits-1){
                int p=__builtin_ctz(bits);
                int u=graph[k-1][p].item;
                next[x]=max(next[x],prev[p]+slope*gain(u,arc.item)
                    -.000002*risk(u,arc.item)-double(arc.fee)/budget);
            }
        }
        copy_n(next,width[k],prev);
    }
    double delta=*max_element(prev,prev+width[n])-(1-double(c)/budget-.000002*e);
    assert(delta>=-1e-9);
    assert(record<=baseline::record*exp(delta+1e-9));
    return 100*baseline::record*expm1(max(0.,delta))/(Q+100000.*(n-1));
}
void test(const char *file){
    assert(freopen(file,"r",stdin));baseline::input();baseline::ports::prepare();
    assert(freopen(file,"r",stdin));input();ports::prepare();
    int improved=0,rounds=0,extraArcs=0,tied=0;
    double sum=0,upper=0;
    for(int rep=0;rep<6;rep++){
        double weight=rep?.65+.15*rep:1,noise=rep?.5/n:0;
        record=baseline::record=-1;
        bool ok=baseline::build(W,weight,noise,false);
        assert(build(W,weight,noise,false)==ok);
        assert(seed==baseline::seed);
        assert(record>=baseline::record-1e-7);
        if(!ok || record<0)continue;
        assert(baseline::record>0);
        verify();++rounds;
        double bound=certificate(extraArcs);
        upper+=bound;tied+=bound<1e-8;
        if(record>baseline::record+1e-7)++improved;
        sum+=100*(record-baseline::record)/(Q+100000.*(n-1));
    }
    cout.precision(12);
    cout<<rounds<<","<<extraArcs<<","<<tied<<","<<improved<<","<<sum<<","<<upper<<"\n";
}
}
int main(int argc,char **argv){
    if(argc==1)beam::example();
    else beam::test(argv[1]);
}
