"""Isolate and pair a mechanistic change with a control. Interleave orders. Score unchanged."""
import sys,os,ctypes,subprocess as sp,json,time,hashlib,csv
from pathlib import Path
if sys.argv[1]=='child':
    assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),12)
    import native_score as ns
    where=Path.cwd()
    group=sys.argv[2]
    v=[x.stem for x in sorted(where.glob('*.cpp'))]
    inp=sorted((where/'inputs').glob('*.in'))
    evaluator=ns.NativeScore(where,inp,'full',scorer=where/'score.exe')
    for mode in ['clock','work'] if group=='Gamma' else ['clock']:
        for label in v:
            file=where/(label+'.cpp')
            cmd=['g++','-std=gnu++23','-O2',file,'-o',where/(label+'.exe')]
            if mode=='work':
                raw=file.read_text(encoding='utf8').replace('rep<500','rep<3')
                assert 'rep<3' in raw
                f=where/(label+'-3.cpp')
                f.write_text(raw,encoding='utf8')
                cmd[3]=f
                cmd+=['-DSEARCH_MS=100000']
            sp.run(cmd,check=True,timeout=75)
        for k,case in enumerate(inp):
            for label in (v if k%2 else v[::-1]):
                if (where/'STOP').exists():sys.exit(3)
                result=evaluator._run(where/(label+'.exe'),case,where/f'{label}-{mode}-{case.stem}.out',5)
                print(json.dumps(dict(mode=mode,source=label,**result)),flush=True)
    sys.exit()
from prepare import a,r,d,sha,source
sys.path.insert(0,str(r.parent/'r15'))
from box import launch,wait
label=sys.argv[1]
src=[Path(x) for x in sys.argv[2:]]
assert label.isalnum()
if label=='Gamma': src=[r/'main/Gamma.cpp',r/'main/NoGamma.cpp',source(93)]
assert 2<=len(src)<=4
def prepare(w):
    (w/'inputs').mkdir()
    for f in sorted((r.parent).glob('bench0-*.in')):
        (w/'inputs'/f.name).write_bytes(f.read_bytes())
    for f in [*src,r.parent/'score.exe',Path(__file__)]: (w/f.name).write_bytes(f.read_bytes())
i,o,p=launch('R16Duel'+label,['duel.py','child',label],prepare)
rows=[]
for line in o:
    row=json.loads(line);rows.append(row)
    with (a/(label+'.csv')).open('a',newline='') as f:
        wr=csv.DictWriter(f,fieldnames=list(row),lineterminator='\n')
        if len(rows)==1:wr.writeheader()
        wr.writerow(row)
ret=wait(p)
if ret:print((d/('R16Duel'+label+'.err')).read_text(encoding='utf8',errors='replace')[-900:]);raise SystemExit(1)
for f in src: assert sha(f)==sha(d/('R16Duel'+label)/f.name)
for mode in ('work','clock'):
    for k in src:
        s=[t for t in rows if t['source']==k.stem and t['mode']==mode]
        if s:print(mode,k.stem,len(s),sum(t['points'] for t in s),sum(t['status']!='valid' for t in s))

