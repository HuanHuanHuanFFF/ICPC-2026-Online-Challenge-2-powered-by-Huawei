"""Recreate instance banks and executable controls without overwriting archived raw data."""
from lab import *
from times import generate
def banks():
    import cases,forest,landscape
    p=root/'core13'/'dev';p.mkdir(parents=True,exist_ok=True)
    for tag in cases.FAMILIES:
        if not (p/f'{tag}-313.in').exists():cases.generate(tag,313,p)
    p=root/'core13'/'holdQuiet21L';p.mkdir(exist_ok=True)
    for i,(make,name) in enumerate([(cases.generate,'gates'),(forest.gen,'ash'),(landscape.write,'braid24'),
             (forest.gen,'fir'),(cases.generate,'riskgrid'),(landscape.write,'runway')]):
        seed=1967939+i
        if not (p/f'{name}-{seed}.in').exists():
            if make==forest.gen:make(p,name,seed)
            else:make(name,seed,p)
    if not (d/'holdA').exists():generate(966131,'holdA')
    p=d/'pin';p.mkdir(exist_ok=True)
    for x in [76171,349973,832523]:
        if not (p/f'ash-{x}.in').exists():forest.gen(p,'ash',x)
        for tag,seed in [('gates',x+41),('scatter',x+106)]:
            if not (p/f'{tag}-{seed}.in').exists():cases.generate(tag,seed,p)
    p=root/'core13'/'checkLimit21';p.mkdir(exist_ok=True)
    if not (p/'remainder.in').exists():
        sp.run([sys.executable,'-c','import pinlimit, pathlib, sys; pinlimit.case(pathlib.Path(sys.argv[1]))',str(p/'remainder.in')],cwd=here.parent/'core13',check=True)
    hashes={g.name:hashlib.sha256(g.read_bytes()).hexdigest() for k in ['screen','pin','holdA']for g in bank(k)}
    with (here/'instances.csv').open()as f:
        assert hashes=={r['name']:r['sha256']for r in csv.DictReader(f)}
    print(len(hashes),'instance hashes match')
def binaries():
    (d/'test').mkdir(exist_ok=True)
    source=root/'files'/'local_scorer.cpp'
    assert hashlib.sha256(source.read_bytes()).hexdigest()=='b667d71cbbe894311f16f688139922a632a0dd3aace1f9dc83758a8df46cd22e'
    sp.run(['g++','-O2','-std=c++17',source,'-o',d/'scorer.exe'],check=True)
    build((auto/'solvers'/'CF2291A-Fusion-Slots-Astra-V21.1.cpp').read_bytes(),'v21')
    build((auto/'solvers'/'CF2291A-Direct-Perf-Codex-V21-Perf20.cpp').read_bytes(),'perf20','13')
    for tag in ['perfisa','perftune','perfcore','perfcpu']:
        pack(variant(tag),tag,'14')
    sp.run([sys.executable,'rustbuild.py','ship'],check=True)
if __name__=='__main__':
    if sys.argv[1]=='inputs':banks()
    elif sys.argv[1]=='build':binaries()

