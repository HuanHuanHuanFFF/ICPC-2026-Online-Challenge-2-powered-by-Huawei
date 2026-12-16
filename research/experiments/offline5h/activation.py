"""Observe the exact V206 initial entry conditions without running the ordinary chain."""
from release import *
from cold import specs
ACT=WORK/'activation'
def make_probe():
    s=production('V206').decode()
    s=one(s,'namespace Sweep {','int auditDepth,auditK;long long auditFee;namespace Sweep {')
    s=one(s,'RankCut::run(LIMIT*.32,B);','(auditDepth=2,RankCut::run(LIMIT*.32,B));')
    s=one(s,'if(!z){Lattice::run(end);return;}','if(!z){auditDepth=4;Lattice::run(end);auditK=Lattice::r;return;}auditDepth=3;')
    s=s[:s.index('if(!feasible)Sweep::run(LIMIT*.32);')]+r'''
    if(!feasible){auditDepth=1;auditFee=cheap.c-B;Sweep::run(LIMIT*.32);}
    }}
    printf("%d %d %lld %lld %d %.9f\n",auditDepth,auditK,auditFee,cheap.c-B,int(feasible),cpu());
}'''
    f=build.SRC/'activation.cpp';f.write_bytes(s.encode())
    build.compile_solver('activation',f,build.PARENTS['AL262'])
def run(save):
    groups={s:[c[0] for c in spec(s)] for s in ['dev','hold','shift']}
    groups['additional']=[c[0]for c in specs()]
    for label,cat,name in [('v206qa','regression','lattice'),('v206new','price','lattice'),('edge206','outside','lattice'),
                           ('mystars','stars','exchanges'),('lastM','latest','afterM')]:
        with (HERE/'findings'/'release'/(name+'.csv')).open(encoding='utf8') as f:
            groups[cat]=sorted({r['case']for r in csv.DictReader(f) if r['label']==label and not r['case'].startswith('dev')})
    for key in ['duo','vary','lat']:groups[key]=[c for c in groups['price']if c.startswith(key)]
    del groups['price']
    assert sum(map(len,groups.values()))==374
    ACT.mkdir(exist_ok=True)
    out=[]
    for tag,cases in groups.items():
        for c in cases:
            p=inputfile(c);dst=ACT/(c+'.json')
            if not dst.exists():
                start=time.perf_counter()
                with p.open('rb') as f:
                    proc=subprocess.Popen([str(BIN/'activation.exe')],stdin=f,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO)
                    try:res,err=proc.communicate(timeout=12)
                    except subprocess.TimeoutExpired:proc.kill();proc.communicate();raise
                wall=time.perf_counter()-start;cpu,mem=telemetry(proc)
                if proc.returncode:raise ValueError((c,err[:300]))
                a,b,h,z,v,used=res.split()
                assert (int(z)<=0)==bool(int(v))
                dump(dst,dict(case=c,panel=tag,input_sha=sha(p),exe_sha=sha(BIN/'activation.exe'),depth=int(a),exceptions=int(b),
                   debt=int(h),after=int(z),valid=int(v),internal=float(used),cpu=cpu,wall=wall,peak_ws=mem))
            item=json.loads(dst.read_text());assert item['input_sha']==sha(p) and item['exe_sha']==sha(BIN/'activation.exe')
            out.append(item)
        rr=[r for r in out if r['panel']==tag]
        print(tag,len(rr),collections.Counter(r['depth'] for r in rr),'passed',sum(r['valid']for r in rr),flush=True)
    if save:table(HERE/'findings/release/activation.csv',out)
if __name__=='__main__':
    if '--make' in sys.argv:make_probe()
    run('--save' in sys.argv)
