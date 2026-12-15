"""Replay pre-search setup and log the V15 schedule gate on a scored bank.
This is a fresh reconstruction; an initial beam time cutoff may differ.
"""
from probe import root,work,build
from assemble import auto,replace
import csv,hashlib,subprocess as sp,json,sys,statistics as st

def audit(d,exe):
    meta=json.loads((d/'run.json').read_text())
    hashes=json.loads((d/'hashes.json').read_text())
    assert meta['baseline'] in ('CF2291A-Relay-Search-Astra-V12.2.cpp','CF2291A-Relay-Search-Astra-V12.3.cpp')
    assert meta['candidate'] in ('CF2291A-Relay-Search-Astra-V15.1.cpp','spear12.cpp')
    with (d/'by_case.csv').open() as f:
        for i,row in enumerate(csv.DictReader(f)):
            name=row['case']
            assert name==meta['cases'][i]
            folder=next(p for p in (build,root/'hold15',root/'ridgeHold15',root/'ridgeDev')if(p/name).is_file())
            file=folder/name
            assert hashlib.sha256(file.read_bytes()).hexdigest()==hashes['cases'][i]
            with file.open('rb')as inp:
                data=sp.run([exe],stdin=inp,capture_output=True,check=True,timeout=6)
            gate=int(data.stderr.split()[0]) if data.stderr else 0
            yield name,gate,float(row['delta_mean'])

if __name__=='__main__':
    path=root/'meter15.cpp'
    s=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V15.cpp').read_text(encoding='utf8')
    s=replace(s,'    if(fly){','    cerr<<fly<<" "<<open<<" "<<tight<<"\\n";return;\n    if(fly){')
    path.write_text(s,encoding='utf8')
    exe=path.with_suffix('.exe')
    sp.run(['g++','-std=gnu++23','-O2',path,'-o',exe],check=True)
    groups=[[],[]]
    for bank in sys.argv[1:]:
        for name,gate,delta in audit(root/bank,exe):
            print(f'{name:24} {gate} {delta:+.5f}')
            groups[gate].append(delta)
    for i,group in enumerate(groups):
        if group:print('gate',i,'n',len(group),'sum',round(sum(group),5),'w/l',sum(v>1e-8 for v in group),sum(v<-1e-8 for v in group),'trim',round(sum(group)-max(group),5))
