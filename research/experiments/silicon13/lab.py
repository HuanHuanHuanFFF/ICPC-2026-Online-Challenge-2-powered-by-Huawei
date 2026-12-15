"""Fixed-work experiments plus timed comparisons scored by the contest scorer."""
from pathlib import Path
import sys
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
import os, subprocess as sp, csv, random, hashlib, time, concurrent.futures as cf
from statistics import median, geometric_mean
here=Path(__file__).resolve().parent
auto=here.parents[1]
root=auto.parent/'build'/'cf2291'
d=root/'silicon13'
tool=d/'tool'
d.mkdir(exist_ok=True)
os.environ.update(TMP=str(d),TEMP=str(d),TMPDIR=str(d))
sys.path.insert(0,str(here.parent/'core13'))
from pack import packed,shorten
from collections import defaultdict
def base():
    s=(auto/'solvers'/'CF2291A-Fusion-Slots-Astra-V21.cpp').read_text(encoding='utf8')
    assert hashlib.sha256(s.encode()).hexdigest()=='f3fcf294dafd8429bc2b599c6af242ee62c443797e1816e19ba1d17bcb0a16d9'
    return one(s,'int j=64*k+first(x);diff[num]=j;', 'if(num>=2*H)return 0;\n                    int j=64*k+first(x);diff[num]=j;')
def one(s,a,b):
    assert s.count(a)==1,(a,s.count(a))
    return s.replace(a,b)
def build(src,name,cc='14',flags=(),asm=False):
    assert cc in ('14','13','local')
    path=tool/('wl' if cc=='13' else '.')/'mingw64'/'bin' if cc!='local' else None
    env=os.environ.copy()
    if path:env['PATH']=str(path)+os.pathsep+env['PATH']
    cmd=[str(path/'g++.exe') if path else 'g++','-Wall','-Wextra','-Wconversion','-static','-DONLINE_JUDGE','-Wl,--stack=268435456','-O2','-std=c++23' if cc=='14' else '-std=c++20',*flags,'-x','c++','-']
    if cc=='14':cmd+=['-lstdc++exp']
    if asm:cmd+=['-S','-o','-']
    else:cmd+=['-o',str(d/(name+'.exe'))]
    with (d/(name+'.warnings')).open('wb') as f:
        r=sp.run(cmd,input=src.encode() if type(src)==str else src,env=env,stderr=f,stdout=sp.PIPE,timeout=125)
    if r.returncode:
        print(name,r.returncode,(d/(name+'.warnings')).read_text(errors='replace')[-1400:],flush=True)
        raise Exception(name)
    return r.stdout
def pack(src,name,cc):
    import re
    shipping=re.sub(r'#ifdef (?:TWIN_ONE|TWIN_VERIFY|VERIFY_13)\n.*?#endif\n','',src,flags=re.S)
    shipping=re.sub(r'#include <(?:algorithm|limits|stdexcept|utility|vector)>\n','',shipping)
    data=packed(shipping,'v21_'+name)
    for kw in ({},{'compact':True},{'compact':True,'single':True}):
        a=shorten(data,**kw)
        if len(a)+a.count(b'\n')<=65535:break
    print(name,len(data),len(a),len(a)+a.count(b'\n'),flush=True)
    assert len(a)+a.count(b'\n')<=65535
    file=auto/'solvers'/source_name('21_'+name)
    assert not file.exists() or file.read_bytes()==a
    with cf.ThreadPoolExecutor(3) as pool:
        jobs=[pool.submit(build,t,name+suffix,cc,[],asm) for t,suffix,asm in [(src,'_read',True),(a,'_pack',True),(a,'',False)]]
        x,y,_=[j.result() for j in jobs]
    assert x==y,'assembly changed'
    print('same asm',hashlib.sha256(x).hexdigest(),'packed',hashlib.sha256(a).hexdigest())
    if not file.exists():file.write_bytes(a)
    (d/(name+'.cpp')).write_text(src,encoding='utf8')
def layout(s):
    for a,b in [('array<int, N> a{};', 'array<unsigned short, N> a{};'),('int *seed;', 'unsigned short *seed;'),('int *p=cur.a.data()+1;', 'auto *p=cur.a.data()+1;')]:s=one(s,a,b)
    return s
def variant(name):
    s=base()
    if name=='perfcost':
        from budget import fast
        return fast(variant('perfcore'))
    if name=='perfcpu':name='speed'
    if name in ('roll','slim','static','perfcore','speed'):
        from compact import reduce
        s=reduce(variant('perfisa'),name in ('slim','perfcore','speed'),name in ('roll','perfcore','speed'))
        if name in ('speed','perfcore'):s=one(s,'timeLimit = min(4.20, 0.40 + 0.034 * n);', 'timeLimit = min(4.62, 1.80 + 0.038 * n);')
        if name=='speed':s='#pragma GCC target("tune=skylake")\n'+s
    if name in ('compact','combo'):s=layout(s)
    if name=='stride':s=one(s,'constexpr int N = 505;', 'constexpr int N = 504;')
    if name=='rng':s=one(s,'seed ^= seed << 7;\n    seed ^= seed >> 9;', 'seed = seed*6364136223846793005ULL+1442695040888963407ULL;')
    if name in ('perfisa','fast','dispatch','combo','wide','sum','pool','tight','final','hot','perftune'):
        from optimize import change
        s=change(s,name)
    return s
flags={'o3':['-O3'],'unroll':['-O3','-funroll-loops'],'v3':['-O3','-march=x86-64-v3','-ffp-contract=off'],'v2':['-O3','-march=x86-64-v2'],'tune':['-O3','-mtune=skylake'],'compact':['-O3'],'stride':['-O3'],'rng':['-O3']}
def make(spec):
    cc,name=spec.split('_',1)
    solver=variant(name)
    s=solver[:solver.index('int main()')]+(here/'work.hpp').read_text()
    build(s,'w'+spec,cc,flags.get(name,[]))
    print('built',spec,flush=True)
def bank(kind):
    dev=root/'core13'/'dev'
    old=root/'core13'/'holdQuiet21L'
    if kind=='work':return [dev/f'{k}-313.in' for k in ('chainmix','gates','wide','cloud')]+[next(old.glob('runway-*.in'))]
    if kind=='screen':return list(sorted(old.glob('*.in')))+[dev/f'{k}-313.in' for k in ('corridor','chainmix','wide','nodag','scatter','cloud')]
    return sorted((d/kind).glob('*.in'))
def fixed(label,names,seeds=(213,597),div=2):
    with (here/(label+'.csv')).open('x',newline='') as f:
        w=csv.writer(f);w.writerow('graph seed build kernel rounds seconds checksum cost quality risk'.split())
        cases=bank('work')
        for j,seed in enumerate(seeds):
            for i,g in enumerate(cases):
                order=names[:];random.Random(77+i).shuffle(order)
                if j%2:order.reverse()
                for spec in order:
                    cmd=[str(d/('w'+spec+'.exe')),str(seed),str(div)]
                    run=sp.run(cmd,input=g.read_bytes(),capture_output=True,timeout=45)
                    if run.returncode:raise RuntimeError((spec,g.name,run.returncode,run.stderr[:200]))
                    for line in run.stdout.decode().splitlines():w.writerow([g.stem,seed,spec,*line.split()])
                    f.flush()
                print(seed,g.name,flush=True)
    report(label,names[0])
def report(label,ref):
    with (here/(label+'.csv')).open() as f:rows=list(csv.DictReader(f))
    group=defaultdict(dict)
    for r in rows:group[r['graph'],r['seed'],r['kernel']][r['build']]=r
    for spec in sorted(set(x['build'] for x in rows)):
        rates=defaultdict(list);deltas=0
        for (_,_,k),rs in group.items():
            if ref in rs and spec in rs:
                rates[k].append(float(rs[ref]['seconds'])/float(rs[spec]['seconds']))
                deltas+=rs[ref]['checksum']!=rs[spec]['checksum']
        print(spec,'checksums changed',deltas,'relative to',ref, ' '.join('%s %.3f'%(k,median(v)) for k,v in rates.items()))
def harness(src):
    return one(one(src,'int main() {','int main(int argc,char **argv) {\n    if(argc>1)seed=strtoull(argv[1],0,10);'),
            'timeLimit = min(4.20, 0.40 + 0.034 * n);','timeLimit = strtod(getenv("LIMIT"),0);')
if __name__=='__main__':
    cmd,label,*args=sys.argv[1:]
    if cmd=='bench':
        with cf.ThreadPoolExecutor(3) as pool:list(pool.map(make,args))
        fixed(label,args)
    if cmd=='rerun':fixed(label,args)
    if cmd=='report':report(label,args[0])
    if cmd=='pack':pack(variant(label),label,args[0])

