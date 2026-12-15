#define main original_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V14.cpp"
#undef main
#include "surface.hpp"
int main(){
    int cases=0;
    long long checked=0,ok=0;
    for(int trial=0;trial<360;++trial){
        n=4+rnd(7);budget=50000000000LL;
        qsum=n*53000;fixedCost=0;
        Route a;
        for(int i=1;i<=n;++i){
            a.a[i]=i;
            len[i]=rnd(50001);price[i]=1+rnd(10000);
            lo[i]=1;hi[i]=n;pred[i].clear();succ[i].clear();
            for(int j=1;j<=n;++j)edge[i][j]={rnd(100001),rnd(1001)};
        }
        a.measure();surface::init(a);
        struct Event{int i;int prior;};
        vector<Event> word;
        int last[N]{};
        int length=7+rnd(8);
        for(int t=0;t<length;++t){
            int i=1+rnd(n-1);
            word.push_back({i,last[i]|last[i+1]});
            surface::swapAt(i);
            last[i]=last[i+1]=1<<t;
        }
        if(trial%2==0)for(int x=1;x<=n;++x){
            lo[x]=x-rnd(x);hi[x]=x+rnd(n-x+1);
        }
        auto tangent=[&](const Route&r){
            return r.quality/double(a.quality)-r.cost/double(budget)-2.e-6*r.risk;
        };
        double top=-INF;
        for(int bits=0;bits<1<<length;++bits){
            ++checked;
            Route r=a;bool valid=true;
            for(int j=0;j<length;++j)if(bits>>j&1){
                if(word[j].prior&~bits){valid=false;break;}
                int p=word[j].i;swap(r.a[p],r.a[p+1]);
            }
            if(!valid)continue;
            for(int j=1;j<=n;++j)if(lo[r.a[j]]>j||hi[r.a[j]]<j)valid=false;
            if(!valid)continue;
            ++ok;r.measure();top=max(top,tangent(r));
        }
        Route r=surface::project(a.quality);
        assert(abs(top-tangent(r))<1.e-12);
        ++cases;
    }
    cout<<cases<<" "<<checked<<" "<<ok<<"\n";
}
