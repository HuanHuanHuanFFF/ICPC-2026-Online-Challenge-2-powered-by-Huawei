"""Diagnostic only. Give the V17 orbit the dual information for free;
if it fails here, there is no reason to pay the preprocessing cost in a duel."""
from assemble import replace,auto,raw
from probe import work,score
import csv,sys,subprocess as sp

def code(pay=False):
    src=(auto/'solvers'/'CF2291A-Fusion-Slots-Astra-V21.cpp').read_text(encoding='utf8')
    src=src[:src.index('void optimizeRoute() {')]
    src=replace(src,'namespace defect {\nstruct Arc {',r'''namespace adjacent {
extern double toll[N][N];
int rule;
}
namespace defect {
struct Arc {''')
    src=replace(src,'        e.credit=max(0.,row[x]+col[y]-e.value);',r'''        e.credit=max(0.,row[x]+col[y]-e.value);
        if(adjacent::rule)e.credit+=min(1.,adjacent::toll[x][y])*(adjacent::rule==1?.5:1.5);''')
    test=(work/'crossdual.cpp').read_text(encoding='utf8')
    test=test[test.index('namespace adjacent {'):test.index('int main(')]
    program=src+test+r'''
int main(int,char**argv){
    readInput();prepare();Route initial;
    ifstream f(argv[1]);for(int i=1;i<=n;++i)f>>initial.a[i];
    assert(f);initial.measure();record(initial);softBudget=budget;
    assert(rescue13::valid(initial)&&initial.cost<=budget);
    globalSearch::priceArcs();
    adjacent::run(24,.18);
    chainPath::reverseOrder=true;chainPath::cover();
    int width=defect::schedule().bridgeWidth;
    defect::lens::style=globalSearch::numArcs>.859*n*(n-1)&&chainPath::chains.size()>.55*n&&!width;
    for(int k=0;k<3;++k){
        int mode=adjacent::rule=(k+atoi(argv[2]))%3;
        best=cur=cheapest=initial;bestValue=best.value();
        seed=0x76b2cd87c7c3a191ULL;refresh(1,n);
        defect::orbit(elapsed()+.61,width);
        Route verify=best;verify.measure();
        assert(rescue13::valid(best)&&best.cost<=budget&&best.value()>=initial.value());
        assert(verify.cost==best.cost&&verify.quality==best.quality&&verify.risk==best.risk);
        ofstream out(string(argv[3])+"-"+to_string(mode)+".out");
        for(int j=1;j<=n;++j)out<<best.a[j]<<(j==n?'\n':' ');
    }
}
'''
    if pay:
        program=replace(program,'    adjacent::run(24,.18);','')
        program=replace(program,'        defect::orbit(elapsed()+.61,width);',r'''        double end=elapsed()+.61;
        if(mode){
            memset(adjacent::toll,0,sizeof adjacent::toll);
            adjacent::run(mode==1?7:24,.18);
            adjacent::rule=2;
        }
        cout<<"spend "<<mode<<" "<<elapsed()-(end-.61)<<"\n";
        defect::orbit(end,width);''')
    return program
if __name__=='__main__':
    dest=raw/sys.argv[1];dest.mkdir()
    src=dest/'test.cpp';exe=dest/'test.exe'
    src.write_text(code('--charge' in sys.argv),encoding='utf8')
    sp.run(['g++','-std=gnu++23','-O2',src,'-o',exe],check=True)
    total=[0.]*3
    with (dest/'results.csv').open('x',newline='')as f:
        w=csv.writer(f);w.writerow('case base original mild high'.split())
        for i,p in enumerate(sorted((raw/'seedEdge17').glob('*.1.out'))):
            key=p.name.split('.')[0]
            inp=raw/'ridgeDev'/(key+'.in')
            with inp.open('rb')as g,(dest/(key+'.log')).open('wb')as log:
                sp.run([exe,p,str(i),dest/key],stdin=g,stdout=log,timeout=15,check=True)
            start=score(inp,p)
            x=[score(inp,dest/f'{key}-{k}.out')-start for k in range(3)]
            w.writerow([key,start,*x]);f.flush()
            total=[a+b for a,b in zip(x,total)]
            print(key,*[round(v,6)for v in x],flush=True)
    print('total',total)
