"""Post-hoc V16 policy strata. Bind budgets are one cluster per base map.
Re-running the initial beam cannot identify its actual time cutoff in a duel.
"""
from probe import root,build
from assemble import auto,replace
from stats import group
import csv,json,hashlib,sys,subprocess as sp,statistics as stat
from collections import defaultdict

def prep(name):
    s=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V16.cpp').read_text(encoding='utf8')
    s=replace(s,'    if(!tight && !pins) twin::run(end);',r'''    cerr<<(tight?"budget":pins?"pins":broad?"broad":chainPath::chains.size()<=.15*n?"chains":"mobile")
        <<" "<<pins<<" "<<freedom<<" "<<double(chainPath::chains.size())/n<<" "<<double(best.cost)/budget<<"\n";
    return;
    if(!tight && !pins) twin::run(end);''')
    path=root/(name+'.cpp')
    exe=path.with_suffix('.exe')
    path.write_text(s,encoding='utf8')
    sp.run(['g++','-std=gnu++23','-O2',path,'-o',exe],check=True)
    return exe

def rows(d,exe):
    meta=json.loads((d/'run.json').read_text())
    hashes=json.loads((d/'hashes.json').read_text())
    assert hashes['trial']==hashlib.sha256((d/'trial.cpp').read_bytes()).hexdigest()
    assert hashes['base']==hashlib.sha256((d/'base.cpp').read_bytes()).hexdigest()
    with (d/'by_case.csv').open()as f:
        for i,row in enumerate(csv.DictReader(f)):
            name=row['case']
            assert name==meta['cases'][i]
            paths=[build,build/'slot13',build/'rescue13',root/'pin123',root/'dev',root/'ridgeDev',root/'checkLimit21']
            paths+=list(root.glob('hold*'))+list(root.glob('ridgeHold*'))+list(root.glob('forestHold*'))+list(root.glob('pinHold*'))
            source=next(loc/name for loc in paths if (loc/name).is_file() and
                        hashlib.sha256((loc/name).read_bytes()).hexdigest()==hashes['cases'][i])
            with source.open('rb')as f:
                data=sp.run([exe],stdin=f,capture_output=True,check=True,timeout=6)
            desc=data.stderr.decode().strip().split()
            yield name,desc[0] if desc else 'other',float(row['delta_mean']),desc[1:]

def summarize(reports):
    exe=prep('meter16')
    groups=defaultdict(lambda:defaultdict(list))
    seen=set()
    for name in reports:
        for key,gate,delta,info in rows(root/name,exe):
            assert key not in seen
            seen.add(key)
            print(f'{key:26} {gate:7} {delta:+.5f}',*info)
            for g in (gate,'ALL'):groups[g][group(key)].append(delta)
    for gate,maps in groups.items():
        x=list(map(stat.mean,maps.values()))
        print(gate,len(x),round(sum(x),5),'w/l',sum(i>1e-8 for i in x),
              sum(i< -1e-8 for i in x),'omit best',round(sum(x)-max(x),5))
if __name__=='__main__':summarize(sys.argv[1:])
