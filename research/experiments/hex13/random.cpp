// Additional endpoint-only control. Takes A and B only, no target cut.
#define main v14_entry
#include "../../solvers/CF2291A-Relay-Search-Astra-V14.cpp"
#undef main
#include "cut.hpp"
#include "active.hpp"
using namespace hx;
int place[N];
// Choose an arbitrary destination rank split. Stable partition by that
// split, then recurse. Each inverted pair crosses at its first split.
void split(int l,int r,Word &w){
    if(l>=r)return;
    int k=l+rnd(r-l),at=l;
    for(int i=l;i<=r;++i)if(place[build.a[i]]<=k){
        for(int j=i-1;j>=at;--j){
            assert(place[build.a[j]]>place[build.a[j+1]]);
            build.swapAt(j);w.push_back({j});
        }
        ++at;
    }
    assert(at==k+1);
    split(l,k,w);split(k+1,r,w);
}
int main(int argc,char**argv){
    assert(argc==4);
    readInput();prepare();
    auto load=[](string p){
        ifstream f(p);Route r;
        for(int i=1;i<=n;++i)f>>r.a[i];
        r.measure();
        assert(f&&rescue13::valid(r)&&r.cost<=budget);
        return r;
    };
    Route a=load(argv[1]),b=load(argv[2]);
    for(int i=1;i<=n;++i)place[b.a[i]]=i;
    Word w;
    for(int kind=0;kind<2;++kind){
        int wins=0,mixed=0,first=-1;
        Route cut=a,walk=a;
        Word saved;
        seed=0x6c2f9c24d943a17bULL;
        for(int t=0;t<atoi(argv[3]);++t){
            build.init(a);w.clear();
            if(kind)build.adjacent(a,b,w);else split(1,n,w);
            Replay p;
            auto r=p.run(a,w);
            assert(p.r.a==b.a);
            if(r.value()>walk.value()+eps)walk=r;
            graph.build(a,w,0);auto q=graph.solve(a.quality);
            if(q.cost>budget)continue;
            wins+=q.value()>a.value()+eps;
            mixed+=q.value()>r.value()+eps;
            if(q.value()>cut.value()+eps)cut=q,saved=w,first=t;
        }
        cout<<kind<<" "<<wins<<" "<<mixed<<" "<<first<<" "<<setprecision(14)<<pts(a)
            <<" "<<pts(walk)<<" "<<pts(cut)<<'\n';
        if(first!=-1){
            cout<<"cut";for(int i=1;i<=n;++i)cout<<' '<<cut.a[i];cout<<'\n';
            cout<<"word";for(auto m:saved)cout<<' '<<m.i;cout<<'\n';
        }
    }
}
