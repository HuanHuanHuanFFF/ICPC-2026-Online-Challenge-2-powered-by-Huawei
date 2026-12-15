"""Compare candidate prices from independent disjoint chains on identical beams."""
from assemble import auto,header,replace,raw
import sys

def price(s):
    s=replace(s,'namespace globalSearch {','''namespace aligncost{
void preparePrices();
ll charge4(int,int);
int style=0;
}
namespace globalSearch {''')
    s=replace(s,'    AssignmentDual dual;\n    minAssignment(n + 1,', '''    if(aligncost::style){
        aligncost::preparePrices();
        int m=aligncost::style;
        double blend=m>=4?.5:1.;
        double gain=m==2||m==5?2.:m==3||m==6?4.:1.;
        for(int x=0;x<=n;++x)for(int y=0;y<=n;++y)if(loss[x][y]<1e20){
            ll v=aligncost::charge4(x,y);
            if(v>=(1LL<<55)){loss[x][y]=INF;continue;}
            double adjust=blend*(gain*.25*v/budget-charge[x][y]);
            charge[x][y]+=adjust;loss[x][y]+=adjust;
        }
    }
    AssignmentDual dual;
    minAssignment(n + 1,''')
    s=replace(s,'namespace rescue13 {',header('core13/aligncost.hpp')+'\nnamespace rescue13 {')
    return s

def test(s):
    return s[:s.index('void optimizeRoute() {')]+r'''
int main(int,char**argv){
    readInput();prepare();softBudget=budget;
    for(int mode=0;mode<5;++mode)for(bool rev:{false,true})construct(rev,mode);
    if(best.cost>budget)return 6;
    Route start=best;
    double duration=atof(argv[2]);
    int mask=atoi(argv[3]);
    for(int m=0;m<=6;++m)if(mask>>m&1){
        cur=best=start;bestValue=best.value();seed=0xa72a91941cd4b258ULL;
        aligncost::style=m;globalSearch::numArcs=0;
        double t=elapsed();
        globalSearch::priceArcs();
        double after=elapsed();
        chainPath::solve(false,76,1e5);
        chainPath::solve(true,76,1e5);
        double hot=elapsed();
        auto scale=best.value()-start.value();
        if(duration>0)twin::run(hot+duration);
        if(!rescue13::valid(best)||best.cost>budget)return 3;
        cerr<<m<<" "<<after-t<<" "<<hot-after<<" "<<scale<<" "<<best.cost/double(budget)<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    s=test(price((auto/'solvers'/'CF2291A-Relay-Search-Astra-V12.2.cpp').read_text(encoding='utf8')))
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(s)
