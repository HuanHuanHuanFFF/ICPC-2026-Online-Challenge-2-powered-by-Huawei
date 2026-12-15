#define main oldmain
#include "../../solvers/CF2291A-Relay-Search-Astra-V17.cpp"
#undef main
#include "smith.hpp"
int main() {
    int cases=0,moves=0,tests=0;
    for(int run=0;run<3000;++run){
        n=4+rnd(16);
        qsum=20000*n;budget=1;fixedCost=0;softBudget=1;
        for(int x=1;x<=n;++x)pred[x].clear(),succ[x].clear();
        cur=Route{};
        for(int i=1;i<=n;++i){
            cur.a[i]=i;
            len[i]=rnd(50001);price[i]=1+rnd(10000);
            lo[i]=1+rnd(i);hi[i]=i+rnd(n-i+1);
            for(int j=1;j<i;++j)if(!rnd(7))succ[j].push_back(i),pred[i].push_back(j);
        }
        cur.measure();refresh(1,n);
        for(;;){
            auto before=cur;
            bool any=false;
            for(int i=1;i<n;++i)for(int j=i;j<n;++j)for(int r=j+1;r<=n;++r){
                Route t=before;
                rotate(t.a.begin()+i,t.a.begin()+j+1,t.a.begin()+r+1);
                t.measure();
                if(t.cost<before.cost&&rescue13::valid(t))any=true;
                ++tests;
            }
            int count=smithSweep();moves+=count;
            assert(rescue13::valid(cur));
            Route x=cur;x.measure();
            assert(x.cost==cur.cost);
            assert(any==bool(count)&&any==(cur.cost<before.cost));
            ++cases;
            if(!count)break;
        }
    }
    cout<<cases<<" "<<tests<<" "<<moves<<"\n";
}
