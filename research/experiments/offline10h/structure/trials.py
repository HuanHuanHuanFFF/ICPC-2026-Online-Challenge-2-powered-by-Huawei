"""Offline-only intervention builder, single process. All children explicitly low priority."""
from common import *
from run import memory,telemetry,PRIO,now
from build import one,PARENTS
from functools import lru_cache
def parent():
    obj,expected=PARENTS['AL262']
    source=subprocess.check_output(['git','show',obj],cwd=ROOT)
    assert hashlib.sha256(source).hexdigest()==expected
    return source.decode()
def offline(s,header):
    s=one(s,'void chained(double end){',header+'\nvoid chained(double end){')
    s=one(s,'reset();initW();Learn::init();','reset();initW();Port::overlay();Learn::init();')
    s=one(s,'int main(){read();','int main(){scanf("%lf%llu%d",&LIMIT,&seed,&Port::mode);read();')
    s=one(s,'auto& res=feasible?best:cheap;',r'fprintf(stderr,"%.4f %.3f %.3f %d %lld %lld %lld\n",cpu(),Port::oldScale,Port::delta,Port::counts,chains,steps,scanned);auto& res=feasible?best:cheap;')
    return s
def source(kind):
    if kind=='s34':
        import salvage
        return salvage.build()
    if kind=='s31':
        import pair_confirm
        return pair_confirm.build()
    if kind=='s30':
        import freepeek
        return freepeek.build()
    if kind=='s28':
        import second_hold
        return second_hold.build()
    if kind=='s26':
        import preview
        return preview.build()
    if kind=='s18':
        import flow_insert
        return flow_insert.build()
    if kind=='s15':
        import entropic
        return entropic.build()
    if kind=='s13':
        part=(HERE/'hall.hpp').read_text()
        part=part.replace('if(b*100<3*n)return;', 'counts=b;if(b*100<3*n)return;')
        part=part.replace('-.65*edgeScale','.2*edgeScale').replace('W[i][j]>=h','W[i][j]-(mode==3?wk[i][j]:0)>=h')
        part=part.replace('int r=lround(.775*edgeScale);','delta=.1*edgeScale;int r=lround(delta)*(mode==2?-1:1),c=lround(2.*r*counts/(n+1));')
        part=part.replace('d[1][j]);','d[1][j])-c;')
        port='namespace Port{int mode,counts;double oldScale,delta;'+part+'\nvoid overlay(){oldScale=edgeScale;if(mode)fluxCredit();}}'
        return offline(parent(),port)
    if kind=='s12':
        from integrate import integration
        return integration()
    if kind=='s5':
        part=(HERE/'hall.hpp').read_text()
        part=part.replace('if(b*100<3*n)return;', 'counts=b;if(b*100<3*n)return;')
        part=part.replace('int r=lround(.775*edgeScale);','delta=.775*edgeScale;int r=lround(delta);if(mode==2)r=0;')
        port='namespace Port{int mode,counts;double oldScale,delta;'+part+'\nvoid overlay(){oldScale=edgeScale;if(mode)fluxCredit();}}'
        return offline(parent(),port)
    if kind=='s4':
        d=(HERE/'s2.hpp').read_text().replace('namespace Port','namespace Degree')
        h=(HERE/'s3.hpp').read_text().replace('namespace Port','namespace Layer')
        return offline(parent(),d+'\n'+h+'\n'+(HERE/'s4.hpp').read_text())
    return offline(parent(),(HERE/(kind+'.hpp')).read_text(encoding='utf8'))
def compile_program(name,s):
    path=WORK/(name+'.cpp')
    exe=WORK/(name+'.exe')
    meta=WORK/(name+'.json')
    code=hashlib.sha256(s.encode()).hexdigest()
    if path.exists() and sha(path)==code and meta.exists() and exe.exists():
        val=json.loads(meta.read_text())
        if val['source']==code and val['binary']==sha(exe):return exe,val
    path.write_bytes(s.encode())
    flags=['-O2','-std=gnu++23']
    cc=os.environ.get('CXX','g++')
    t=time.perf_counter()
    subprocess.run([cc,*flags,str(path),'-o',str(exe)],check=True,creationflags=PRIO,timeout=120)
    val=dict(source=code,binary=sha(exe),compile_wall=time.perf_counter()-t,
             compiler=subprocess.check_output([cc,'--version']).decode().splitlines()[0],flags=flags)
    meta.write_text(json.dumps(val,sort_keys=True)+'\n')
    print(val,flush=True)
    return exe,val
@lru_cache(maxsize=3)
def load(case):
    path=fn(case)
    return sha(path),bench.parse(path),path.read_bytes()
def single(exe,case,s,seed,mode,limit):
    h,z,raw=load(case)
    note=dict(case=case,seed=seed,mode=mode,seconds=s,input_sha=h,when=now())
    t=time.perf_counter()
    p=subprocess.Popen([str(exe)],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO)
    timeout=False
    try:out,err=p.communicate(f'{s} {seed} {mode}\n'.encode()+raw,timeout=limit)
    except subprocess.TimeoutExpired:
        p.kill()
        out,err=p.communicate()
        timeout=True
    wall=time.perf_counter()-t
    cpu,rss=telemetry(p)
    note.update(wall=wall,cpu=cpu,peak=rss,exit=p.returncode,err=err.decode(errors='replace').strip())
    if p.returncode or timeout:note.update(status='timeout' if timeout else 'exit',score=0)
    else:
        note.update(bench.inspect(z,out))
        if note['status']=='ok':note.update(order=list(map(int,out.split())))
    return note
def trials(kind,label,caseset,s,seeds,modes,limit=None):
    exe,val=compile_program(kind,source(kind))
    root=WORK/label
    root.mkdir(exist_ok=True)
    rng=random.Random(6012917)
    jobs=[(c,v) for c in caseset for v in seeds]
    rng.shuffle(jobs)
    n=0
    for c,v in jobs:
        seq=list(modes);rng.shuffle(seq)
        pair=[]
        for mode in seq:
            target=root/f'{c}_{v}_{mode}.json'
            if target.exists():
                r=json.loads(target.read_text())
                assert r['source']==val['source'] and r['seconds']==s
            else:
                if (WORK/'stop.flag').exists() or memory()<2100:
                    raise SystemExit('resource stop, resume with same command later')
                r=single(exe,c,s,v,mode,limit or s+1.5);r.update(val)
                target.write_text(json.dumps(r,sort_keys=True)+'\n')
                n+=1
            pair.append((mode,round(r['score'],6),round(r['cpu'],3),r['status']))
        print(c,v,pair,flush=True)
    print('new',n,'harness CPU',round(time.process_time(),3))
def report(label):
    rows=[json.loads(p.read_text()) for p in sorted((WORK/label).glob('*.json'))]
    print('count',len(rows),'valid',sum(r['status']=='ok' for r in rows),'cpu',sum(r['cpu'] for r in rows),'wall',sum(r['wall'] for r in rows),'peak',max(r['peak'] for r in rows))
    details=[{k:r.get(k) for k in ('case','seed','mode','seconds','score','status','wall','cpu','peak','err','exit','when','source','binary','input_sha','cost','quality','E')} for r in rows]
    writecsv(HERE/(label+'.csv'),details)
    ref={(r['case'],r['seed']):r['score'] for r in rows if r['mode']==0}
    for mode in sorted(set(r['mode'] for r in rows)):
        delta=[r['score']-ref[(r['case'],r['seed'])] for r in rows if r['mode']==mode]
        print(mode,'avg',round(statistics.mean(delta),6),'wins',sum(d>0 for d in delta),'delta',np.round(delta,4).tolist())
def basic(label):
    caseset=[f'dev{x}-blocky480' for x in range(4)]
    if label=='port2':
        trials('s2',label,caseset,2.,[713215,1617985],range(6))
    if label=='port4':
        trials('s2',label,caseset,4.52,[6415117,9784453,13825553],[0,1,3,4],limit=5.)
    if label=='flow2':
        trials('s4',label,caseset+[r['case'] for r in readcsv(HERE/'synth.csv')],2.3,[202612171],[0,1,2])
    if label=='hall4':
        trials('s5',label,caseset+[r['case'] for r in readcsv(HERE/'synth.csv')],4.52,[81514117,92416723],[0,1,2],limit=5.)
    if label=='anchored':
        trials('s5',label,[r['case'] for r in readcsv(HERE/'anchors.csv')],4.52,[150451,1650821],[0,1],limit=5.)
    if label=='fresh4':
        trials('s5',label,[r['case'] for r in readcsv(HERE/'fresh.csv')],4.52,[140718177,190977541],[0,1,2],limit=5.)
    if label=='jump1':
        trials('s12',label,sorted(r['case'] for r in readcsv(HERE/'palette.csv') if r['case'].startswith('dev0-')),1.8,[24459271],list(range(6)))
    if label=='bright':
        trials('s13',label,sorted(r['case'] for r in readcsv(HERE/'palette.csv') if r['case'].startswith('dev1-')),2.2,[13194461,88271091],list(range(4)))
    if label=='entropy2':
        trials('s15',label,sorted(r['case'] for r in readcsv(HERE/'palette.csv') if r['case'].startswith('dev2-')),2.05,[88741173],list(range(7)))
    if label=='edge2':
        trials('s18',label,sorted(r['case'] for r in readcsv(HERE/'palette.csv') if r['case'].startswith('dev3-')),2.35,[58151119],list(range(8)))
    if label=='edge4':
        trials('s18',label,sorted(r['case'] for r in readcsv(HERE/'palette.csv') if r['case'].startswith(('dev0-','dev1-'))),4.52,[99176171,63191093],[0,4,6],limit=5.)
    if label=='second2':
        trials('s26',label,sorted(r['case'] for r in readcsv(HERE/'palette.csv') if r['case'].startswith('dev0-')),2.1,[691705],list(range(6)))
    if label=='second4':
        trials('s28',label,sorted(r['case'] for r in readcsv(HERE/'palette.csv') if r['case'].startswith(('dev1-','dev2-'))),4.52,[664912197,418115341],[0,3,6,7],limit=5.)
    if label=='free2':
        trials('s30',label,sorted(r['case'] for r in readcsv(HERE/'palette.csv') if r['case'].startswith('dev3-')),2.1,[2212907],list(range(5)))
    if label=='salvage2':
        trials('s34',label,sorted(r['case'] for r in readcsv(HERE/'palette.csv') if r['case'].startswith('dev0-')),2.1,[273914511],list(range(5)))
    if label=='confirm4':
        import pair_confirm
        trials('s31',label,[r['case'] for r in pair_confirm.sampling()],4.52,[271614311,238179112],[0,1,2],limit=5.)
    if label=='focus4':
        selected=sorted(set(r['case'] for r in readcsv(HERE/'fresh4-gate.csv') if r['active']==r['control_would']=='1'))
        assert len(selected)==9
        trials('s31',label,selected,4.52,[67102821,73123811],[0,1,2],limit=5.)
    report(label)
if __name__=='__main__':
    basic(sys.argv[1])
