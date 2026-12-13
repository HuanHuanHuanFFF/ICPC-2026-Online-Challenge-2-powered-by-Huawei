from pathprobe import prefix
from assemble import raw,header,replace
import sys

def make():
    s=prefix('v14')
    s=replace(s,'namespace defect {',header('core13/surface.hpp')+'namespace defect {')
    s=replace(s,'static Node tree[maxNodes];',r'''static Node tree[maxNodes];
void traceOrbit(int x){
    if(!x)return;
    auto &v=tree[x];traceOrbit(v.parent);
    auto &e=v.edit;
    surface::exchange(e.p,e.q,e.r,tree[v.parent].s,v.s,e.gap?4:surface::mode);
}
void projectOrbit(){
    if(!surface::mode)return;
    double begin=elapsed();
    if(surface::mode>4)surface::reduce(cur,surface::mode-4);
    for(int j=1;j<=n;++j)assert(surface::task(j)==cur.a[j]);
    surface::harvest();
    surface::ctr.elapsed+=elapsed()-begin;
}''')
    s=replace(s,'            return tree[tail].depth+1;',r'''            if(surface::mode&&surface::mode<=4){
                traceOrbit(tail);
                surface::exchange(finish.p,finish.q,finish.r,tree[tail].s,cur,finish.gap?4:surface::mode);
            }
            return tree[tail].depth+1;''')
    s=replace(s,'        int target=36;',r'''        if(surface::mode)surface::init(cur);
        int target=36;''')
    s=replace(s,'        for(int x=0;x<=n;++x)tab[x][old[x]]=backup[x];',
              '        projectOrbit();\n        for(int x=0;x<=n;++x)tab[x][old[x]]=backup[x];')
    s=replace(s,'        int period=2*n;','        if(surface::mode)surface::init(cur);\n        int period=2*n;')
    s=replace(s,'        for(int j=0;j<=n;++j)old[j].set(0);','''        projectOrbit();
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
    for(int m=0;m<16;++m)if(mask>>m&1){
        cur=best=start;bestValue=start.value();seed=0x9afee3aad11781acULL;
        surface::mode=m%8;surface::ctr={};
        if(m<8)orbit(elapsed()+dur,width);
        else tide(elapsed()+dur,width);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.cost>budget||q.cost!=best.cost||q.quality!=best.quality||q.risk!=best.risk)return 3;
        auto &x=surface::ctr;
        cerr<<m<<" "<<x.passes<<" "<<x.events<<" "<<x.cells<<" "<<x.links<<" "<<x.mixed<<" "
            <<x.wins<<" "<<x.large<<" "<<x.dropped<<" "<<x.elapsed<<" "<<x.gain<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(make())
