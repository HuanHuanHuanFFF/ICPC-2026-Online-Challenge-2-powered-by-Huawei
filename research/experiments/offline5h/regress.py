"""Local recovery of Ultra's H14 pressure fixtures without running its controllers."""
from trial import *
import importlib
REF='dad85515ee4c59fdca95a99299479c450cb7eb7f'
PREFIX=REF+':research/experiments/dot-48h/A/H14-after/'
DIR=WORK/'ultra14'
PY={
    'harbour241':('estuary241',(42,11,241036,0,5)),
    'crown244202':('crown244',(30,12,244202,1,4)),
    'nest25-12-39-8334-1':('nest25_local',(12,39,8334,1)),
    'nest25-14-33-8336-0':('nest25_local',(14,33,8336,0)),
    'nest25-16-26-8337-1':('nest25_local',(16,26,8337,1)),
    'nest28-27-18-8335-0':('nest28_local',(27,18,8335,0)),
    'nest28-41-12-8338-1':('nest28_local',(41,12,8338,1)),
    'nest28-64-7-8339-0':('nest28_local',(64,7,8339,0))}
CPP={'lock262-262791':('cert262',[262791,5,22,4,42]),'lock264-264922':('cert264',[264922,5,22,4,12,4,18,24])}
HASH={
 'harbour241':'d826b6ec2ad1e7db4a5fb9cf9f300a0734a18e0a9b5c57a3bba8a2d6f69a70a7',
 'crown244202':'c83f4a009a3baae22bf0139d97a068d6eae965a6c403c28f3b7939859a8a4280',
 'lock262-262791':'e8d8b7e8a791daa4b69f87d34b5b12514ac451de173f0baaa9e54b4993b579e1',
 'lock264-264922':'1bf0cc7f4bdb3d8dfd8ecb7b73e4f006f94c0ed70532fa03c4b21556872b24d2'}
def fetch(item):
    d=subprocess.check_output(['git','show',PREFIX+item],cwd=build.ROOT)
    if item.endswith('nestbench.py'):d=d.replace(b'math,resource,itertools',b'math,itertools')
    p=DIR/Path(item).name
    p.write_bytes(d)
    return p
def check(name,w):
    p=casefile(name)
    data=p.read_bytes().replace(b'\r\n',b'\n')
    p.write_bytes(data)
    z=bench.parse(p);r=bench.inspect(z,w)
    assert r['status']=='ok' and r['cost']==z.B and z.n<=500 and len(z.edges)<=5000
    meta=dict(case=name,n=z.n,m=len(z.edges),B=z.B,sha256=sha(p),matches=HASH.get(name)==sha(p) if name in HASH else None)
    dump(p.with_suffix('.json'),meta)
    Path(str(p)+'.witness').write_text(w)
    print(name,z.B,meta['matches'],sha(p),flush=True)
def generate():
    DIR.mkdir(parents=True,exist_ok=True);OUT.mkdir(parents=True,exist_ok=True)
    for name,(gen,args) in CPP.items():
        o='A-revival/'+gen+'.cpp';p=fetch(o)
        build.compile_solver(gen,p,(PREFIX+o,sha(p)))
        subprocess.run([str(BIN/(gen+'.exe')),*map(str,args),str(DIR/name)],check=True,timeout=150,creationflags=PRIO)
        shutil.copyfile(DIR/(name+'.in'),casefile(name))
        check(name,(DIR/(name+'.wit')).read_text())
    for file in ['nestbench','nest25_local','nest28_local','harbour/estuary241','harbour/crown244']:
        fetch('A-lead/scripts/'+file+'.py')
    sys.path.insert(0,str(DIR))
    import nestbench
    for name,(gen,args) in PY.items():
        z,w,_=importlib.import_module(gen).make(*args)
        nestbench.dump(z,casefile(name));check(name,' '.join(str(i+1) for i in w)+'\n')
def run(versions,label,slots,until):
    rr=random.Random(40771);jobs=[]
    for name in list(CPP)+list(PY):
        a=[(v+'-raw',name,4.43 if v in ('Area','Probe','Star') else 4.52,0) for v in versions]
        rr.shuffle(a);jobs+=a
    execute(label,jobs,slots,until,False,timeout=5.)
    for r in load(label):print(r['case'],r['version'],r['status'],r.get('cost',0)-r.get('B',0),round(r['wall'],4))
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--generate',action='store_true')
    p.add_argument('--run');p.add_argument('--label',default='ultra14');p.add_argument('--slots',type=int,default=2)
    p.add_argument('--until')
    opt=p.parse_args()
    if opt.generate:generate()
    if opt.run:run(opt.run.split(','),opt.label,opt.slots,dt.datetime.fromisoformat(opt.until).timestamp() if opt.until else None)
