"""Regression for the remainder-identity invariant. Old code stops *before*
the first invalid access. Fresh code is also tried with all hashes zero."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import raw,auto,replace
from probe import score
import subprocess as sp

def case(path):
    early=[2,3,4,5,6,7,8,10,13,14,16,23,24,25,26,27]
    late=[33,38,39,40,41,43,46,49,50,51,52,55,57,58,68,134]
    n=135
    slots=[(i,i)for i in range(n+1)]
    for i,(a,b) in enumerate(zip(early,late)):
        slots[a]=(a,30+i)
        slots[b]=(a,119+i)
    slots[28]=slots[29]=(28,29)
    edges=[*zip(early,early[1:]),*zip(late,late[1:])]
    data=[(n,1,1000000)]+[(10,0,1,1)]*n
    data += [[j/2 if i!=j and j in late else 0 for j in range(1,n+1)]for i in range(1,n+1)]
    data += [[0]*n]*n+[(len(edges),)]+edges+slots[1:]
    path.write_text(''.join(' '.join(map(str,r))+'\n' for r in data))

def instrument(version):
    src=(auto/'solvers'/source_name(version)).read_text(encoding='utf8')
    src=src[:src.index('namespace slot13 {',src.index('namespace pinDP {'))]
    src=replace(src,'namespace pinDP {','int maxdiff=0, collisions=0, bits;\nnamespace pinDP {')
    src=replace(src,'            id[j]=rnd();','            id[j]=bits==64?rnd():rnd()&((1ULL<<bits)-1);')
    src=replace(src,'                auto &r=rem[start];',r'''                auto &r=rem[start];
                for(int c=start+1;c<live&&cur[c].hash==cur[start].hash;++c)
                    if(memcmp(rem[c].a,r.a,sizeof r.a)){++collisions;break;}''')
    src=replace(src,'                    int j=64*k+first(x);diff[num]=j;',r'''                    if(num>=2*H){
                        cerr<<"stopped before write t="<<t<<" index="<<num+1<<" collisions="<<collisions<<"\n";
                        exit(73);
                    }
                    maxdiff=max(maxdiff,num+1);
                    int j=64*k+first(x);diff[num]=j;''')
    src=replace(src,'        for(int i=0;elapsed()<until;++i){','        for(int i=0;i<5;++i){')
    return src+r'''
int main(int,char**argv){
    bits=atoi(argv[1]);
    readInput();prepare();
    Route route;
    for(int i=1;i<=n;++i)route.a[i]=i;
    route.measure();record(route);softBudget=budget;
    globalSearch::priceArcs();chainPath::reverseOrder=true;chainPath::cover();
    assert(rescue13::valid(best));
    pinDP::retry(60);
    assert(rescue13::valid(best)&&best.cost<=budget);
    cerr<<"maxdiff="<<maxdiff<<" collisions="<<collisions<<"\n";
    for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
}
'''

if __name__=='__main__':
    dest=raw/sys.argv[1];dest.mkdir()
    inp=dest/'remainder.in';case(inp)
    for version in ('v19','v21'):
        src=dest/f'{version}.cpp';exe=src.with_suffix('.exe')
        src.write_text(instrument(version),encoding='utf8')
        sp.run(['g++','-std=gnu++23','-O2','-D_GLIBCXX_ASSERTIONS',src,'-o',exe],check=True)
        for b in ([64] if version=='v19' else [64,4,0]):
            with inp.open('rb')as f:p=sp.run([exe,str(b)],stdin=f,capture_output=True,timeout=65)
            print(version,b,p.returncode,p.stderr.decode().strip(),flush=True)
            if version=='v19':
                assert p.returncode==73
                continue
            assert p.returncode==0
            out=dest/f'{version}-{b}.out';out.write_bytes(p.stdout)
            print('scored',score(inp,out))
