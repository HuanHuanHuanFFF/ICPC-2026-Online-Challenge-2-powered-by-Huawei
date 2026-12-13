from pathprobe import prefix
from assemble import replace,raw,header
import sys

def make():
    s=prefix('v14')
    s=replace(s,'void orbit(double until,int width) {',header('core13/liquid.hpp')+'\nvoid orbit(double until,int width) {')
    s=replace(s,'    Arc backup[N];\n    while(elapsed()<until){',r'''    Arc backup[N];
    int counter=0;
    if(market)for(int i=0;i<=n;++i)for(int j=0;j<=n;++j)rebased[i][j]=tab[i][j].credit;
    while(elapsed()<until){''')
    s=replace(s,'        int target=36;',r'''        if((counter++%15)==0)rescale(lens::style);
        int target=36;''')
    return s+r'''
int main(int,char**argv){
    readInput();prepare();Route start;
    ifstream f(argv[1]);for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();chainPath::reverseOrder=true;chainPath::cover();
    using namespace defect;
    int width=schedule().bridgeWidth;
    lens::style=globalSearch::numArcs>.859*n*(n-1)&&chainPath::chains.size()>.55*n&&!width;
    double dur=atof(argv[2]);int mask=atoi(argv[3]);
    for(market=0;market<10;++market)if(mask>>market&1){
        cur=best=start;bestValue=start.value();seed=0x9afee3aad11781acULL;
        rounds=0;feesTime=0;
        orbit(elapsed()+dur,width);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.cost>budget||q.cost!=best.cost||q.quality!=best.quality||q.risk!=best.risk)return 3;
        cerr<<market<<" "<<rounds<<" "<<feesTime<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8') as f:f.write(make())
