"""Does a cost-only sparse outstanding prefix break the hard-budget barrier?
Uses the same timed search from scratch. Only observes the pre-score phase."""
from assemble import replace,auto,raw
import csv,sys,subprocess as sp

def make():
    s=(auto/'solvers'/'CF2291A-Fusion-Slots-Astra-V21.cpp').read_text(encoding='utf8')
    a=s.index('namespace pinDP {')
    b=s.index('namespace slot13 {',a)
    core=s[a:b]
    core=replace(core,'namespace pinDP {','int strategy=0;\nnamespace pinDP {')
    core=replace(core,'double den=max(1.,::best.quality*.001);mult=den/budget;',
                 'mult=1./max(1.,double(budget)*costScale);')
    i=core.index('        auto cost=[&]')
    j=core.index('        for(int i=0;i<=n;++i) for(int j=1;',i)
    core=core[:i]+'''        auto cost=[](int,int){return 0.f;};
        fill_n(base,n+1,0.f);
'''+core[j:]
    core=replace(core,'Route candidate=::best;','Route candidate=::cheapest;')
    core=replace(core,'seed=::best.a.data();','seed=::cheapest.a.data();')
    core=replace(core,'        for(int i=0;elapsed()<until;++i){',
                 '        for(int i=0;::best.cost>budget&&elapsed()<until;++i){')
    core=replace(core,'            pass(bias,lag);',r'''            float scale=strategy==1?0.f:strategy==2?.25f:strategy==3?1.f:.05f;
            if(strategy==4)width=min(8000,160*(1+i/4));
            pass(bias*scale,lag*scale);''')
    core=replace(core,'key+=.75f*future[t][j];','if(strategy!=1)key+=.75f*future[t][j];')
    s=s[:a]+core+s[b:]
    s=replace(s,'        if (best.cost > budget) rescue13::run(run, timeLimit);',r'''        if (best.cost > budget) rescue13::run(run, timeLimit);
        if(strategy&&best.cost>budget&&elapsed()<timeLimit)
            pinDP::retry(min(timeLimit,elapsed()+.44));''')
    s=replace(s,'    optimizeRoute();','    return;')
    s=replace(s,'int main() {\n    readInput();','int main(int,char **argv) {\n    strategy=atoi(argv[1]);readInput();')
    s=replace(s,'    const auto &ans = best.cost <= budget ?',r'''    assert(rescue13::valid(cheapest));
    cerr<<elapsed()<<" "<<cheapest.cost-budget<<"\n";
    const auto &ans = best.cost <= budget ?''')
    return s

if __name__=='__main__':
    d=raw/sys.argv[1];d.mkdir()
    src=d/'test.cpp';exe=d/'test.exe'
    src.write_text(make(),encoding='utf8')
    sp.run(['g++','-std=gnu++23','-O2','-D_GLIBCXX_ASSERTIONS',src,'-o',exe],check=True)
    with (d/'costs.csv').open('w',newline='')as f:
        w=csv.writer(f);w.writerow(['case','strategy','elapsed','over'])
        for i,key in enumerate(sys.argv[2:]):
            inp=raw.parent/'rescue13'/('tight-bench0-'+key+'.in')
            for m in range(5)[::1 if i%2==0 else -1]:
                out=d/f'{key}-{m}.out'
                with inp.open('rb')as reader,out.open('wb')as writer:
                    run=sp.run([exe,str(m)],stdin=reader,stdout=writer,stderr=sp.PIPE,timeout=6)
                if run.returncode:raise ValueError(run.stderr)
                t,over=run.stderr.decode().split()
                chk=sp.run([raw.parent/'score.exe',inp,out],capture_output=True,timeout=12)
                assert chk.returncode==int(int(over)>0)
                assert (b'valid: yes' in chk.stdout)==(int(over)<=0)
                w.writerow([key,m,t,over]);f.flush()
                print(key,m,t,over,flush=True)
