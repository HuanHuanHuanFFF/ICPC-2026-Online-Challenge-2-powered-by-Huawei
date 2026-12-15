#define main archived_entry
#include "../../solvers/CF2291A-Relay-Search-Astra-V8.cpp"
#undef main
namespace defect {
#include "triangle.hpp"
}
using namespace defect;
int main(int argc,char **argv) {
    if(argc<2)return 1;
    readInput();prepare();
    Route s;
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>s.a[i];
    if(!f)return 2;
    s.measure();record(s);cur=s;refresh(1,n);
    softBudget=budget;
    globalSearch::priceArcs();
    priceEdges(s.quality);
    int equal=0,errors=0,cnt=0;
    double worst=0,timeA=0,timeB=0;
    uint64_t sumCheck=0;
    for(int m=0;m<2400;++m){
        int h=rnd(n+1),r=5+rnd(42);
        double d=.70+.03*rnd(11);
        int a=rnd(n+1);
        float &pen=tab[s.a[a]][s.a[a+1]].credit,original=pen;
        if(m%3==0)pen=-1;
        Select exact{d,0,0,{},{}};
        TriSelect quick(h,d,0,0);
        neighbors(h,r,exact);neighbors(h,r,quick);
        pen=original;
        for(int i=0;i<2;++i){
            Move x=i?exact.next:exact.close,y=i?quick.next:quick.close;
            if(x.rank<=-1.e90&&y.rank<=-1.e90)continue;
            ++cnt;
            worst=max(worst,abs(x.rank-y.rank));
            if(abs(x.rank-y.rank)>2e-5)++errors;
            if(x.p==y.p&&x.q==y.q&&x.r==y.r)++equal;
            if(!y.apply())return 3;
            Route t=cur;t.measure();
            if(!rescue13::valid(t)||t.cost>budget||cur.cost!=t.cost||cur.quality!=t.quality||cur.risk!=t.risk)return 4;
            double value=(t.quality-s.quality)/double(s.quality)-2e-6*(t.risk-s.risk)-(t.cost-s.cost)/double(budget);
            if(i)value+=edgeScale*d*tab[t.a[y.h]][t.a[y.h+1]].credit;
            if(abs(value/edgeScale-y.rank)>2.e-5)++errors;
            cur=s;refresh(1,n);
        }
    }
    for(int turn=0;turn<4;++turn){
        seed=314159UL;
        int ver=(turn==1 || turn==2);
        double t=elapsed();
        for(int m=0;m<14000;++m){
            int h=rnd(n+1),v=rnd(12),r=v==0?51:v<5?22:11;
            if(ver){
                TriSelect p(h,.86,.12,0);
                neighbors(h,r,p);sumCheck+=p.next.h;
            }else{
                Select p{.86,.12,0,{},{}};
                neighbors(h,r,p);sumCheck+=p.next.h;
            }
        }
        (ver?timeB:timeA)+=elapsed()-t;
    }
    cout<<cnt<<','<<equal<<','<<errors<<','<<worst<<','<<timeA<<','<<timeB<<','<<timeA/timeB<<','<<sumCheck<<"\n";
    return errors>0?5:0;
}
