"""Equal-time isolated radial moves and stratified root selection."""
from assemble import raw,replace
from radialbuild import build
import sys

def driver():
    s=build(False,True)
    s=s[:s.index('void optimizeRoute() {')]
    s=replace(s,'int style;\n','''int style,radiusRange,grainSize,thickness;
long long turns;
''')
    s=replace(s,'constexpr int reach=96,grain=14;','int reach=radiusRange,grain=grainSize;')
    s=replace(s,'complete(h,peer,10,take);','complete(h,peer,thickness,take);')
    s=replace(s,'complete(~peer,h,10,take);','complete(~peer,h,thickness,take);')
    s=replace(s,'int style=lens::style;','int style=lens::style;\n    ++lens::turns;')
    return s+r'''
int main(int,char**argv){
    readInput();prepare();
    Route start;
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();
    double dur=atof(argv[2]);
    int mask=atoi(argv[3]);
    using namespace defect;
    for(int m=0;m<10;++m)if(mask>>m&1){
        cur=best=start;bestValue=start.value();seed=0xfacfe7103ad5f875ULL;
        int d[]={0,96,64,120,144,96,60,64,80,36};
        int g[]={1,14,9,20,17,12,8,12,13,6};
        int w[]={1,10,6,6,13,18,16,5,8,8};
        lens::style=m?1:0;
        lens::turns=0;
        lens::radiusRange=d[m];lens::grainSize=g[m];lens::thickness=w[m];
        campaign(elapsed()+dur,0);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.quality!=best.quality||q.cost!=best.cost||q.risk!=best.risk)return 3;
        cerr<<m<<" "<<lens::turns<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8') as f:f.write(driver())
