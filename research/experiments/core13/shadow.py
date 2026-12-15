"""Q9: rollout order vs extra arm work. Measures Hselect and its positive part."""
from assemble import replace,raw,header
from pathprobe import prefix
import sys

def make():
    s=prefix('v14')
    s=replace(s,'static Node tree[maxNodes];','''static Node tree[maxNodes];
int modeNow();
void advise(Move *b,int at,double d,double &ref);
void stepsNow(int at);''')
    s=replace(s,'    Move finish;','''    Move finish;
    double shadowBase=-INF;''')
    s=replace(s,'        const Node &node=tree[at];','''        stepsNow(at);
        const Node &node=tree[at];''')
    s=replace(s,'        for(const Move &e:take.branch) {','''        if(modeNow()&&take.branch[0].rank> -1e20&&(modeNow()<5||!at))
            advise(take.branch,at,discount,shadowBase);
        for(const Move &e:take.branch) {''')
    return s+header('core13/shadow.hpp')+r'''
namespace defect{
int modeNow(){return shMode;}
void advise(Move *b,int at,double d,double &ref){evaluate(b,at,d,ref);}
void stepsNow(int at){sc.trees+=at==0;++sc.states;}
}
int main(int,char**argv){
    readInput();prepare();
    Route start;ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();chainPath::reverseOrder=true;chainPath::cover();
    using namespace defect;
    int width=schedule().bridgeWidth;
    lens::style=globalSearch::numArcs>.859*n*(n-1)&&chainPath::chains.size()>.55*n&&!width;
    double dur=atof(argv[2]);int mask=atoi(argv[3]);
    for(shMode=0;shMode<8;++shMode)if(mask>>shMode&1){
        cur=best=start;bestValue=start.value();seed=0xfdb37a4052a2cd5eULL;sc={};
        twin::temperature=0;twin::price();pos[0]=0;
        campaign(elapsed()+dur,width);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.cost>budget||q.quality!=best.quality||
            q.risk!=best.risk||q.cost!=best.cost)return 3;
        cerr<<shMode<<" "<<sc.trees<<" "<<sc.states<<" "<<sc.sets<<" "<<sc.tested
            <<" "<<sc.responded<<" "<<sc.recorded<<" "<<sc.flips<<" "<<sc.useful
            <<" "<<sc.survives<<" "<<sc.advantage<<" "<<sc.available<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(make())
