"""R25B. Branch in the priced matrix and account for residual compulsory separations."""
from rankprice import *
from cut_archive import CUT
import conflict
def augment(raw=None):
    if raw is None:raw=body()
    raw=raw[:raw.index('    void penalties(')]+raw[raw.index('    void search(int depth);'):]
    raw=raw[:raw.index('void State::search(')]+(HERE/'rankprice.hpp').read_text()+'\n'+(HERE/'ranktree.hpp').read_text()+'\n'+raw[raw.index('void run(double stop,I cutoff){'):]
    return one(raw,'    z->search(0);','    Price::run(*z,6);first=Price::lower;z->search(0);')
def compile_tree():
    src=(build.SRC/'r23.cpp').read_text()
    src=one(src,body(),augment())
    f=build.SRC/'r25b.cpp';f.write_bytes(src.encode())
    build.compile_solver('r25b',f,build.PARENTS['AL262'])
def test_tree(data,sec=2):
    pr=subprocess.run([str(BIN/'r25b.exe')],input=data,timeout=sec+5,capture_output=True,creationflags=PRIO,
        env=dict(os.environ,CONFLICT_SECONDS=str(sec)))
    if pr.returncode:raise ValueError((pr.returncode,pr.stdout[:100],pr.stderr[:400]))
    a,q=pr.stdout.decode().splitlines()
    h=a.split()
    z=dict(zip('optimum lower nodes splits depth leaves timeout'.split(),map(int,h[:-1])))
    return dict(z,time=float(h[-1]),order=list(map(int,q.split())))
def test_big(sec,save):
    data=[]
    root=WORK/('tree-'+str(sec));root.mkdir(exist_ok=True)
    for line in WIT.read_text().splitlines():
        a=json.loads(line)
        name=a['case'];p=casefile(name);f=root/(name+'.json');h=sha(BIN/'r25b.exe')
        if not f.exists():
            r=test_tree(p.read_bytes(),sec)
            dump(f,dict(**r,sha=h,case=name,B=a['optimum'],input_sha=sha(p)))
        r=json.loads(f.read_text())
        assert r['sha']==h and r['input_sha']==a['input_sha']
        data.append({k:v for k,v in r.items() if k!='order'})
        v=bench.inspect(bench.parse(p),' '.join(map(str,r['order'])))
        assert v['cost']==r['optimum'] and v['status'] in ['ok','budget']
        if not a['timeout']:assert r['optimum']>=a['optimum'] and (r['timeout'] or r['optimum']==a['optimum'])
        assert r['lower']<=r['optimum']
        print(name,r['time'],r['nodes'],r['depth'],r['timeout'],r['optimum']-r['lower'],r['optimum']-a['optimum'],flush=True)
    if save:table(save,data)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--small',type=int)
    p.add_argument('--scan',action='store_true');p.add_argument('--save',type=Path);p.add_argument('--sec',type=float,default=2.)
    a=p.parse_args()
    if a.make:compile_tree()
    if a.scan:test_big(a.sec,a.save)
    if a.small:
        conflict.solve=test_tree
        small(a.small)
