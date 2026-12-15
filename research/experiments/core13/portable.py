"""Maintain low transport with additional disjoint 2-cycles of seams. The
blocks on the two sides have equal thickness; the long middle does not move.
Test as an extra alternative inside the *same* ejection tree, not as polish.
"""
from assemble import replace,raw
from pathprobe import prefix
import sys

def make():
    s=prefix('v14')
    s=replace(s,'constexpr int maxNodes=36;',r'''
int mobile;
long long trials,expanded,featured,selected,mixed,paid,big;
constexpr int maxNodes=36;''')
    s=replace(s,'    Pending live[4*maxNodes];','    ++trials;\n    Pending live[4*maxNodes];')
    s=replace(s,'        while(size) {\n            auto x=history[--size];',r'''
        ++expanded;
        if(mobile&&(!at||mobile>=5)){
            int reach=mobile==1||mobile==3||mobile==5||mobile==7?80:n;
            int b=mobile==3||mobile==4||mobile==7||mobile==8?3:1;
            if(!at||extent<0||mobile==5||mobile==6)
                bridges(node.h,reach,b,take);
            for(auto &e:take.branch)featured+=!!e.gap;
        }
        while(size) {
            auto x=history[--size];''')
    s=replace(s,'        if(!m.apply()) break;','        if(!m.apply()) break;\n        selected+=!!m.gap;')
    s=replace(s,'            return tree[tail].depth+1;',r'''
            ++paid;
            bool jump=finish.gap;
            for(int t=tail;t;t=tree[t].parent)jump|=!!tree[t].edit.gap;
            mixed+=jump;big+=jump&&tree[tail].depth>1;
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
    for(int m=0;m<9;++m)if(mask>>m&1){
        cur=best=start;bestValue=start.value();seed=0x9afee3aad11781acULL;
        trials=expanded=featured=selected=mixed=paid=big=0;mobile=m;
        orbit(elapsed()+dur,width);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.cost>budget||q.cost!=best.cost||q.quality!=best.quality||q.risk!=best.risk)return 3;
        cerr<<m<<" "<<trials<<" "<<expanded<<" "<<featured<<" "<<selected<<" "<<mixed<<" "<<paid<<" "<<big<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8') as f:f.write(make())
