"""Score pairs of paid arcs by novelty and previous successful closures.
No value from a pair is used by the true gain, closing test, or incumbent.
"""
from assemble import raw,replace
from pathprobe import prefix
import sys

def make():
    s=prefix('v14')
    s=replace(s,'    float value, credit;','    float value, credit, bias;')
    s=replace(s,'double unitCost;',r'''
struct Experience{float feedback=0;int nvisits=0;};
Experience expTable[N][N];
int flavor;
long long touches,praised,plays,learned;
double unitCost;
inline void learn(int x,int y,double result){
    if(!flavor)return;
    auto &l=expTable[x][y];
    ++touches;
    if(l.nvisits)++learned;
    if(result>0)++praised;
    if(++l.nvisits>128){
        l.feedback*=.5;
        l.nvisits=64;
    }
    if(result>0)l.feedback+=float(.5+min(.8,result));
    float term=flavor==2?.09f:flavor==3?.26f:flavor==4?0.f:.16f;
    float prize=flavor==1||flavor==5?0.f:flavor==6?.09f:.28f;
    float explore=term*(1/sqrt(float(l.nvisits+1))-1);
    float profit=prize*l.feedback/(l.nvisits+2.f);
    tab[x][y].bias=explore+profit;
}
void touch(int p,int q,int r,const Route &s,double outcome){
    const auto &a=s.a;
    learn(a[p],a[q+1],outcome);
    learn(a[q],a[r+1],outcome);
    learn(a[r],a[p+1],outcome);
}''')
    s=replace(s,'''        double priority=gain+discount*credit+temperature*globalSearch::gumbel[rnd(16384)];
        if(filter''',r'''        double priority=gain+discount*credit+temperature*globalSearch::gumbel[rnd(16384)];
        if(flavor){
            float debt=credit==left.credit?left.bias:credit==mid.credit?mid.bias:right.bias;
            priority+=(flavor==5||flavor==7)?debt:left.bias+mid.bias+right.bias-debt;
        }
        if(filter''')
    s=replace(s,'    int count=0,l=n+1,r=0;\n    double initial=cur.value()',r'''    int count=0,l=n+1,r=0;
    ++plays;
    double reward[maxNodes];
    int done=0;
    double initial=cur.value()''')
    s=replace(s,'        if(take.close.rank>finish.rank) {',r'''        reward[at]=take.close.rank;
        done=at+1;
        if(take.close.rank>finish.rank) {''')
    s=replace(s,'    if(finish.rank>cutoff) {',r'''    if(flavor){
        for(int j=done-1;j>0;--j){
            auto &entry=tree[j];auto &e=entry.edit;
            int u=entry.parent;
            reward[u]=max(reward[u],reward[j]);
            double outcome=flavor>=8?reward[j]-tree[u].edit.plain:reward[j];
            if(!e.gap)touch(e.p,e.q,e.r,tree[u].s,outcome);
        }
        if(finish.rank>cutoff&&!finish.gap&&flavor!=8)
            touch(finish.p,finish.q,finish.r,tree[tail].s,finish.rank);
    }
    if(finish.rank>cutoff) {''')
    s=replace(s,'max(0.f,float(backup[x].credit+force))};',
              'max(0.f,float(backup[x].credit+force)),tab[x][old[x]].bias};')
    s=replace(s,'for(int x=0;x<=n;++x)tab[x][old[x]]=backup[x];',r'''
        for(int x=0;x<=n;++x){
            backup[x].bias=tab[x][old[x]].bias;
            tab[x][old[x]]=backup[x];
        }''')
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
    for(int m=0;m<10;++m)if(mask>>m&1){
        cur=best=start;bestValue=start.value();seed=0x17f754e629ec0571ULL;
        touches=praised=learned=plays=0;flavor=m;
        for(int i=0;i<=n;++i)for(int j=0;j<=n;++j){tab[i][j].bias=0;expTable[i][j]={};}
        orbit(elapsed()+dur,width);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.cost>budget||q.cost!=best.cost||q.quality!=best.quality||q.risk!=best.risk)return 3;
        cerr<<m<<" "<<plays<<" "<<touches<<" "<<learned<<" "<<praised<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(make())
