"""Offline one-core CF2291A rescue experiment (run with python -B)."""
from pathlib import Path
import csv, ctypes, hashlib, itertools, json, os, random, re, subprocess, sys, time

SRC = Path(__file__).resolve().parent
BASE = SRC.parents[1]
DEV = BASE.parent / 'build' / 'cf2291'
OUT = DEV / 'rescue13'
OUT.mkdir(exist_ok=True)
os.environ.update(TEMP=str(OUT), TMP=str(OUT), TMPDIR=str(OUT))
if os.name == 'nt':
    dll = ctypes.windll.kernel32
    cpus = ctypes.c_size_t()
    allcpus = ctypes.c_size_t()
    handle = ctypes.c_void_p(-1)
    assert dll.GetProcessAffinityMask(handle, ctypes.byref(cpus), ctypes.byref(allcpus))
    mask = 1 << min(11, cpus.value.bit_length() - 1)
    assert dll.SetProcessAffinityMask(handle, ctypes.c_size_t(mask if mask & cpus.value else cpus.value & -cpus.value))
else:
    os.sched_setaffinity(0, [min(os.sched_getaffinity(0))])

def charge(jobs, order, L=1):
    cost = 0
    for x in order:
        _, o, p, q = jobs[x-1]
        cost += p*L + o*q
        L += o
    return cost

def case(name, jobs, win, edges, B, L=1, gain='100', risk='0'):
    n = len(jobs)
    path = OUT / (name + '.in')
    with path.open('w', encoding='ascii') as f:
        print(n, L, B, file=f)
        for job in jobs:
            print(*job, file=f)
        for val in (gain, risk):
            row = [val] * n
            for i in range(n):
                row[i] = '0'
                print(' '.join(row), file=f)
                row[i] = val
        print(len(edges), file=f)
        for e in edges:
            print(*e, file=f)
        for w in win:
            print(*w, file=f)
    return path

def make_A(d=7, n=100, repeats=1, dag=False):
    m = 2*d+1
    u = m*repeats
    jobs, win, edges, sol = [], [], [], []
    for i in range(repeats):
        off = i*m
        jobs.extend((100,o,p,1) for o,p in [(0,1),(1,4),(4,3)] +
                    [(0,20)]*min(d-1,4) + [(0,10)]*max(d-5,0) + [(25,1)]*(d-1))
        win.extend([(off+1, off+m)]*3)
        win.extend((off+t,off+t) for t in range(2,m) if t!=d+1)
        if dag:
            edges.append((off+2, off+3))
            if i: edges.append((off, off+3))
        def layout(t):
            a,b,c=t
            return [off+x for x in [a,*range(4,d+3),b,*range(d+3,m+1),c]]
        options = {''.join(map(str,t)):charge(jobs,layout(t)) for t in itertools.permutations([1,2,3])
                   if not dag or t.index(2)<t.index(3)}
        sol += layout(map(int,min(options,key=options.get)))
    jobs.extend([(100,0,1,1)]*(n-u))
    win.extend([(u+1,n)]*(n-u))
    assert len(jobs)==n
    sol += list(range(u+1,n+1))
    B = charge(jobs,sol)
    name = f'A{n}d{d}x{repeats}' + ('dag' if dag else '')
    if repeats==1:
        tail = list(range(u+1,n+1))
        exact = {k:charge(jobs,layout(map(int,k))+tail) for k in options}
        if d==7 and n==100 and not dag:
            print(name,exact)
            assert B==14192 and min(exact,key=exact.get)=='231'
    (OUT / (name+'.witness')).write_text(' '.join(map(str,sol)))
    return case(name,jobs,win,edges,B)

def specials():
    return [make_A(), make_A(6), make_A(8), make_A(7,23), make_A(7,500), make_A(7,500,30),
            make_A(12,410,12,True), make_A(100,500),
            case('singleton',[(0,0,1,1)],[(1,1)],[],1, gain='0'),
            case('ten',[(0,0,1,1)]*10,[(1,10)]*10,[],10, gain='0'),
            case('fixed',[(0,50000,10000,10000)]*500,[(1,500)]*500,[(i+1,i) for i in range(1,500)],
                 charge([(0,50000,10000,10000)]*500, range(1,501),200000),200000,'0','1'),
            case('zeros',[(0,0,1,1)]*500,[(1,500)]*500,[],500,gain='0'),
            case('tiny',[(0,0,1,1)]*64,[(1,64)]*64,[],10**15,gain='0.001',risk='0.999')]

def data():
    return sorted(DEV.glob('bench0-*.in')) + sorted(DEV.glob('bind0-*.in'))

def build(target, patched=False, trace=False, fast=False, check=False):
    orig = BASE/'solvers'/'CF2291A-Legacy-Start-Unknown-V5.cpp'
    src = orig.read_text(encoding='utf-8')
    def edit(a,b):
        nonlocal src
        assert src.count(a)==1, a
        src=src.replace(a,b)
    if patched:
        from merge import merge
        src=merge(src)
    if target in ('fuse','fuseC'):
        edit('bool weave(const Slots &slots, int bins, int cap, double until) {',
             'bool weave(const Slots &slots, int bins, int cap, double until, const int *owner = chainPath::owner) {')
        src=src.replace('label[chainPath::owner[x]]','label[owner[x]]')
        edit('void run(int pass, double until) {',(SRC/'fuse.inc').read_text(encoding='utf-8')+'\nvoid run(int pass, double until) {')
        edit('        if (best.cost > budget) bandDP(cheapest, 6, true);','''        Route donor=cur;
        if (best.cost > budget) bandDP(cheapest, 6, true);
        if (best.cost > budget) rescue13::fuse(donor, min(elapsed()+0.06,timeLimit));''')
    if target in ('cold','cold0','fuseC'):
        edit('costScale * (run % 2 ? 9 : 2)', 'costScale * (run%4 == 0 ? 2 : run%4 == 1 ? 0.22 : run%4 == 2 ? 0.075 : 0.63)')
        edit('elapsed() + 0.20','elapsed() + (run ? 0.090 : 0.20)')
    if target=='oracle':
        src=src[:src.index('int main() {')]+(SRC/'oracle.cpp').read_text(encoding='utf8')
        edit('void record(const Route &s) {','void verify13(const Route &s);\nvoid record(const Route &s) {\n    verify13(s);')
    if target=='deadline':
        src=src[:src.index('int main() {')]+(SRC/'deadline.cpp').read_text(encoding='utf8')
    if trace:
        edit('void record(const Route &s) {', '''const char *phaseName = "initial";
void record(const Route &s) {
    if (s.cost<=budget && best.cost>budget)
        fprintf(stderr,"first=%.9f cost=%lld stage=%s ",elapsed(),s.cost,phaseName);''')
        edit('    bool fixed = true;', '''    fprintf(stderr,"base=%lld ",cheapest.cost);
    phaseName="min";
    bool fixed = true;''')
        edit('    if (best.cost > budget) bandDP(cheapest, 5, true);', '''    phaseName="band5";
    if (best.cost > budget) bandDP(cheapest, 5, true);
    fprintf(stderr,"b5=%lld ",cheapest.cost);''')
        edit('        anneal(cheapest,', '        phaseName="anneal";\n        anneal(cheapest,')
        edit('        if (best.cost > budget) bandDP(cheapest, 6, true);', '''        phaseName="band6";
        if (best.cost > budget) bandDP(cheapest, 6, true);''')
        if patched:
            src=src.replace('rescue13::run(', 'phaseName="rescue", rescue13::run(')
        edit('    const auto &ans =', '''    fprintf(stderr,"end=%.9f cheap=%lld B=%lld\\n",elapsed(),cheapest.cost,budget);
    const auto &ans =''')
    if fast: edit('    optimizeRoute();','    return;')
    if target=='mine':
        edit('    bool fixed = true;', '''    costScale *= budget;
    budget=1;
    best=Route();
    timeLimit=2.40;
    bool fixed = true;''')
    if src!=orig.read_text(encoding='utf-8'):
        orig = OUT/(target+'.cpp')
        orig.write_text(src,encoding='utf-8')
    flags = ['-O2','-std=c++23']
    if check: flags+=['-D_GLIBCXX_ASSERTIONS','-ftrapv','-Wall','-Wextra']
    subprocess.run(['g++',*flags,str(orig),'-o',str(OUT/(target+'.exe'))],check=True)

def run(paths, versions, label, timeout=7):
    rows=[]
    for i,path in enumerate(paths):
        for v in (versions if i%2==0 else versions[::-1]):
            stem = OUT / f'{label}-{path.stem}-{v}'
            inp = path.read_bytes()
            start = time.perf_counter()
            try:
                proc=subprocess.run([str(OUT/(v+'.exe'))],input=inp,capture_output=True,timeout=timeout)
                rc,stdout,stderr=proc.returncode,proc.stdout,proc.stderr
            except subprocess.TimeoutExpired:
                rc,stdout,stderr=-1,b'',b'timeout'
            wall = time.perf_counter()-start
            output=stem.with_suffix('.out')
            output.write_bytes(stdout)
            sc=subprocess.run([str(DEV/'score.exe'),str(path),str(output)],capture_output=True)
            text=sc.stdout.decode().strip()
            err=stderr.decode(errors='replace').strip()
            (stem.with_suffix('.log')).write_text(err+'\n'+text+'\n')
            row = dict(case=path.stem,version=v,code=rc,valid=int(sc.returncode==0),wall=f'{wall:.6f}',
                       points=text.rsplit(' ',1)[-1],hash=hashlib.sha256(inp).hexdigest(),
                       **dict(re.findall(r'(\w+)=(\S+)',err)))
            rows.append(row)
            print(path.stem,v,rc,row['valid'],row['wall'],row['points'],err[:250],flush=True)
    with (OUT/(label+'.csv')).open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(dict.fromkeys(k for r in rows for k in r)))
        w.writeheader()
        w.writerows(rows)
    return rows

def tight_paths():
    return [OUT / ('tight-'+p.stem+'.in') for p in data() if p.stem in
            ['bench0-chains','bind0-chains-20','bench0-cluster','bench0-cost','bench0-dense','bench0-fixed',
             'bench0-mix','bench0-risk','bench0-small','bench0-sparse','bench0-tight']]

def mine():
    build('mine',fast=True)
    for path in tight_paths():
        ref=DEV/path.name.replace('tight-','')
        inp=ref.read_bytes()
        proc=subprocess.run([str(OUT/'mine.exe')],input=inp,capture_output=True,timeout=6,check=True)
        w=path.with_suffix('.witness')
        w.write_bytes(proc.stdout)
        checker=[str(DEV/'score.exe'),str(ref),str(w)]
        sc=subprocess.run(checker,capture_output=True,check=True)
        B=int(re.search(rb'cost: (\d+)',sc.stdout).group(1))
        row,rest=inp.split(b'\n',1)
        n,L,_=row.split()
        path.write_bytes(b' '.join((n,L,str(B).encode()))+b'\n'+rest)
        checker[1]=str(path)
        subprocess.run(checker,capture_output=True,check=True)
        print(path.name,B,flush=True)

if __name__=='__main__':
    if sys.argv[1]=='baseline':
        paths=specials()
        build('orig')
        run(paths[:8],['orig'],'actual')
        build('base',trace=True,fast=True)
        run(data(),['base'],'dev0')
    elif sys.argv[1]=='mine':
        mine()
    elif sys.argv[1]=='test':
        build('mod',patched=True,trace=True,fast=True)
        run(specials()[:8],['base','mod'],'traps')
        run(data(),['base','mod'],'dev')
        run(tight_paths(),['base','mod'],'stress')
    elif sys.argv[1]=='oracle':
        build('oracle',patched=True,check=True)
        ts=subprocess.run([str(OUT/'oracle.exe')],capture_output=True,timeout=60)
        (OUT/'oracle.log').write_bytes(ts.stdout+ts.stderr)
        print((ts.stdout+ts.stderr).decode(errors='replace'))
        ts.check_returncode()
    elif sys.argv[1]=='cold':
        for v in ('cold','cold0'):
            build(v,patched=(v=='cold'),trace=True,fast=True)
        run(tight_paths(),['cold0','cold'],'cold')
    elif sys.argv[1]=='fuse':
        build('fuseC',patched=True,trace=True,fast=True)
        run(tight_paths(),['fuseC'],'fuse')
    elif sys.argv[1]=='full':
        # Existing examples are the exact inputs used by earlier rounds.
        subprocess.run([sys.executable,'-B',str(SRC/'merge.py')],check=True)
        build('merged',patched=True)
        assert (OUT/'merged.cpp').read_bytes()==(OUT/'CF2291A_v5_rescue.cpp').read_bytes()
        run([OUT/(r['case']+'.in') for r in csv.DictReader((OUT/'actual.csv').open())],['merged'],'actualNew')
        names=['singleton','ten','fixed','zeros','tiny']
        run([OUT/(name+'.in') for name in names]+
            [DEV/(p+'.in') for p in ['bench0-cost','bench0-wide','bench0-tight','bind0-chains-20']],
            ['orig','merged'],'full')
    elif sys.argv[1]=='deadline':
        build('deadline',patched=True)
        ts=subprocess.run([str(OUT/'deadline.exe')],capture_output=True,timeout=15)
        (OUT/'deadline.log').write_bytes(ts.stdout+ts.stderr)
        print((ts.stdout+ts.stderr).decode(errors='replace'))
        ts.check_returncode()
