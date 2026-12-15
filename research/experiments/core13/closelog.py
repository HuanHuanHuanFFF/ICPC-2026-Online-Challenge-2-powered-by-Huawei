"""Causally closed history. No random suffix replay or heuristic resplicing."""
from pathprobe import prefix
from assemble import raw,header,replace
import sys

def make():
    s=prefix('v14')
    s=replace(s,'static Node tree[maxNodes];','static Node tree[maxNodes];\n'+header('core13/closelog.hpp'))
    s=replace(s,'            return tree[tail].depth+1;',r'''            if(traceCut::mode){
                traceCut::walk(tail);
                traceCut::save(finish,tree[tail].s,cur);
            }
            return tree[tail].depth+1;''')
    s=replace(s,'        int target=36;',r'''        traceCut::reset();
        int target=36;''')
    s=replace(s,'            if(!num&&t>zone)break;',r'''            if(traceCut::mode>=4&&traceCut::size>93){
                traceCut::tryIt();traceCut::reset();
            }
            if(!num&&t>zone)break;''')
    s=replace(s,'        for(int x=0;x<=n;++x)tab[x][old[x]]=backup[x];',
              '        traceCut::tryIt();\n        for(int x=0;x<=n;++x)tab[x][old[x]]=backup[x];')
    s=replace(s,'        int period=2*n;','        traceCut::reset();\n        int period=2*n;')
    s=replace(s,'        for(int j=0;j<=n;++j)old[j].set(0);','''        traceCut::tryIt();
        for(int j=0;j<=n;++j)old[j].set(0);''')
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
    for(int m=0;m<11;++m)if(mask>>m&1){
        cur=best=start;bestValue=start.value();seed=0x9afee3aad11781acULL;
        traceCut::mode=m<7?m:m-7;traceCut::stats={};
        if(m<7)orbit(elapsed()+dur,width);
        else tide(elapsed()+dur,width);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.cost>budget||q.cost!=best.cost||q.quality!=best.quality||q.risk!=best.risk)return 3;
        auto &x=traceCut::stats;
        cerr<<m<<" "<<x.queries<<" "<<x.actions<<" "<<x.links<<" "<<x.nonprefix<<" "
            <<x.promising<<" "<<x.legal<<" "<<x.newBest<<" "<<x.duration<<" "<<x.profit<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(make())
