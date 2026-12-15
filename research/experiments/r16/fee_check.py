"""Measure best feasible or low-cost states lost by an interrupted Fee::improve pass."""
from prepare import source,a,r
import subprocess as sp,ctypes,csv
assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),12)
p=r/'main'
s=source(114).read_text(encoding='utf8')
old='if(!(j&7) && seconds()>=end)return;'
assert s.count(old)==1
changed=s.replace(old,'if(!(j&7) && seconds()>=end)break;')
(p/'Recover.cpp').write_text(changed,encoding='utf8',newline='\n')
src='#include <cassert>\n'+s[:s.rindex('int run() {')]
src+=r"""
void probe(){
    input();Mosaic::init();construct(false,1);
    pathPricing(true);pathPricing(false);
    for(int i=0;i<8;i++)for(int r=0;r<2;r++)construct(r,i);
    if(record>=0 || cheap.c==LLONG_MAX)return;
    Fee::t=cheap;
    for(int pass=0;pass<4 && record<0;pass++){
        ll last=cheap.c;
        for(int j=1;j<=n;j++){
            if(!(j&7)){
                Route t=Fee::t;t.count();
                assert(t.c==Fee::t.c && legal(t));
                if(t.c<cheap.c)printf("%d,%d,%lld,%lld,%lld\n",pass,j,cheap.c,t.c,B);
            }
            if(pass&1)Fee::path<-1>(j);else Fee::path<1>(n+1-j);
        }
        Fee::t.count();
        assert(legal(Fee::t));keep(Fee::t);
        if((pass&1)&&last==Fee::t.c)break;
    }
}
}
int main(){routing::probe();}
"""
file=p/'feeprobe.cpp'
file.write_text(src,encoding='utf8',newline='\n')
exe=p/'feeprobe.exe'
sp.run(['g++','-O2','-std=gnu++23',file,'-o',exe],check=True,timeout=90)
with (a/'feecheck.csv').open('w',newline='') as output:
    output.write('case,pass,j,previous,interrupted,budget\n')
    for f in sorted((r.parent/'rescue13').glob('*.in')):
        rec=sp.run([exe],input=f.read_bytes(),capture_output=True,timeout=20)
        assert not rec.returncode,(f,rec.stderr[:200])
        for line in rec.stdout.decode().splitlines():
            output.write(f'{f.name},{line}\n')
with (a/'feecheck.csv').open() as inp: rows=list(csv.DictReader(inp))
print('paths',len(rows),'distinct',len(set(x['case'] for x in rows)),'legal lost',sum(int(x['interrupted'])<=int(x['budget']) for x in rows))

