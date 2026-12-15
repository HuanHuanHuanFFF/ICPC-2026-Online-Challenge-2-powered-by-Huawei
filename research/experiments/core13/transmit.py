from assemble import raw,auto,replace,header
import sys

def generate():
    s=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V10.cpp').read_text(encoding='utf8')
    s=s[:s.index('void optimizeRoute() {')]
    s=replace(s,'struct Lease {',header('core13/transmit.hpp')+'struct Lease {')
    s=replace(s,'        for(int j=0;j<=n;++j)old[j].set(0);','''        for(int j=0;j<=n;++j)old[j].set(0);
        if(mergePolicy && elapsed()<until){
            double t=elapsed();
            transmit(cur);seconds+=elapsed()-t;
            if(mergePolicy==2 && best.value()>cur.value()){
                cur=best;refresh(1,n);
            }
        }''')
    s=replace(s,'        for(int j=l;j<=r;++j)old[j].set(0);','''        for(int j=l;j<=r;++j)old[j].set(0);
        if(mergePolicy){
            double t0=elapsed();
            transmit(cur);seconds+=elapsed()-t0;
        }''')
    s=replace(s,'                peak=max(peak,num);','''                peak=max(peak,num);
                if(mergePolicy==3 && num && t>.42){
                    double t0=elapsed();transmit(cur);seconds+=elapsed()-t0;
                }''')
    return s+r'''
int main(int,char**argv){
    readInput();prepare();
    Route start;
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();
    double dur=atof(argv[2]);
    int mask=atoi(argv[3]);
    using namespace defect;
    int w=schedule().bridgeWidth;
    for(int m=0;m<8;++m)if(mask>>m&1){
        cur=best=start;bestValue=start.value();seed=0xfacfe7103ad5f875ULL;
        visits=defect::swappable=mixed=feasible=records=0;seconds=extra=0;
        mergePolicy=m&3;
        double end=elapsed()+dur;
        if(m<4)tide(end,w);
        else surge(end,w);
        if(!rescue13::valid(best)||best.cost>budget)return 3;
        cerr<<m<<" "<<visits<<" "<<defect::swappable<<" "<<mixed<<" "<<feasible
            <<" "<<records<<" "<<seconds<<" "<<extra/edgeScale<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8') as f:f.write(generate())
