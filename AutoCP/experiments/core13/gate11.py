"""Break down V11 comparisons by its predeclared, input-only branch."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from probe import root,work,build
import csv,hashlib,subprocess as sp,json,statistics as stat

def rows(path,exe):
    manifest=json.loads((path/'run.json').read_text())
    hashes=json.loads((path/'hashes.json').read_text())
    v={'CF2291A-Relay-Search-Astra-V11.1.cpp':11,'CF2291A-Relay-Search-Astra-V12.1.cpp':12,'CF2291A-Relay-Search-Astra-V12.3.cpp':123}[source_name(manifest['candidate'])]
    assert source_name(manifest['baseline'])==source_name(f'{10 if v==11 else 11}_1')
    cases=manifest['cases']
    with (path/'by_case.csv').open() as f:
        for i,r in enumerate(csv.DictReader(f)):
            assert cases[i]==r['case']
            loc=next(f for f in (build/cases[i],root/f'hold{v}'/cases[i],root/f'open{v}'/cases[i]) if f.exists())
            assert hashlib.sha256(loc.read_bytes()).hexdigest()==hashes['cases'][i]
            with loc.open('rb')as inp:
                actual,frac,w=sp.check_output([exe],stdin=inp).split()
            yield cases[i],int(actual),float(frac),float(w),float(r['delta_mean'])

if __name__=='__main__':
    exe=root/'gates11.exe'
    sp.run(['g++','-std=gnu++23','-O2',work/'gate11.cpp','-o',exe],check=True)
    grouped=[[],[]]
    for name in sys.argv[1:]:
        for key,mode,arcs,chains,delta in rows(root/name,exe):
            print(f'{key:24} {mode} {arcs:.2f} {chains:.2f} {delta:+.4f}')
            grouped[mode].append(delta)
    for mode,data in enumerate(grouped):
        if data:
            print(mode,'n',len(data),'sum %.5f'%sum(data),'w/l',sum(v>1e-8 for v in data),
                  sum(v< -1e-8 for v in data),'avg %.5f'%stat.mean(data))
