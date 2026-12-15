"""Equal-budget horizon experiment on the actual V131 code. Measure which epochs set records."""
from pathlib import Path
import csv,sys,json,ctypes,time,subprocess as sp,random
from concurrent.futures import ThreadPoolExecutor
if __name__=='__main__' and 'child' in sys.argv:
    assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),0x7000)
    sp.run(['g++','-O2','-std=gnu++23','probe.cpp','-o','probe.exe'],check=True,timeout=90)
    def run(case):
        seed=172944199 if case==0 else 76312013
        plan=[(0,t,i) for t in (5,25,100,300) for i in range(300//t)]+[(1,300,0)]
        random.Random(228+case).shuffle(plan)
        for cycle,t,i in plan:
            if time.time()+t+30>=1797301248 or Path('STOP').exists():return
            name=f'b{case}-{cycle}-{i}-{t}'
            inp=f'bench{case}-chains.in'
            before=time.perf_counter()
            with open(inp,'rb') as src, open(name+'.out','xb') as out:
                p=sp.run(['./probe.exe',str(t),str(seed+100003*i),str(cycle)],stdin=src,stdout=out,
                         stderr=sp.PIPE,timeout=t+6,check=True)
            elapsed=time.perf_counter()-before
            score=sp.check_output(['./score.exe',inp,name+'.out'],timeout=9,text=True)
            assert 'valid: yes' in score
            print(json.dumps(dict(case=case,cycle=cycle,t=t,i=i,seed=seed+100003*i,name=name,elapsed=elapsed,
                    points=float(score.split()[-1]),metrics=list(map(int,p.stderr.split())))),flush=True)
    with ThreadPoolExecutor(max_workers=3) as pool:list(pool.map(run,(0,1,143)))
    sys.exit(0)
from prepare import r,d,a,source,sha
sys.path[:0]=[str(r.parent/'r15'),str(a.parent/'reference15')]
from box import launch,wait
from analyze import Instance
def prep(w):
    src=source(131).read_text(encoding='utf8')
    for old,new in [
      ('constexpr double deadline=SEARCH_MS*.001-.018;', 'double deadline; int cycle,statV[7];'),
      ('int main() {','''int main(int argc,char** argv) {
    using namespace routing;
    deadline=atoi(argv[1])-.018; seed=atoi(argv[2]);cycle=atoi(argv[3]);
    atexit([]{for(int v:statV)fprintf(stderr,"%d ",v);});'''),
      ('int family=Crossing::family();','int family=Crossing::family(); statV[0]=family;'),
      ('double f=(seconds()-begin)/(end-begin);','''double f=cycle?fmod((seconds()-begin)/5.,1.):(seconds()-begin)/(end-begin);
        double oldRecord=record; ++statV[1];'''),
      ('if(bond)loss[bond][partner]=original[bond][partner];','''statV[2]+=!!bond;
        if (record>oldRecord) {
            ++statV[3];
            if (bond) {++statV[4];statV[5]+=best.a[best.pos[bond]+1]==partner;}
        }
        if(bond)loss[bond][partner]=original[bond][partner];'''),
      ('Ideal::blend(end);','{double pre=record;Ideal::blend(end);statV[6]+=record>pre;}')
    ]:
        assert src.count(old)==1,old
        src=src.replace(old,new)
    (w/'probe.cpp').write_text(src,encoding='utf8',newline='\n')
    (w/'run.py').write_bytes(Path(__file__).read_bytes())
    for f in [r.parent/'score.exe',*(r.parent/f'bench{n}-chains.in' for n in (0,1,143))]:
        (w/f.name).write_bytes(f.read_bytes())
if __name__=='__main__':
    label='R16JumpRef'
    i,o,p=launch(label,['run.py','child'],prep)
    inst={n:Instance(r.parent/f'bench{n}-chains.in') for n in (0,1,143)}
    with (a/'jump_runs.csv').open('x',newline='') as dest:
        writer=None
        for line in o:
            z=json.loads(line)
            f=d/label/(z['name']+'.out')
            order=f.read_text().strip()
            c,g,e,s=inst[z['case']].evaluate(list(map(int,order.split())))
            assert abs(s-z['points'])<1e-7
            stats=z.pop('metrics')
            assert len(stats)==7
            z.update(zip('family epochs jumps records jumpRecords kept blendRecords'.split(),stats))
            z.update(cost=c,gain=g,risk=e,hash=sha(f),order=order)
            if not writer:writer=csv.DictWriter(dest,fieldnames=list(z),lineterminator='\n');writer.writeheader()
            writer.writerow(z);dest.flush()
            print(z['name'],s,stats,flush=True)
    assert wait(p)==0
