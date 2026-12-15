"""Trace how first improvement truncates a branch. Ablate discrepancy rules."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import auto,raw,replace

def prefix(v='v12'):
    s=(auto/'solvers'/source_name(v)).read_text(encoding='utf8')
    s=s[:s.index('void optimizeRoute() {')]
    return s

def test(s):
    return s+r'''
int main(int,char**argv) {
    readInput();prepare();
    Route start;
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();
    chainPath::reverseOrder=false;
    chainPath::cover();
    bool broad=globalSearch::numArcs>.859*n*(n-1)&&chainPath::chains.size()>.55*n;
    double dur=atof(argv[2]);
    int mask=atoi(argv[3]);
    using namespace defect;
    int w=defect::schedule().bridgeWidth;
    lens::style=broad;
    for(int m=0;m<27;++m)if(mask>>m&1){
        best=cur=start;bestValue=best.value();seed=0x391b631b26bccbebULL;
        profile=m;meter={};
        double end=elapsed()+dur;
        if(w||broad)campaign(end,w);
        else tide(end,w);
        Route tested=best;tested.measure();
        if(!rescue13::valid(best)||best.cost>budget||tested.cost!=best.cost||
            tested.quality!=best.quality||tested.risk!=best.risk)return 3;
        cerr<<m<<" "<<broad<<" "<<meter.roots<<" "<<meter.states<<" "<<meter.offered
            <<" "<<meter.won<<" "<<meter.depth<<" "<<meter.big<<" "<<meter.regain<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
'''

def add_meter(s):
    s=replace(s,'namespace defect {','''namespace defect {
int profile;
struct Meter{
    long long roots,states,offered,won,depth,big;
    double regain;
} meter;''')
    s=replace(s,'    Pending live[4*maxNodes];','    ++meter.roots;\n    Pending live[4*maxNodes];')
    s=replace(s,'        const Node &node=tree[at];','        ++meter.states;\n        const Node &node=tree[at];')
    s=replace(s,'            live[count++]={e,at};','            ++meter.offered;live[count++]={e,at};')
    s=replace(s,'            return tree[tail].depth+1;', '''            int d=tree[tail].depth+1;
            ++meter.won;meter.depth+=d;meter.big+=d>=6;
            meter.regain+=(cur.value()-initial)/edgeScale;
            return d;''')
    return s

def inject(s):
    # All variants pull exactly the same moves, modulated by trajectory.
    s=replace(s,'    Move finish;','''    Move finish;
    int rule=profile;
    double lag=0;
    if(rule==3)lag=.072;
    if(rule==4)lag=-.045;
    if(rule==7)lag=.12;
    if(rule==1||rule==2||rule==3||rule==7||rule==8)limit=min(maxNodes,limit*2);
    if(rule==5)limit=max(3,limit/2);
    if(rule==6)limit=max(3,limit/2),lag=-.045;
    if(rule==2||rule==8)discount=1.;''')
    s=replace(s,'        if(finish.rank>1e-6 || at+1==limit) break;',
        '''        if(finish.rank>(rule==8?.22:rule==9?.5:rule==10?.12:1e-6) || at+1==limit) break;''')
    s=replace(s,'            if(e.rank<max(cutoff,finish.rank)-0.35) break;', '''            if(e.rank<max(cutoff,finish.rank)-0.35)break;
            if(rule==11||rule==13){
                bool duplicate=false;
                for(auto &m:take.branch){
                    if(&m==&e)break;
                    if(e.h==m.h&&e.p==m.p&&e.q==m.q&&e.r==m.r)duplicate=true;
                }
                if(duplicate)continue;
            }
            if(rule==12||rule==13){
                bool related=false;
                for(auto &m:take.branch){
                    if(&m==&e)break;
                    related|=((e.p==m.p)+(e.q==m.q)+(e.r==m.r))>=2;
                }
                if(related)continue;
            }''')
    s=replace(s,'        for(int j=1;j<count;++j) if(live[j].m.rank>live[f].m.rank) f=j;',
        '''        auto score=[&](Pending &p){return p.m.rank+lag*tree[p.from].depth;};
        for(int j=1;j<count;++j) if(score(live[j])>score(live[f])) f=j;''')
    return s

if __name__=='__main__':
    s=test(inject(add_meter(prefix())))
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(s)
