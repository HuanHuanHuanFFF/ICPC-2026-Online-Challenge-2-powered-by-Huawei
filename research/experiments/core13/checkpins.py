"""Check F's compact specialization against the explicit full object,
on a fixed number of forward/backward passes, from the same permutation."""
from assemble import raw,replace
from pathprobe import prefix
from portalbuild import layer
from pinshare import slim
import subprocess as sp,sys,csv,json
from probe import score

def code():
    ref=replace(layer(),'for(int i=0;Clock::now()<until;++i)','for(int i=0;i<bound;++i)')
    obj=replace(slim(),'for(int i=0;elapsed()<until;++i)','for(int i=0;i<bound;++i)')
    return prefix('v17')+'\nint bound;\n'+ref+obj+r'''
int main(int,char **argv){
    readInput();prepare();Route a;
    ifstream f(argv[1]);for(int i=1;i<=n;++i)f>>a.a[i];
    if(!f)return 2;
    a.measure();record(a);softBudget=budget;
    globalSearch::priceArcs();chainPath::reverseOrder=true;chainPath::cover();
    for(bound=1;bound<=2;++bound){
        best=cheapest=a;bestValue=a.value();
        blankf13::retry(90);
        Route answer=best;
        best=cheapest=a;bestValue=a.value();
        pinDP::retry(90);
        if(answer.a!=best.a||answer.cost!=best.cost||answer.risk!=best.risk||
           answer.quality!=best.quality||best.cost>budget||!rescue13::valid(best))return 3;
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    d=raw/sys.argv[1];d.mkdir()
    src=d/'verify.cpp';exe=d/'verify.exe'
    text=code()
    active='--anchors' in sys.argv
    if active:
        text=replace(text,'for(bound=1;bound<=2;++bound)','for(bound=3;bound<=5;bound+=2)')
    src.write_text(text,encoding='utf8')
    sp.run(['g++','-std=gnu++23','-O2','-D_GLIBCXX_ASSERTIONS','-ftrapv',src,'-o',exe],check=True)
    items=[]
    if active:
        log=raw/'pinProbeF'
        for i,name in enumerate(json.loads((log/'run.json').read_text())['cases']):
            inp=next(b/name for b in (raw/'pinBufferDev',raw.parent,raw/'pin123') if (b/name).exists())
            items.append((log/f'{i}-0.base.out',inp))
    else:
        for loc,pat,inp in [('seedEdge17','*.0.out',raw/'ridgeDev'),('scope9','*.0.2.out',raw.parent)]:
            for r in sorted((raw/loc).glob(pat)):items.append((r,inp/(r.name.split('.')[0]+'.in')))
    with (d/'runs.csv').open('x',newline='')as f:
        w=csv.writer(f)
        wins=0
        for r,inp in items:
            with inp.open('rb')as g:c=sp.run([exe,r],stdin=g,capture_output=True,timeout=60)
            if c.returncode:raise ValueError((r.name,c.returncode,c.stderr[:250]))
            v0=score(inp,r)
            for j,line in enumerate(c.stdout.splitlines()):
                path=d/f'{inp.stem}-{j}.out'
                path.write_bytes(line+b'\n')
                delta=score(inp,path)-v0
                assert delta>=-1.e-8
                wins+=delta>1.e-8
                w.writerow([inp.stem,3+2*j if active else j+1,delta])
            f.flush()
    print(len(items),'two depths',wins,'strict gains')
