"""R16-Q12. Reproduce the binding cycle using the production executable and an independently traced build."""
from pathlib import Path
import ctypes,sys,csv,time,json,subprocess as sp
if 'child' in sys.argv:
    assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),0x3000)
    for kind in ['prod','trace']:
        sp.run(['g++','-O2','-std=gnu++23',kind+'.cpp','-o',kind+'.exe'],timeout=90,check=True)
        for f in sorted(Path('.').glob('*.in')):
            if time.time()+9>1797301248 or Path('STOP').exists():sys.exit(3)
            name=kind+f.stem+'.out'
            with f.open('rb') as inp,open(name,'wb') as dst:
                t=time.perf_counter()
                run=sp.run(['./'+kind+'.exe'],stdin=inp,stdout=dst,stderr=sp.PIPE,timeout=8,check=True)
            elapsed=time.perf_counter()-t
            z=sp.run(['./score.exe',f,name],stdout=sp.PIPE)
            print(json.dumps(dict(case=f.name,kind=kind,elapsed=elapsed,valid=b'valid: yes' in z.stdout,
                  trace=run.stderr.decode().strip(),file=name)),flush=True)
    sys.exit()
from prepare import r,d,a,source,sha
sys.path[:0]=[str(r.parent/'r15'),str(a.parent/'reference15')]
from box import launch,wait
from analyze import Instance,write_rows
import itertools
def make(n,k,extreme=False):
    assert n>=2*k+1
    length=200000 if extreme else 1
    jobs=[(0,1,10000 if extreme else 1) for _ in range(n+1)]
    windows=[(i,i) for i in range(n+1)]
    for i in range(1,k+1):
        jobs[i]=(i-1,2 if i>1 else 1,jobs[i][2])
        windows[i]=(2,2*k)
    for j in range(1,k):
        jobs[k+j]=(2*j-(j==1)+2*(j==k-1),1,jobs[k+j][2])
        windows[k+j]=(2*j+1,2*j+1)
    windows[2*k]=(1,1)
    def perm(z):return [2*k]+[z[i//2] if i%2==0 else k+(i+1)//2 for i in range(2*k-1)]+list(range(2*k+1,n+1))
    initial=perm(list(range(1,k+1)))
    target=perm(list(range(2,k+1))+[1])
    adj=set(zip(initial,initial[1:]))
    deps=[]
    if extreme:
        for x in [498,499,500]:jobs[x]=(50000,10000,10000)
        fixed=[x for x in initial if x>k]
        deps=[(x,y) for dist in range(1,len(fixed)) for x,y in zip(fixed,fixed[dist:])][:5000]
    def cost(s):
        c=0;o=length
        for x in s:
            a,b,g=jobs[x];c+=o*b+a*g;o+=a
        return c
    B=cost(target)
    assert cost(initial)==B+1
    if k<=9:assert sum(cost(perm(t))<=B for t in itertools.permutations(range(1,k+1)))==1
    rows=[f'{n} {length} {B}']+['1 %d %d %d'%z for z in jobs[1:]]
    rows+=[' '.join('1' if (x,y) in adj else '0' for y in range(1,n+1)) for x in range(1,n+1)]
    rows+=[' '.join(['0']*n)]*n+[str(len(deps))]
    rows+=['%d %d'%z for z in deps+windows[1:]]
    return ('\n'.join(rows)+'\n').encode(),target,B
def compound(groups,extreme):
    # Disjoint windows allow an exact objective for each module. Cross-module fees are constant.
    n=500;k=(n//groups-1)//2;size=2*k+1
    assert k>13
    data,target,_=make(size,k)
    lines=data.decode().splitlines()
    tasks=lines[1:size+1]*groups
    limits=[(int(l)+t*size,int(h)+t*size) for t in range(groups)
            for l,h in (s.split() for s in lines[-size:])]
    sequence=[x+t*size for t in range(groups) for x in target]
    original=[x+t*size for t in range(groups) for x in
        ([2*k]+[i//2+1 if i%2==0 else k+(i+1)//2 for i in range(2*k-1)]+[size])]
    for i in range(len(tasks)+1,n+1):
        tasks.append('1 0 1 1');limits.append((i,i));original.append(i);sequence.append(i)
    if extreme:
        for i,(l,h) in enumerate(limits):
            if l==h and (l-1)%size in (0,size-1):tasks[i]='1 50000 10000 10000'
    adj=set(zip(original,original[1:]))
    base=200000 if extreme else 1
    def price(seq):
        length=base;c=0
        for x in seq:
            _,o,p,q=map(int,tasks[x-1].split());c+=length*p+o*q;length+=o
        return c
    B=price(sequence)
    assert price(original)==B+groups
    text=[f'{n} {base} {B}']+tasks
    text+=[' '.join('1' if (x,y) in adj else '0' for y in range(1,n+1)) for x in range(1,n+1)]
    text+=[' '.join(['0']*n)]*n+['0']+['%d %d'%z for z in limits]
    return ('\n'.join(text)+'\n').encode(),sequence,B
def execute(key,code):
    def prep(w):
        for f in (Path(__file__),r.parent/'score.exe'):(w/f.name).write_bytes(f.read_bytes())
        (w/'prod.cpp').write_bytes(code.read_bytes())
        raw=code.read_text(encoding='utf8')
        taps=[('if(record<0 && n<=20) minimumDP();','construct'),('if(record<0) cheapSearch(end);','slots'),('if(record>=0 && seconds()+.03<end) solve(end);','search')]
        if 'if(record<0 && n<=20)minimumDP();' in raw:
            taps=[('if(record<0 && n<=20)minimumDP();','construct'),
                  ('if(record<0 && seconds()<end)cheapSearch(end);','slots'),
                  ('if(record<0 && seconds()<end)solve(end,true);','search')]
        for match,name in taps:
            assert raw.count(match)==1
            raw=raw.replace(match,'fprintf(stderr,"'+name+'=%lld@%.6f ",cheap.c-B,seconds());'+match)
        (w/'trace.cpp').write_text(raw,encoding='utf8')
        if key.startswith('Compound'):
            for count in [2,3,5,9,15]:
                for ext in (0,1):
                    data,t,B=compound(count,ext)
                    f=w/f'm{count:02d}-{ext}.in'
                    f.write_bytes(data)
                    assert Instance(f).evaluate(t)[0]==B
                    f.with_suffix('.sol').write_text(' '.join(map(str,t)))
            return
        for n,k,hard,want in [(11,5,0,199),(20,9,0,1235),(21,10,0,1539),(500,249,0,23280515),(500,249,1,11988121880)]:
            data,t,B=make(n,k,hard)
            assert B==want,(n,k,B)
            f=w/f'c{n:03d}-{hard}.in'
            f.write_bytes(data)
            assert Instance(f).evaluate(t)[0]==B
            f.with_suffix('.sol').write_text(' '.join(map(str,t)))
    w=d/('R16'+key)
    i,o,p=launch(w.name,['cycle_witness.py','child'],prep)
    rows=[]
    for raw in o:
        z=json.loads(raw)
        f=w/z['case']
        x=Instance(f);budget=x.B;x.B=10**15
        seq=list(map(int,(w/z['file']).read_bytes().split()))
        c=x.evaluate(seq)[0]
        exact=seq==list(map(int,f.with_suffix('.sol').read_bytes().split()))
        assert (c<=budget)==z['valid']==exact
        z.update(budget=budget,excess=c-budget,graph_sha=sha(f),solver_sha=sha(code))
        print(z['case'],z['kind'],z['trace'],z['valid'],z['excess'],flush=True)
        rows.append(z)
    assert wait(p)==0 and len(rows)==(20 if key.startswith('Compound') else 10)
    write_rows(a/(key+'.csv'),rows)
if __name__=='__main__':execute(sys.argv[1],source(sys.argv[2]) if sys.argv[2][0].isdigit() else r/'main'/sys.argv[2])
