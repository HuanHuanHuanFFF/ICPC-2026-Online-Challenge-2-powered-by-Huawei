"""Isolate a 43-job legal anchored trap proposed by the independent review.
Compare same-start tails, not whole programs, and enumerate the tiny orbits."""
from assemble import auto,raw
from probe import score
import itertools,sys,subprocess as sp

def instance(p):
    n=43
    gain=[[0]*(n+1)for i in range(n+1)]
    gain[1][8]=gain[32][39]=18
    for j in (14,20,26):gain[j-1][j]=gain[j][j+1]=40
    for j,x,l,r in [(14,20,39,49),(20,26,44,44),(26,14,49,39)]:
        gain[j-1][x]=l;gain[x][j+1]=r
    slots=[(i,i)for i in range(n+1)]
    parts=[(2,8),(14,20,26),(33,39)]
    for group in parts:
        for x in group:slots[x]=min(group),max(group)
    length=[4 if x in (8,39) else int(x==26)for x in range(n+1)]
    data=[(n,5,414)]+[(0,z,1,1)for z in length[1:]]+[x[1:]for x in gain[1:]]+[[0]*n]*n+[(0,)]+slots[1:]
    p.write_text(''.join(' '.join(map(str,row))+'\n' for row in data))
    items=[]
    for order in itertools.product(*(itertools.permutations(g)for g in parts)):
        r=list(range(1,n+1))
        for group,nodes in zip(parts,order):
            for j,x in zip(group,nodes):r[j-1]=x
        c=n*5+sum((n-i)*length[x]for i,x in enumerate(r))
        g=sum(gain[x][y]for x,y in zip(r,r[1:]))
        items.append((c,g,r))
    ok=[v for v in items if v[0]<=414]
    print('legal',len(ok),'of',len(items))
    for i,(_,_,r) in enumerate(ok):
        out=p.with_name(f'opt{i}.out');out.write_text(' '.join(map(str,r))+'\n')
        print(ok[i][:2],score(p,out))

def code():
    s=(auto/'solvers'/'CF2291A-Fusion-Slots-Astra-V21.cpp').read_text(encoding='utf8')
    return s[:s.index('void optimizeRoute() {')]+r'''
int main(int,char**argv){
    readInput();prepare();
    Route r;
    for(int i=1;i<=n;++i)r.a[i]=i;
    r.measure();record(r);softBudget=budget;
    globalSearch::priceArcs();chainPath::reverseOrder=true;chainPath::cover();
    auto start=elapsed();
    int mode=atoi(argv[1]);
    if(mode==0)slot13::tail(start+.25);
    if(mode==1)relink::search(start+.25);
    if(mode==2){
        auto f=new pinDP::Portals;
        f->seed=best.a.data();f->until=start+.25;f->width=512;
        for(int u:{1,-1}){
            f->step=u;
            f->pass(24.f,9.f);
        }
        delete f;
    }
    assert(rescue13::valid(best)&&best.cost<=budget);
    cerr<<mode<<" "<<slot13::probe(r).sparse()<<" "<<best.cost<<" "<<best.quality<<"\n";
    for(int j=1;j<=n;++j)cout<<best.a[j]<<(j==n?'\n':' ');
}
'''

if __name__=='__main__':
    d=raw/sys.argv[1];d.mkdir()
    inp=d/'decoy.in';instance(inp)
    src=d/'probe.cpp';exe=d/'probe.exe'
    src.write_text(code(),encoding='utf8')
    sp.run(['g++','-std=gnu++23','-O2',src,'-o',exe],check=True)
    for mode in (0,1,2):
        out=d/f'branch{mode}.out'
        with inp.open('rb')as f,out.open('wb')as g:
            p=sp.run([exe,str(mode)],stdin=f,stdout=g,stderr=sp.PIPE,check=True,timeout=5)
        print(p.stderr.decode().strip(),score(inp,out))
