"""Always score actual output. One common seed, one common cap, rotating execution order."""
from lab import *
import re,math
def cpp(name):
    cc='13' if name=='perf20' else '14'
    if name=='v21':s=(auto/'solvers'/'CF2291A-Fusion-Slots-Astra-V21.cpp').read_text(encoding='utf8')
    elif name=='perf20':s=base()
    else:s=variant(name)
    # Locally expose runtime and seed as inputs to equivalent search kernels.
    import re
    s=re.sub(r'timeLimit = min\(4\.\d+, [^;]*\);', 'timeLimit = min(4.20, 0.40 + 0.034 * n);',s)
    build(harness(s),'h'+name,cc)
def generate(salt,folder):
    import cases,landscape,forest
    p=d/folder
    p.mkdir(exist_ok=False)
    for j,x in enumerate(('riskgrid','gates','chainmix','cloud','scatter','tier','corridor','nodag','wide','needles','interlace','small','braid24','runway','drift','gamut','ash','fir')):
        if j<12:cases.generate(x,salt+j,p)
        elif j<16:landscape.write(x,salt+j,p)
        else:forest.gen(p,x,salt+j)
    (p/'manifest.txt').write_text('\n'.join(hashlib.sha256(a.read_bytes()).hexdigest()+' '+a.name for a in sorted(p.glob('*.in'))))
def timed(label,kind,names,seconds=1.,seeds=(213,597),workers=3,real=False):
    folder=d/label;folder.mkdir(exist_ok=False)
    inputs=bank(kind);assert inputs
    def run(t):
        i,j,g,seed=t
        order=names[:];random.Random(211+i).shuffle(order)
        if j%2:order.reverse()
        for idx,name in enumerate(order):
            out=folder/f'{g.stem}-{seed}-{name}.ans'
            exe=d/((name if real else 'h'+name)+'.exe')
            args=[exe] if real else [exe,str(seed),str(round(1000*seconds))]
            env=dict(os.environ,LIMIT=str(seconds))
            with out.open('wb') as dest,g.open('rb') as src:
                start=time.perf_counter()
                try:r=sp.run(args,stdin=src,stdout=dest,env=env,stderr=sp.PIPE,timeout=5.65).returncode
                except sp.TimeoutExpired:r=-1
                wall=time.perf_counter()-start
            report=sp.run([d/'scorer.exe',g,out],capture_output=True,text=True)
            a=dict(l.split(': ',1) for l in report.stdout.splitlines() if ': ' in l)
            valid=r==0 and report.returncode==0 and a.get('valid')=='yes'
            score=a['points'] if valid and wall<=5.0 else 0
            row=[g.stem,seed,name,idx,seconds,round(wall,6),int(valid),a.get('cost'),a.get('gain'),a.get('risk'),score,hashlib.sha256(out.read_bytes()).hexdigest(),a.get('reason',''),r]
            with lock:w.writerow(row);f.flush()
        print(g.stem,seed,flush=True)
    import threading
    lock=threading.Lock()
    with (here/(label+'.csv')).open('x',newline='') as f:
        w=csv.writer(f);w.writerow('case seed build slot budget_s wall_s valid cost gain risk score sha256 reason exit'.split())
        tasks=[(i,j,g,s) for j,s in enumerate(seeds) for i,g in enumerate(inputs)]
        with cf.ThreadPoolExecutor(workers) as pool:list(pool.map(run,tasks))
    summary(label,names[0])
def summary(label,ref='v21'):
    with (here/(label+'.csv')).open() as f:rs=list(csv.DictReader(f))
    pairs=defaultdict(dict)
    for r in rs:pairs[r['case'],r['seed']][r['build']]=r
    for name in sorted({r['build'] for r in rs}):
        by=defaultdict(list);wall=[];fail=0
        for (k,j),rows in pairs.items():
            if name not in rows or ref not in rows:continue
            a=rows[name];wall.append(float(a['wall_s']))
            fail+=int(a['valid']!='1' or wall[-1]>5.)
            by[k].append(float(a['score'])-float(rows[ref]['score']))
        if not by:continue
        diffs=[sum(v)/len(v) for v in by.values()]
        print(name,len(wall),'bad',fail,'longest',max(wall),'sum %.5f trim %.5f'%(sum(diffs),sum(diffs)-max(diffs)), 'W/L',sum(x>1e-8 for x in diffs),sum(x<-1e-8 for x in diffs))
        if name!=ref:print(' '.join(k.split('-')[0]+'%+.4f'%v for k,v in zip(by,diffs)))
if __name__=='__main__':
    eval_cmd,*args=sys.argv[1:]
    if eval_cmd=='build':
        with cf.ThreadPoolExecutor(3) as p:list(p.map(cpp,args))
    if eval_cmd=='run':
        label,kind,seconds,njobs,ss,*names=args
        timed(label,kind,names,float(seconds),list(map(int,ss.split(','))),int(njobs))
    if eval_cmd=='real':
        label,kind,*names=args
        timed(label,kind,names,5.,[0],3,True)
    if eval_cmd=='summary':summary(*args)
    if eval_cmd=='cases':generate(int(args[0]),args[1])

