"""Q3 independent single/packet comparison with same-root incumbent search."""
from prepare import a,r,d,source
import subprocess as sp,ctypes,csv,time,sys
p=r/'main'
seed=source('44.3').read_text(encoding='utf8')
core=(a/'open.hpp').read_text(encoding='utf8')
def build():
    src=seed.replace('void solve(double end) {',core+'\nvoid solve(double end) {',1)
    src=src.replace('    market(cur);\n    mult=1;',"""    market(cur);
    // 两端开放，整块扩张。只闭合真实目标有改进的排列。
    Open::decode(cur,min(end,seconds()+.10));
    cur=best;
    mult=1;""")
    assert src.count('Open::decode(')==1
    (p/'OpenPath.cpp').write_text(src,encoding='utf8',newline='\n')
    src=seed[:seed.index('int main() {')]+core+r"""
int main(int argc,char **argv){
    input();
    Route t{};
    FILE *f=fopen(argv[1],"r");assert(f);
    for(int j=1;j<=n;j++)assert(fscanf(f,"%d",t.a+j)==1);
    fclose(f);
    t.count();assert(legal(t) && t.c<=B);
    for(int i=1;i<=n;i++)pinned|=L[i]==H[i] && L[i]!=1 && H[i]!=n;
    int freedom=0;
    for(int i=1;i<=n;i++)freedom+=H[i]-L[i];
    wide=freedom>.43*n*n;
    pathPricing(true);pathPricing(false);
    cheap=t;cur=t;keep(t);mult=1;
    double start=seconds();
    int mode=atoi(argv[2]);
    if(!mode)solve(start+.10);
    else{
        market(cur);
        Open::decode(t,start+.10,mode);
    }
    fprintf(stderr,"%.7f\n",seconds()-start);
    assert(legal(best));
    for(int i=1;i<=n;i++)printf("%d%c",best.a[i],i==n?'\n':' ');
}
"""
    (p/'opentrial.cpp').write_text(src,encoding='utf8',newline='\n')
def run():
    assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),12)
    exe=p/'opentrial.exe'
    sp.run(['g++','-O2','-std=gnu++23',p/'opentrial.cpp','-o',exe],check=True,timeout=100)
    base=d/'R16DuelPassage'
    asc=p/'ascending.out'
    asc.write_text(' '.join(map(str,range(1,501)))+'\n')
    def points(case,file):
        text=sp.check_output([r.parent/'score.exe',case,file],text=True)
        assert 'valid: yes' in text
        return float(text.split()[-1])
    with (a/'open-trial.csv').open('w',newline='') as f:
        w=csv.writer(f,lineterminator='\n')
        w.writerow(['case','base','mode','seconds','score','gain','moved','span'])
        for k,case in enumerate([p/'trap1.in',p/'trap2.in']+sorted((base/'inputs').glob('*.in'))):
            root=asc if k<2 else base/('CF2291A-EvoX-Relay55-Astra-V44.3-clock-'+case.stem+'.out')
            ref=points(case,root)
            res=[]
            for m in [0,1,3]:
                trial=sp.run([exe,root,str(m)],input=case.read_bytes(),capture_output=True,timeout=12,check=True)
                out=p/f'{case.stem}-open{m}.out'
                out.write_bytes(trial.stdout)
                value=points(case,out)
                idx=[i for i,(x,y) in enumerate(zip(out.read_bytes().split(),root.read_bytes().split())) if x!=y]
                w.writerow([case.name,ref,m,float(trial.stderr),value,value-ref,len(idx),idx[-1]-idx[0]+1 if idx else 0])
                res.append(round(value-ref,6))
            print(case.name,res,flush=True)
if __name__=='__main__':build();run()
