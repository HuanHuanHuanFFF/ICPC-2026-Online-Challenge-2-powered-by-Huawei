#define main submission_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V8.2.cpp"
#undef main
namespace defect {
#include "chords.hpp"
}
struct Inspect {
    double discount=.9,temperature=.085;
    int trials=0;
    void operator()(int p,int q,int r,int s) {
        assert(0<=p&&p<q&&q<r&&r<s&&s<=n);
        if(++trials%29)return;
        Route tmp=cur;
        int t=p+1;
        for(int i=r+1;i<=s;++i)tmp.a[t++]=cur.a[i];
        for(int i=q+1;i<=r;++i)tmp.a[t++]=cur.a[i];
        for(int i=p+1;i<=q;++i)tmp.a[t++]=cur.a[i];
        assert(rescue13::valid(tmp));
        tmp.measure();
        defect::Select ev{discount,0,0,{},{}};
        ev(p,q,r,s);
        if(tmp.cost>budget) assert(ev.close.rank<-1e20);
        else {
            double actual=(tmp.quality-cur.quality)/double(cur.quality)
                -(tmp.risk-cur.risk)*2e-6-(tmp.cost-cur.cost)/double(budget);
            assert(abs(actual/edgeScale-ev.close.rank)<.0001);
        }
    }
};
int main(int argc,char**argv){
    if(argc<2)return 1;
    readInput();prepare();
    ifstream fin(argv[1]);
    for(int i=1;i<=n;i++)fin>>cur.a[i];
    if(!fin)return 2;
    cur.measure();record(cur);
    refresh(1,n);globalSearch::priceArcs();
    defect::priceEdges(cur.quality);
    Inspect inspect;
    for(int i=0;i<4000;++i) {
        int h=rnd(n+1),d=4+rnd(70);
        if(i%2)defect::chord<true>(h,d,inspect);
        else defect::chord<false>(h,d,inspect);
    }
    cout<<inspect.trials<<"\n";
    return 0;
}
