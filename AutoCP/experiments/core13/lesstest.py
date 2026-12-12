"""Fork rented and non-rented variants on the same incumbent, exact scorer at end."""
from leasebuild import base
from assemble import raw,replace
import sys

def test():
    s=base()
    s=s[:s.index('void optimizeRoute() {')]
    s=replace(s,'struct Lease {','''double factorT,factorS;
long long leases,attacks;
struct Lease {''')
    s=replace(s,'old[j]={&e,e,.18*f};','old[j]={&e,e,.18*f*factorT};')
    s=replace(s,'old[j]={&e,e,.16*f};','old[j]={&e,e,.16*f*factorS};')
    s=replace(s,'int period=2*n;','++leases;\n        int period=2*n;')
    s=replace(s,'bool broad=!rnd(3);','++attacks;\n        bool broad=!rnd(3);')
    return s+r'''
int main(int,char**argv){
    readInput();prepare();
    Route start;
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();
    double duration=atof(argv[2]);
    int mask=atoi(argv[3]);
    using namespace defect;
    int w=defect::schedule().bridgeWidth;
    for(int m=0;m<=8;++m)if(mask>>m&1){
        seed=0xfacfe7103ad5f875ULL;best=cur=start;bestValue=start.value();
        leases=attacks=0;
        factorT=m==2||m==7?0.:1.;
        factorS=m==4||m==7?0.:1.;
        double end=elapsed()+duration;
        if(m==0)campaign(end,w);
        if(m==1||m==2)tide(end,w);
        if(m==3||m==4)surge(end,w);
        if(m>=5){
            double t=end-duration*(m==8?.60:.29);
            if(m==5)campaign(t,w);
            else tide(t,w);
            surge(end,w);
        }
        Route tested=best;tested.measure();
        if(!rescue13::valid(best)||best.cost>budget||tested.cost!=best.cost||
            tested.quality!=best.quality||tested.risk!=best.risk)return 3;
        cerr<<m<<' '<<leases<<' '<<attacks<<' '<<best.value()-start.value()<<'\n';
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8') as f:f.write(test())
