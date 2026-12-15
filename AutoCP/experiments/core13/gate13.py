"""Structural eligibility for mixed warm search. Excludes no cases on score.
Actual activation can additionally be disabled by a tight post-beam budget.
"""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from probe import root,work,build
import csv,hashlib,subprocess as sp,json,statistics as stat

def rows(path,exe):
    manifest=json.loads((path/'run.json').read_text())
    hashes=json.loads((path/'hashes.json').read_text())
    assert source_name(manifest['candidate'])=='CF2291A-Relay-Search-Astra-V13.1.cpp'
    assert source_name(manifest['baseline'])=='CF2291A-Relay-Search-Astra-V12.3.cpp'
    cases=manifest['cases']
    with (path/'by_case.csv').open() as f:
        for i,r in enumerate(csv.DictReader(f)):
            assert cases[i]==r['case']
            paths=(build,root/'hold13',root/'ridgeHold13')
            loc=next(p/cases[i]for p in paths if(p/cases[i]).exists())
            assert hashlib.sha256(loc.read_bytes()).hexdigest()==hashes['cases'][i]
            with loc.open('rb')as inp:
                actual,pins,w=sp.check_output([exe],stdin=inp).split()
            yield cases[i],int(actual),int(pins),float(w),float(r['delta_mean'])

if __name__=='__main__':
    exe=root/'gates13.exe'
    sp.run(['g++','-std=gnu++23','-O2',work/'gate13.cpp','-o',exe],check=True)
    grouped=[[],[]]
    for name in sys.argv[1:]:
        for key,mode,pins,w,delta in rows(root/name,exe):
            print(f'{key:24} {mode} {pins:3} {w:.2f} {delta:+.4f}')
            grouped[mode].append(delta)
    for mode,data in enumerate(grouped):
        if data:
            print(mode,'n',len(data),'sum %.5f'%sum(data),'w/l',sum(v>1e-8 for v in data),
                  sum(v< -1e-8 for v in data),'avg %.5f'%stat.mean(data))
