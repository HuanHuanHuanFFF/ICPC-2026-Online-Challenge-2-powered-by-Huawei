"""Rebuild a standalone private candidate. Do not submit or overwrite a frozen source."""
from trial import *
from affine import case_specs,certify,AFF
import difflib
sys.path.insert(0,str(HERE.parent/'core13'))
import pack
RELEASES={'V200':('AL262','AffineQuay'),'V200.1':('A299','AffineCalendar'),
          'V201':('AL262','MovingQuay'),'V201.1':('A299','MovingCalendar'),
          'V202':('AL262','MovingQuay'),'V202.1':('A299','MovingCalendar'),
          'V203':('AL262','RankQuay'),'V203.1':('A299','RankCalendar'),
          'V204':('AL262','ThresholdQuay'),'V205':('AL262','TwinQuay'),
          'V206':('AL262','LatticeQuay')}
SOLVERS=HERE.parents[1]/'solvers'
def filename(version):
    return SOLVERS/f'CF2291A-Offline-{RELEASES[version][1]}-Codex-{version}.cpp'
def add_affine(s):
    s=one(s,'int main(){','\n'+(HERE/'affine.hpp').read_text()+'\nint main(){')
    return one(s,'if(!feasible){cur=cheap;tiled(LIMIT*.8);}',
                 'if(!feasible)Affine::solve(LIMIT*.32);if(!feasible){cur=cheap;tiled(LIMIT*.8);}')
def production(version):
    if version=='V206':
        import lattice_release
        return lattice_release.data()
    if version=='V205':
        import grid_release
        return grid_release.data()
    if version=='V204':
        import threshold
        return threshold.patch(production('V203').decode()).encode()
    if version in ('V203','V203.1'):
        import steps_release
        return steps_release.source('V202'+version[4:])
    s=build.original(RELEASES[version][0]).read_text()
    if version in ('V201','V201.1','V202','V202.1'):
        from sweep import sweep_code
        z=sweep_code()
        if version.startswith('V201'):
            z=z[:z.index('            // Gauge normalization')]+z[z.index('            int j=t-1,free=at[j];'):]
        s=one(s,'int main(){','\n'+z+'\nint main(){')
        s=one(s,'if(!feasible){cur=cheap;tiled(LIMIT*.8);}',
                 'if(!feasible)Sweep::run(LIMIT*.32);if(!feasible){cur=cheap;tiled(LIMIT*.8);}')
    else:s=add_affine(s)
    # Keep all system includes outside of the short aliases.
    s=one(s,'#include <memory>','')
    s=one(s,'#include <cassert>','#include <cassert>\n#include <memory>')
    return s.encode()
def expanded(src):
    return subprocess.check_output(['g++','-std=gnu++23','-x','c++','-E','-P','-DNDEBUG','-'],input=src,timeout=60)
def short(src,single=False):
    blob=pack.shorten(src,compact=True,limit=65100,single=single)
    assert len(blob)+blob.count(b'\n')<=65535 and blob.isascii()
    a=expanded(src);b=expanded(blob)
    if a!=b:
        d=list(difflib.unified_diff(a.decode().splitlines(),b.decode().splitlines(),n=0))
        print('\n'.join(d[:10])[:1200])
        raise ValueError('preprocessor difference')
    return blob
def materialize(version,write=False,asm=False):
    parent,_=RELEASES[version]
    source=production(version);data=short(source,single=version in ('V203','V203.1','V204','V205','V206'))
    print(version,'source',len(source),'lf',len(data),'crlf',len(data)+data.count(b'\n'),build.sha(data),flush=True)
    if asm:
        x=pack.assembly(source,'-O2');y=pack.assembly(data,'-O2')
        assert x==y
        print(version,'assembly',build.sha(x),flush=True)
    f=filename(version)
    if f.exists():assert f.read_bytes()==data,'candidate frozen'
    elif write:f.write_bytes(data)
    else:return
    build.compile_solver(version+'-raw',f,build.PARENTS[parent])
def release_cases(count=2):
    return ['n48']+[name for name,*_ in case_specs(count)]+[name for name,*_ in spec('smoke')]
def validate(label,versions,count,slots,until,mode,start):
    if mode in ('compound','extended'):
        from regress import CPP,PY
        cases=[case.replace('aff','one') for case,*_ in case_specs(count)]+release_cases(count)+list(CPP)+list(PY)
        if mode=='extended':
            import tree_cases,cut_archive,last_cut
            cases+=cut_archive.rebuild()+[x['case'] for x in tree_cases.remake()+last_cut.restore('strict')+last_cut.restore('guard')]
            assert len(cases)==len(set(cases))==116
    elif mode=='qa':cases=release_cases(count)
    else:cases=[f for f,*_ in list(spec(mode))[start:start+count]]
    tasks=[]
    rr=random.Random(728316)
    for case in cases:
        group=[(v+'-raw',case,4.52,0) for v in versions]
        rr.shuffle(group);tasks+=group
    execute(label,tasks,slots,until,False,timeout=5.)
    report(label)
def report(label):
    groups=collections.defaultdict(list)
    for r in load(label):groups[r['version']].append(r)
    for name,rows in groups.items():
        print(name,len(rows),collections.Counter(r['status'] for r in rows),
              'maxwall',round(max(r['wall'] for r in rows),4),'peakWS MiB',round(max(r['peak_ws'] or 0 for r in rows)/2**20,1))
        for r in rows:
            if r['status']!='ok':print('FAIL',r['case'],r['status'])
            if r['case'].startswith('aff') and r['status']=='ok':
                assert r['B']==r['cost']
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('versions',nargs='+')
    p.add_argument('--write',action='store_true');p.add_argument('--asm',action='store_true')
    p.add_argument('--run');p.add_argument('--count',type=int,default=2)
    p.add_argument('--start',type=int,default=0)
    p.add_argument('--slots',type=int,default=2);p.add_argument('--until');p.add_argument('--mode',default='qa')
    p.add_argument('--skip-build',action='store_true')
    o=p.parse_args()
    if not o.skip_build:
        for v in o.versions:
            if v in RELEASES:materialize(v,o.write,o.asm)
            else:build.build(v,True)
    if o.run:validate(o.run,o.versions,o.count,o.slots,dt.datetime.fromisoformat(o.until).timestamp() if o.until else None,o.mode,o.start)
