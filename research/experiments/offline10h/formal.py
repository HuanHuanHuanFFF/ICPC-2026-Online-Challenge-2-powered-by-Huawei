"""Sealed full-instance tests. Freeze manifests before looking at the first score."""
from check import *
import publish,hashlib
E=HERE/'evidence'
FOLDER=WORK/'formal';FOLDER.mkdir(exist_ok=True)
DEFAULT=14536031621304249141
SEEDS=[DEFAULT,7806731579102590679,14475321190087398603]
LINE1=['AL262','A299','V208','V209','V210']
SUITE1=[202634157,398499941,708174997,711504199]
RAW={'AL262':PARENT[1],'A299':build.PARENTS['A299'][1],
     'V208':'646c12a9f2d234679edda457382c32cb820996274be2479d721e1545f1060487',
     'V209':'fbd0b1524b2eaa345f8c5c24414209eaa60ca979c973e42dade043e19acbd2ae',
     'V210':'9da1d2c37cc74baf63412084cf269c9eb3206166bf485794aed26fb2808576b8'}
def stable(path,rows):
    with tempfile.TemporaryDirectory(dir=FOLDER) as td:
        p=Path(td)/path.name;write(p,rows)
        if path.exists():assert p.read_bytes()==path.read_bytes(),path
        else:path.write_bytes(p.read_bytes())
def inputs(label,source_seeds):
    configure()
    rows=[]
    for j,(spec,s) in enumerate(zip([cases.HOLD,cases.HOLD,cases.SHIFT],source_seeds)):
        for q in spec.split():
            kind,n=q.split(':');case=f'{label}case{j}-{kind}{n}';n=int(n)
            cases.generate(case,kind,n,s)
            p=loc(case);z=bench.parse(p);m=json.loads(p.with_suffix('.json').read_text())
            rows.append(dict(case=case,family=kind,panel='standard' if j<2 else 'shift',seed=s,n=n,m=len(z.edges),input_sha=sha(p),generator=m['generator_sha'],witness=m['wsha']))
    saved=sys.path.copy()
    sys.path.insert(0,str(HERE/'structure'))
    import panels
    sys.path[:]=saved
    panels.NEW=FOLDER/label
    for j in range(2):
        for i,kind in enumerate(panels.KINDS):
            seed=source_seeds[3]+j*1550111+i*367341
            name=f'{label}extra{j}-{kind}'
            a=panels.make(kind,seed);src=panels.NEW/(a['case']+'.in');p=WORK/'cases'/(name+'.in')
            if not p.exists():shutil.copyfile(src,p)
            assert sha(p)==sha(src) and sha(p)==a['input_sha']
            witness=src.with_suffix('.witness');z=bench.parse(p)
            assert bench.inspect(z,witness.read_text())['status']=='ok'
            md=dict(name=name,kind=kind,seed=seed,n=z.n,B=z.B,m=len(z.edges),sha256=sha(p),wsha=sha(witness),generator_sha=sha(Path(panels.__file__)))
            mp=p.with_suffix('.json')
            if mp.exists():assert json.loads(mp.read_text())==md
            else:mp.write_text(json.dumps(md,sort_keys=True)+'\n')
            rows.append(dict(case=name,family=kind,panel='structure',seed=seed,n=z.n,m=len(z.edges),input_sha=sha(p),generator=sha(Path(panels.__file__)),witness=sha(witness)))
    old={sha(p) for p in (CACHE/'cases').glob('*.in')}
    for p in E.glob('*-inputs.csv'):
        if not p.name.startswith(label+'-'):
            old.update(x.get('input_sha',x.get('sha')) for x in read(p))
    h={x['input_sha'] for x in rows}
    assert len(h)==len(rows)==60 and not (h&old)
    stable(E/(label+'-inputs.csv'),rows)
    print('inputs',len(rows),sha(E/(label+'-inputs.csv')))
def raw(v):
    f=build.original(v) if v in build.PARENTS else publish.file(v)
    assert sha(f)==RAW[v]
    return f.read_bytes()
def altered(v,i,seeds):
    data=raw(v);a=(str(DEFAULT)+'ULL').encode();b=(str(seeds[i])+'ULL').encode()
    assert data.count(a)==1 and data.count(b'4.52')==1
    return data.replace(a,b)
def tag(v,i,seeds):
    if seeds[i]==DEFAULT:return v+'-raw'
    return v+'s'+str(seeds[i])+'-raw'
def build_all(label,vs,seeds):
    result=[]
    for i,s in enumerate(seeds):
        for v in vs:
            k=tag(v,i,seeds);h=RAW[v]
            data=altered(v,i,seeds)
            assert publish.size(data)<=65535
            if not (BIN/(k+'.json')).exists() or not (BIN/(k+'.exe')).exists():
                compile_cpp(k,data,(v,h))
            j=exe_info(k)
            assert j['source_sha']==build.sha(data) and j['flags']==['-O2','-std=gnu++23']
            result.append(dict(v=v,index=i,seed=s,binary=k,original=h,sha=j['source_sha'],compiler=j['compiler'],flags=' '.join(j['flags']),exe=j['exe_sha']))
    stable(E/(label+'-binaries.csv'),result)
def jobs(label,vs,seeds,shuffle):
    table=read(E/(label+'-inputs.csv'))
    program=read(E/(label+'-binaries.csv'))
    configure()
    for x in table:
        c=x['case']
        assert sha(loc(c))==x['input_sha'] and json.loads(loc(c).with_suffix('.json').read_text())['sha256']==x['input_sha']
    for x in program:
        j=exe_info(x['binary']);assert x['exe']==j['exe_sha'] and x['sha']==j['source_sha']
    cells=[(x['case'],i) for x in table for i in range(len(seeds))]
    r=random.Random(shuffle);r.shuffle(cells)
    tasks=[];manifest=[]
    for c,i in cells:
        order=vs.copy();r.shuffle(order)
        for v in order:
            name=tag(v,i,seeds)
            tasks.append((name,c,4.52,0))
            manifest.append(dict(case=c,seed=seeds[i],v=v,binary=name))
    stable(E/(label+'-plan.csv'),manifest)
    return tasks
def sealed(label,vs,seeds,setup,p):
    if p.inputs:inputs(label,setup)
    if p.build:build_all(label,vs,seeds)
    if p.plan or p.run:
        tasks=jobs(label,vs,seeds,p.shuffle)
        print('manifest',len(tasks),sha(E/(label+'-plan.csv')))
        if p.run:execute(label,tasks,cap=1,hard=True,until=time.time()+8600)
    if p.run and len(list(prefix_group(label).glob('*.json'))) < len(tasks):
        print('checkpoint incomplete, resume with same --run')
        return
    if p.run or p.report:
        import formal_report
        formal_report.summarize(label,vs)
if __name__=='__main__':
    a=argparse.ArgumentParser()
    for k in ['inputs','build','plan','run','report']:a.add_argument('--'+k,action='store_true')
    a.add_argument('--shuffle',type=int,default=782592914)
    p=a.parse_args();sealed('e1',LINE1,SEEDS,SUITE1,p)
