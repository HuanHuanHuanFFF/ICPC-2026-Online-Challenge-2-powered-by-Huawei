from pathprobe import prefix
from assemble import replace,raw,header
import sys

def make():
    s=prefix('v14')
    s=replace(s,'constexpr int maxNodes=36;',header('core13/optionmap.hpp')+'constexpr int maxNodes=36;')
    a=s.index('        if(style==1){',s.index('int descend('))
    b=s.index('        while(size) {',a)
    s=s[:a]+'''        remap::scan(node.h,extent,style,width,take,at);
'''+s[b:]
    s=replace(s,'    Pending live[4*maxNodes];','    ++remap::total;\n    Pending live[4*maxNodes];')
    s=replace(s,'            return tree[tail].depth+1;', '''            ++remap::paid;
            remap::steps+=tree[tail].depth+1;
            return tree[tail].depth+1;''')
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
    namespace H=defect::remap;
    for(int m=0;m<10;++m)if(mask>>m&1){
        cur=best=start;bestValue=start.value();seed=0x17f754e629ec0571ULL;
        H::mode=m;pos[0]=0;
        for(int i=0;i<=n;++i)H::head[i].count=H::tail[i].count=0;
        H::seen=H::reused=H::hot=H::better=H::offered=H::total=H::steps=H::paid=0;
        orbit(elapsed()+dur,width);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.cost>budget||q.cost!=best.cost||q.quality!=best.quality||q.risk!=best.risk)return 3;
        cerr<<m<<" "<<H::seen<<" "<<H::reused<<" "<<H::hot<<" "<<H::better<<" "<<H::offered
            <<" "<<H::total<<" "<<H::paid<<" "<<H::steps<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(make())
