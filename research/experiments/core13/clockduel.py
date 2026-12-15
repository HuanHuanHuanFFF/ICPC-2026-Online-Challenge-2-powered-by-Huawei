"""Offline throughput sensitivity. A fraction of local wall time is a
diagnostic, not a claim about the judge processor. Shorten the entire
process budget for fresh paired runs, without changing stage fractions.
"""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
import argparse,subprocess as sp,hashlib,json
from assemble import auto,raw,replace,here

def budget(folder,v,f):
    text=(auto/'solvers'/source_name(v)).read_text(encoding='utf8')
    text=replace(text,'timeLimit = min(4.20, 0.40 + 0.034 * n);',
                    f'timeLimit = ({f:.8f}) * min(4.20, 0.40 + 0.034 * n);')
    path=folder/f'{v}.cpp'
    with path.open('xb')as out:out.write(text.encode())
    return path

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('report')
    p.add_argument('v')
    p.add_argument('base')
    p.add_argument('--time',type=float,nargs='+',default=[.33,.6])
    p.add_argument('--groups',nargs='+',default=['bench0-*.in','core13/ridgeDev/*.in'])
    p.add_argument('--repeat',type=int,default=2)
    args=p.parse_args()
    reports=[]
    base=raw.parent
    allcases=[v for g in args.groups for v in sorted(base.glob(g))]
    assert allcases and len(set(allcases))==len(allcases)
    for frac in args.time:
        assert 0.<frac<=1
        name=args.report+'_'+str(round(100*frac))
        d=raw/(name+'_src');d.mkdir()
        trial=budget(d,args.v,frac)
        ref=budget(d,args.base,frac)
        reports.append(name)
        print('cost fraction',frac,flush=True)
        with (d/'stderr.txt').open('w')as err:
            sp.run([sys.executable,'-B',here.parent/'duel.py',trial,'--baseline',ref,
                    '--cases',*allcases,'--scorer',base/'score.exe','--report',raw/name,
                    '--repeat',str(args.repeat),'--jobs','1'],stderr=err,check=True)
        assert json.loads((raw/name/'hashes.json').read_text())['trial']==hashlib.sha256(trial.read_bytes()).hexdigest()
    sp.run([sys.executable,'-B',here/'stats.py',*reports,'--brief'],check=True)
