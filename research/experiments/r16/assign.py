"""R16 Q2. Measure one-shot reassignment opportunities on frozen, solver-generated end states."""
import sys,csv,ctypes,subprocess as sp,itertools,time
from prepare import a,r,d,source,sha
p=r/'main'
src=source('44.3').read_text(encoding='utf8').replace('int main() {','int parent_main() {')
src=src[:src.index('int parent_main() {')]
src+=(a/'pool.hpp').read_text(encoding='utf8')
src+=r"""
int main(int argc,char** argv){
    input();
    Route q{},s{};
    FILE *f=fopen(argv[1],"r"); assert(f);
    for(int i=1;i<=n;i++)assert(fscanf(f,"%d",&q.a[i])==1);
    fclose(f);
    q.count();
    assert(legal(q)&&q.c<=B);
    for(int limit:{48,96})for(int line=0;line<=1;line++)for(int rep=0;rep<32;rep++){
        double stamp=seconds();
        auto res=Pool::run(q,limit,line,s);
        double elapsed=seconds()-stamp;
        if(res.mobile>=2 && res.valid && res.gain>0){
            for(int i=1;i<=n;i++)assert(in[s.a[i]].empty() || s.pos[s.a[i]]>1);
        }
        printf("%d,%d,%d,%d,%d,%.14g,%.14g,%d,%d,%.14g,%.10g\n",limit,line,rep,res.k,res.mobile,res.span,res.bound,res.moved,int(res.valid),res.loggain,elapsed);
    }
}
"""
assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),12)
(p/'assign.cpp').write_text(src,encoding='utf8',newline='\n')
exe=p/'assign.exe'
sp.run(['g++','-std=gnu++23','-O2',p/'assign.cpp','-o',exe],check=True,timeout=75)
roots=d/'R16DuelPassage'
with (a/'pool.csv').open('w',newline='') as f:
    print('case,cap,line,rep,k,mobile,span,bound,moved,valid,loggain,seconds',file=f)
    for case in sorted((roots/'inputs').glob('*.in')):
        out=roots/('CF2291A-EvoX-Relay55-Astra-V44.3-clock-'+case.stem+'.out')
        raw=sp.check_output([r.parent/'score.exe',case,out],text=True)
        assert 'valid: yes' in raw
        with case.open('rb') as inp:rows=sp.check_output([exe,out],stdin=inp,text=True,timeout=25).splitlines()
        assert len(rows)==128
        for line in rows:print(case.name+','+line,file=f)
with (a/'pool.csv').open() as f:rows=list(csv.DictReader(f))
for cap,line in itertools.product(['48','96'],['0','1']):
    subset=[z for z in rows if z['line']==line and z['cap']==cap]
    print(cap,line,len(subset),'motion',sum(int(z['moved'])>0 for z in subset),'upper>=.001',sum(float(z['bound'])>.001 for z in subset),
          'improved',sum(float(z['loggain'])>1e-10 and int(z['valid']) for z in subset),
          'best',max(float(z['loggain']) for z in subset if int(z['valid'])),'active',sum(int(z['mobile']) for z in subset)/len(subset),flush=True)

