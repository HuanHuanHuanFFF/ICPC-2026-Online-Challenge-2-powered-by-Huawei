#define TEST_SPRAWL_WEAVE
#include "weave.cpp"
int main(){
    long long tested=0,positive=0,wins=0;
    for(int run=0;run<300;++run){
        n=7+rnd(8);
        qsum=50000*n;
        budget=22000000000LL;
        fixedCost=100000;
        best=Route{};
        for(int x=0;x<=n;++x){
            pred[x].clear();succ[x].clear();before[x].reset();after[x].reset();
            goodNext[x].clear();goodPrev[x].clear();
            weave::prevReq[x]=weave::ban[x]=0;
            fill_n(weave::cheap[x],n+1,0LL);
        }
        for(int x=1;x<=n;++x){
            best.a[x]=x;
            len[x]=rnd(50001);price[x]=rnd(10000)+1;
            lo[x]=run%3?1+rnd(x):1;hi[x]=run%3?n-rnd(n+1-x):n;
            for(int y=1;y<=n;++y)edge[x][y]={rnd(100001),rnd(1001)};
            for(int y=x+1;y<=n;++y)if(run%4&&!rnd(5))succ[x].push_back(y),pred[y].push_back(x);
        }
        best.measure();prepare();
        bestValue=best.value();
        int w=2+rnd(n-1);
        Route src=best,now;
        double optimum=bestValue;
        for(int mask=1;mask<(1<<n)-1;++mask){
            int start=countr_zero(unsigned(mask)),end=bit_width(unsigned((1<<n)-1-mask));
            if(end-start<2||end-start>w)continue;
            ++tested;
            int t=0;
            for(int b:{0,1})for(int i=0;i<n;++i)if(((mask>>i)&1)==b)now.a[++t]=i+1;
            if(!rescue13::valid(now))continue;
            now.measure();
            if(now.cost>budget)continue;
            using Z=__int128_t;
            Z v=Z(now.quality-src.quality)*500000*budget-Z(now.risk-src.risk)*src.quality*budget-Z(now.cost-src.cost)*src.quality*500000;
            if(v>0)++positive;
            if(now.value()>src.value())++wins;
            optimum=max(optimum,now.value());
        }
        timeLimit=1e8;
        weave::run(w);
        if(weave::valid!=positive||weave::real!=wins||bestValue!=optimum){
            cerr<<run<<' '<<n<<' '<<w<<' '<<positive<<' '<<weave::valid<<' '<<wins<<' '<<weave::real<<endl;
            abort();
        }
    }
    printf("ok %lld %lld %lld\n",tested,positive,wins);
}
