#define TEST_SPRAWL_CERT
#include "cert.cpp"
int main(){
    long long cases=0;
    for(int run=0;run<60;++run){
        n=6+rnd(3);
        qsum=10000*n;
        budget=12000000000LL;
        fixedCost=1000000;
        best=Route{};
        for(int x=0;x<=n;++x){
            pred[x].clear();succ[x].clear();before[x].reset();after[x].reset();
            goodNext[x].clear();goodPrev[x].clear();
        }
        for(int x=1;x<=n;++x){
            best.a[x]=x;
            len[x]=rnd(50001);price[x]=rnd(10000)+1;
            lo[x]=run%3?1+rnd(x):1;hi[x]=run%3?n-rnd(n+1-x):n;
            for(int y=1;y<=n;++y)edge[x][y]={rnd(100001),rnd(1001)};
            for(int y=x+1;y<=n;++y)if(run%4&&!rnd(4))succ[x].push_back(y),pred[y].push_back(x);
        }
        best.measure();prepare();globalSearch::priceArcs();
        cert::D=best.quality;cert::init();
        for(int it=0;it<6;++it){
            for(int x=0;x<=n;++x)for(int y=0;y<=n;++y)
                cert::charge[x][y]=rnd(5)?cert::priceArc(x,y):0;
            auto metric=[](int x,int y){return cert::cost[x][y]+cert::charge[x][y]*(.25/budget);};
            AssignmentDual dual;
            auto [z,assignment]=minAssignment(n+1,metric,&dual);
            for(int y=0;y<=n;++y)cert::priceArc(assignment[y],y,true);
            ll cap=cert::certify(dual);
            Route now=best;
            do{
                if(!rescue13::valid(now))continue;
                ++cases;now.measure();
                if(now.value()>best.value()+cap*1.e-12+1e-13)abort();
                ll used=0;
                for(int i=0;i<=n;++i)used+=cert::priceArc(now.a[i],now.a[i+1]);
                if(used>4*(now.cost-cert::base))abort();
            }while(next_permutation(now.a.begin()+1,now.a.begin()+n+1));
            cert::update(it);
        }
    }
    printf("ok %lld\n",cases);
}
