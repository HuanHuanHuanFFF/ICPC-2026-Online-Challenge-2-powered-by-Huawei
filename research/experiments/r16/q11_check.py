"""Use actual V131 five-second results as roots, logging how many feasible decoded permutations are different."""
import sys,json,ctypes,subprocess as sp,csv
from pathlib import Path
if 'child' in sys.argv:
    assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),0x3000)
    sp.run(['g++','-std=gnu++23','-O2','soft.cpp','-o','soft.exe'],check=True,timeout=80)
    for f in sorted(Path('.').glob('*.in')):
        for mode in ['joint','cost','edges']:
            out=f.stem+mode+'.out'
            with f.open('rb') as inp,open(out,'wb') as dst:
                p=sp.run(['./soft.exe','--incumbent',str(f.with_suffix('.root')),'--mode',mode,'--ms','4450'],stdin=inp,stdout=dst,stderr=sp.PIPE,timeout=8,check=True)
            score=sp.check_output(['./score.exe',f,out],text=True)
            assert 'valid: yes' in score
            log=p.stderr.decode().splitlines()
            z=json.loads(next(l for l in log if l.startswith('{')))
            z.update(case=f.name,out=out,distinct=int(next(l for l in log if l.startswith('COUNT ')).split()[-1]))
            print(json.dumps(z),flush=True)
    sys.exit()
from prepare import a,d,r,sha
sys.path[:0]=[str(r.parent/'r15'),str(a.parent/'reference15')]
from box import launch,wait
from analyze import Instance,write_rows
rows=list(csv.DictReader((a/'jump_runs.csv').open()))
cs={f'bench{t}-chains.in':max((v for v in rows if int(v['case'])==t and v['t']=='5'),key=lambda x:float(x['points']))for t in (0,1,143)}
def prep(w):
    src=(a/'Q11-prototype.cpp.txt').read_text(encoding='utf-8-sig')
    assert src.count('++legal_proposals;')==1
    src='#include <set>\n'+src.replace('int done=0,proposals=0','std::set<std::vector<int>> uniq;int done=0,proposals=0')
    src=src.replace('++legal_proposals;','++legal_proposals;uniq.insert(a);')
    src=src.replace('cerr<<setprecision(12)<<','cerr<<"COUNT "<<uniq.size()<<"\\n";cerr<<setprecision(12)<<')
    (w/'soft.cpp').write_text(src,encoding='utf8')
    for f in [Path(__file__),r.parent/'score.exe']:(w/f.name).write_bytes(f.read_bytes())
    for key,z in cs.items():
        (w/key).write_bytes((r.parent/key).read_bytes())
        (w/key).with_suffix('.root').write_text(z['order']+'\n')
label=sys.argv[1]
i,o,p=launch(label,['q11_check.py','child'],prep)
res=[]
for line in o:
    z=json.loads(line);f=d/label/z['case']
    assert sha(f)==sha(r.parent/z['case'])
    inst=Instance(f)
    seq=list(map(int,(f.parent/z['out']).read_bytes().split()))
    z.update(root=float(cs[f.name]['points']),final=inst.evaluate(seq)[3])
    print(f.name,z['mode'],z['proposals'],z['distinct'],round(z['final']-z['root'],8))
    res.append(z)
assert wait(p)==0 and len(res)==9
write_rows(a/'q11_independent.csv',res)
