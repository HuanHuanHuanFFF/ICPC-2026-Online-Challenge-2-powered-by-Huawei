from assemble import auto,raw,header,replace
import sys

def q():
    s=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V10.cpp').read_text(encoding='utf8')
    s=replace(s,'bool reachPorts;',header('core13/spokes.hpp')+'''
int policyMode;
long long called,inspected;
bool reachPorts;''')
    a=s.index('        neighbors(node.h,extent,take);')
    b=s.index('        if(width) others',a)
    s=s[:a]+'''        ++inspected;
        int q=policyMode;
        if(q>=4&&extent<0)extent=7;
        neighbors(node.h,extent,take);
        if(q==0)arcpair(node.h,8,-extent,take);
        else if(q>=2 && (q!=2||at==0) && (q!=6||radius<0)){
            ++called;
            int degree=q==2?5:q==3?1:q==4?2:q==5?4:6;
            spokes<false>(node.h,degree,extent,take);
            spokes<true>(node.h,degree,extent,take);
        }
'''+s[b:]
    s=s[:s.index('void optimizeRoute() {')]+r'''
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
    for(int m=0;m<7;++m)if(mask>>m&1){
        cur=best=start;bestValue=start.value();seed=0xfacfe7103ad5f875ULL;
        policyMode=m;
        called=inspected=0;
        campaign(elapsed()+dur,0);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.quality!=best.quality||q.cost!=best.cost||q.risk!=best.risk)return 3;
        cerr<<m<<" "<<called<<" "<<inspected<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
'''
    return s
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8') as f:f.write(q())
