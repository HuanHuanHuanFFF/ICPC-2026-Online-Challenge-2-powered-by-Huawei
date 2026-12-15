"""Fork local search from a common, complete incumbent with the same RNG seed."""
from relaybuild import relay
from assemble import raw,auto,header
import sys

base=relay()
part=base[base.index('namespace defect {'):base.index('} // namespace defect')+len('} // namespace defect')]
src=(auto/'solvers'/'CF2291A-Direct-Budget-Astra-V7.cpp').read_text(encoding='utf-8')
src='#define DEFECT_PROBE\n#define FAN_CHECK\n'+src[:src.index('void optimizeRoute()')]+part+'\n'+header('core13/worm.hpp')+r'''
int main(int argc,char **argv) {
    readInput();
    prepare();
    Route start;
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();
    record(start);
    globalSearch::priceArcs();
    softBudget=budget;
    for(int i=0;i<32768;++i)twin::jit[i]=float(-log(-log((i+.5)/32768.)));
    double dur=atof(argv[2]);
    int mask=atoi(argv[3]);
    for(int m=0;m<10;++m)if(mask>>m&1) {
        best=cur=start;bestValue=best.value();seed=0xfacfe7103ad5f875ULL;
        defect::tries=defect::hits=defect::deep=defect::depthSum=0;
        double until=elapsed()+dur;
        if(m==0)defect::run(until,.43,.035,16,0);
        if(m==1)defect::run(until,.18,.012,16,0);
        if(m==2)defect::run(until,.075,.004,16,0);
        if(m==3)defect::run(until,.18,.012,16,3);
        if(m==4)defect::run(until,.18,.012,2,0);
        if(m==5)worm::run(until,.18,10);
        if(m==6)worm::run(until,.075,10);
        if(m==7){ circuits::search(until-.45*dur);relink::search(until); }
        if(m==8)defect::run(until,.30,.022,6,0);
        if(m==9)defect::run(until,.30,.022,1,0);
        if(!rescue13::valid(best))return 3;
        Route x=best;
        x.measure();
        if(x.cost!=best.cost||x.quality!=best.quality||x.risk!=best.risk)return 4;
        int from[N]{},changed=0;
        for(int i=1;i<=n;++i)from[start.a[i]]=start.a[i-1];
        for(int i=1;i<=n;++i)changed+=from[x.a[i]]!=x.a[i-1];
        cerr<<m<<" "<<defect::tries<<" "<<defect::hits<<" "<<defect::deep<<" "<<defect::depthSum
            <<" "<<changed<<" "<<(bestValue-start.value())<<" "<<(start.cost-best.cost)/double(budget)
            <<" "<<(start.risk-best.risk)*.000002<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
    return 0;
}
'''
if __name__=='__main__':
    name=sys.argv[1]
    with (raw/(name+'.cpp')).open('x',encoding='utf-8') as f:f.write(src)
