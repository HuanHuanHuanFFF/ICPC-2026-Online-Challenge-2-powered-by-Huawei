"""Learn a local repair value in the seam graph during search.

The target concerns the defective arc (not the added edge as in VSR-LKH).
No offline model or data are used. Regret is the prior for an unseen state.
"""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import auto,raw,replace

def inject(s):
    s=replace(s,'double unitCost;', '''double unitCost;
int method;
float baseline[N][N];
long long examples,returned,hotCounts;
double changeSum;
''')
    s=replace(s,'tab[x][y].credit=max(0.0f,0.75f*regret+0.25f*min(dual,regret+0.7f));',
        'baseline[x][y]=tab[x][y].credit=max(0.0f,0.75f*regret+0.25f*min(dual,regret+0.7f));')
    s=replace(s,'    int tail=0;\n    Move finish;', '''    int tail=0;
    Move finish;
    struct StatePrice{
        int x,y;
        double base,estimated,actual,initial;
    } observed[maxNodes];
    int seen=0;
''')
    s=replace(s,'        if(take.close.rank>finish.rank) {','''
        if(method){
            int x=cur.a[node.h],y=cur.a[node.h+1];
            double estimate=take.close.rank;
            for(const Move &m:take.branch)if(m.rank>-INF/2){
                double newCredit=(m.rank-m.plain)/discount;
                estimate=max(estimate,m.plain+.89*newCredit);
            }
            observed[seen++]={x,y,prefix,estimate,take.close.rank,tab[x][y].credit};
        }
        if(take.close.rank>finish.rank) {''')
    s=replace(s,'    if(finish.rank>cutoff) {','''
    // Backup only after the last expansion. Pending branch ranks are
    // comparable and the ancestor taboo markers have already been cleared.
    for(int i=seen-1;i>=0;--i){
        auto q=observed[i];
        if(i) {
            auto &par=observed[tree[i].parent];
            par.actual=max(par.actual,q.actual);
        }
        if(!i && method!=5)continue;
        ++examples;
        Arc &a=tab[q.x][q.y];
        double prior=baseline[q.x][q.y];
        double target=q.estimated;
        if(method==2||method==5)target=q.actual;
        if(method==3)target=.5*q.estimated+.5*q.actual;
        target=clamp(target-q.base,0.,prior+1.);
        double rate=method==4?.55:method==6?.11:.25;
        double delta=target-a.credit;
        if(method==7)delta=min(0.,delta);
        double u=a.credit+rate*clamp(delta,-.85,.85);
        if(method==8)u=a.credit+rate*(prior-a.credit);
        double fresh=.89*u+.11*prior;
        changeSum+=abs(fresh-a.credit);returned+=fresh<a.credit;hotCounts+=q.actual>q.base;
        a.credit=max(.0f,float(fresh));
    }
    if(finish.rank>cutoff) {''')
    return s

def driver(v):
    s=(auto/'solvers'/source_name(v)).read_text(encoding='utf8')
    s=inject(s[:s.index('void optimizeRoute() {')])
    return s+r'''
int main(int,char**argv){
    readInput();prepare();softBudget=budget;
    ifstream f(argv[1]);Route start;
    for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);
    globalSearch::priceArcs();
    using namespace defect;
    int mask=atoi(argv[3]);
    double duration=atof(argv[2]);
    for(int m=0;m<18;++m)if(mask>>m&1){
        cur=best=start;bestValue=start.value();seed=0xfacfe7103ad5f875ULL;
        method=m%9;
        examples=returned=hotCounts=0;changeSum=0;
        int w=schedule().bridgeWidth;
        double end=elapsed()+duration;
        if(m<9)campaign(end,w);
        else tide(end,w);
        Route p=best;p.measure();
        assert(rescue13::valid(p)&&p.cost==best.cost&&p.cost<=budget&&
               p.quality==best.quality&&p.risk==best.risk);
        cerr<<m<<" "<<examples<<" "<<returned<<" "<<hotCounts<<" "<<changeSum<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8') as f:f.write(driver('v10'))
