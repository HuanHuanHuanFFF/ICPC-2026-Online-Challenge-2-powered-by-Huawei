"""Reproduce the deep multi-parent search failure before scheduling any CF run."""
from pathlib import Path
import sys,subprocess as sp,ctypes,shutil,json,csv
if 'child' in sys.argv:
    assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),0x3000)
    for name in ['original','heapleaf','final']:
        sp.run(['g++','-std=gnu++23','-O2','-fstack-usage',name+'.cpp','-o',name+'.exe'],check=True,timeout=90)
        usage=next(Path.cwd().glob(name+'*.su')).read_text(encoding='utf8',errors='ignore')
        sizes=[int(x.split('\t')[1]) for x in usage.splitlines() if 'UnionCP::dfs(' in x and '\t' in x]
        for graph in ['zeros.in','tied.in']:
            for j in range(2):
                with open(graph,'rb') as inp,open(name+'.out','wb') as out:
                    z=sp.run(['./'+name+'.exe'],stdin=inp,stdout=out,stderr=sp.PIPE,timeout=7)
                valid=False
                if not z.returncode:
                    score=sp.check_output(['./score.exe',graph,name+'.out'],text=True)
                    valid='valid: yes' in score
                print(json.dumps(dict(build=name,input=graph,repeat=j,frame=max(sizes or [-1]),
                      exit=hex(z.returncode&0xffffffff),valid=valid)),flush=True)
    sys.exit()
from prepare import a,d,r,sha
sys.path.insert(0,str(r.parent/'r15'))
from box import launch,wait
base=r/'main/Q10.cpp'
assert sha(base)=='c9a13224b48a36b12ac86d0adae38af572b7d57873fbaf6923df1f030984d31f'
s=base.read_text(encoding='utf8')
assert s.count('Route r{};int at=0;')==1
# Separate the leaf's large scratch object from every recursion frame. There is no recursion in a leaf.
t=s.replace('Route r{};int at=0;','static Route r{};int at=0;')
v=t.replace('target=g0*(log(high)-logbase+1);','target=high>0?g0*(log(high)-logbase+1):-1e80;')
assert t!=v
v=v.replace('auto child=mask;child[branch]=1<<choices[k].second;dfs(child);','auto saved=mask[branch];mask[branch]=1<<choices[k].second;dfs(mask);mask[branch]=saved;')
dest=r/'main/CircuitSafe.cpp'
dest.write_text(v,encoding='utf8',newline='\n')
def prep(w):
    for name,data in [('original',s),('heapleaf',t),('final',v)]:
        (w/(name+'.cpp')).write_text(data,encoding='utf8',newline='\n')
    shutil.copyfile(__file__,w/'depth.py')
    shutil.copyfile(r.parent/'score.exe',w/'score.exe')
    z=d/'R16AuditQ10/audit/zeros.in'
    shutil.copyfile(z,w/'zeros.in')
    inp=z.read_text().splitlines()
    assert all(x=='0 0 1 1' for x in inp[1:501])
    inp[1:501]=['1 0 1 1']*500
    (w/'tied.in').write_text('\n'.join(inp)+'\n')
label=sys.argv[1]
i,o,p=launch('R16'+label,['depth.py','child'],prep)
rows=[]
for x in o:
    print(x.decode().strip(),flush=True)
    rows.append(json.loads(x))
assert wait(p)==0 and len(rows)==12
with (a/(label+'.csv')).open('w',newline='') as f:
    wr=csv.DictWriter(f,fieldnames=list(rows[0]),lineterminator='\n')
    wr.writeheader();wr.writerows(rows)
