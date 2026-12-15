"""Independent legal, binding-budget tests for the out-tree/in-tree cost relaxation."""
import sys,subprocess as sp,ctypes,csv,random,json,hashlib,time
from pathlib import Path
if 'child' in sys.argv:
    assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),12)
    sp.run(['g++','-O2','-std=gnu++23','solver.cpp','-o','solver.exe'],check=True,timeout=90)
    for f in sorted(Path('.').glob('*.in')):
        if Path('STOP').exists() or time.time()+9>=1797301248:sys.exit(3)
        t=time.perf_counter()
        with f.open('rb') as inp,f.with_suffix('.res').open('xb') as dest:
            z=sp.run(['./solver.exe'],stdin=inp,stdout=dest,timeout=9)
        elapsed=time.perf_counter()-t
        valid=sp.run(['./score.exe',f,f.with_suffix('.res')],stdout=sp.PIPE).stdout.decode()
        print(json.dumps(dict(case=f.name,elapsed=elapsed,code=z.returncode,valid='valid: yes' in valid)),flush=True)
    sys.exit()
from prepare import r,a,d,source,sha
sys.path[:0]=[str(r.parent/'r15'),str(a.parent/'reference15')]
from box import launch,wait
from analyze import Instance,write_rows
def exact(o,p,parent):
    # Independent implementation using explicit blocks; merge maximum P/O with its parent.
    groups={i:[i] if i else [] for i in range(len(o))}
    o=o[:];p=p[:];belongs=list(range(len(o)))
    while len(groups)>1:
        x=0
        for y in groups:
            if y and (not x or o[y]*p[x]<o[x]*p[y]):x=y
        z=belongs[parent[x]]
        for k in groups[x]:belongs[k]=z
        groups[z].extend(groups.pop(x))
        o[z]+=o[x];p[z]+=p[x]
    return groups[0]
def make(seed,n,mode,rev):
    rnd=random.Random(seed)
    dad=[0]
    for v in range(1,n+1):
        if v<=2:parent=0
        elif mode==0:parent=rnd.randrange(1,v)
        elif mode==1:parent=v//2
        else:parent=rnd.randrange(max(1,v-15),v)
        dad.append(parent)
    o=[0]+[rnd.randrange(0,50001) for _ in range(n)]
    p=[0]+[rnd.randrange(1,10001) for _ in range(n)]
    seq=exact(p,o,dad)[::-1] if rev else exact(o,p,dad)
    ix=[0]+rnd.sample(range(1,n+1),n)
    tasks=[None]*(n+1)
    for x in range(1,n+1):tasks[ix[x]]=(rnd.randrange(101),o[x],p[x],rnd.randrange(1,10001))
    arcs=set()
    for j in range(1,n+1):
        i=dad[j]
        if i:arcs.add((i,j))
        if mode>0:
            while i:
                i=dad[i]
                if i and len(arcs)<4000 and rnd.randrange(2):arcs.add((i,j))
    if rev:arcs={(y,x) for x,y in arcs}
    assert all(seq.index(x)<seq.index(y) for x,y in arcs)
    initial=125357
    budget=0;size=initial
    for x in seq:
        _,l,price,q=tasks[ix[x]]
        budget+=price*size+l*q;size+=l
    assert budget<=10**15 and len(arcs)<=5000
    text=[f'{n} {initial} {budget}']+[' '.join(map(str,row)) for row in tasks[1:]]
    for upper in (101,2):
        for i in range(n):
            text.append(' '.join('0' if i==j else str(rnd.randrange(upper)) for j in range(n)))
    text+=[str(len(arcs))]+[f'{ix[i]} {ix[j]}' for i,j in sorted(arcs)]
    text+=[f'1 {n}']*n
    return ('\n'.join(text)+'\n').encode(),[ix[x] for x in seq]
def run(key,src):
    def prep(w):
        for f in [r.parent/'score.exe',Path(__file__)]:(w/f.name).write_bytes(f.read_bytes())
        (w/'solver.cpp').write_bytes(src.read_bytes())
        for i in range(12):
            n=240 if i<6 else 500
            content,seq=make(169230+i,n,(i//2)%3,i%2)
            f=w/f'tree{i:02d}.in'
            f.write_bytes(content)
            x=Instance(f)
            assert x.evaluate(seq)[0]==x.B
            f.with_suffix('.witness').write_text(' '.join(map(str,seq)))
    w=d/('R16'+key)
    i,o,p=launch(w.name,['forest_test.py','child'],prep)
    rows=[]
    for raw in o:
        z=json.loads(raw)
        f=w/z['case']
        x=Instance(f)
        s=list(map(int,f.with_suffix('.res').read_bytes().split()))
        witness=list(map(int,f.with_suffix('.witness').read_bytes().split()))
        bound=x.B;x.B=10**15
        value=x.evaluate(s)[0]
        assert value>=bound and (value<=bound)==z['valid']
        z.update(budget=bound,excess=value-bound,graph_sha=sha(f),solution_sha=sha(src),
                 witness=' '.join(map(str,witness)))
        print(z['case'],z['valid'],z['excess'],flush=True)
        rows.append(z)
    assert wait(p)==0 and len(rows)==12
    write_rows(a/(key+'.csv'),rows)
if __name__=='__main__':run(sys.argv[1],source('131.2') if len(sys.argv)==2 else r/'main'/sys.argv[2])
