"""R26 whole-assignment forced slot messages. Style 1 uses reduced costs, 2 full paths."""
from ranktree import *
from tree_cases import COLD
import ranktree
def header():
    raw=augment()
    raw=one(raw,'    void search(int depth);',body()[body().index('    void penalties('):body().index('    void search(int depth);')]+'    void search(int depth);')
    raw=one(raw,'struct Arc{int x,y; I val=0;};','int style,calls;I before;struct Arc{int x,y;I val=0;vector<I> F;};')
    raw=one(raw,'c+=z.U[i]+z.V0[i];','c+=a[z.col[i]][i];')
    raw=one(raw,'void run(State& z,int limit){',(HERE/'stairs.hpp').read_text()+'\nvoid run(State& z,int limit){')
    raw=raw.replace('for(auto e:edges)','for(auto& e:edges)')
    raw=one(raw,'Price::run(*z,6);first=Price::lower;', 'Price::run(*z,6);Price::steps(*z);first=Price::lower;')
    raw=one(raw,'int need=max(0,l[j]-r[i]-1),diff=pos[i]+1-pos[j];', 'I need=max(0LL,e.F[l[j]-1]-e.F[r[i]]);int diff=pos[i]+1-pos[j];')
    raw=one(raw,'lb+=e.val*need;', 'lb+=need;')
    return one(raw,'e.val*(-diff-need)','e.F[pos[j]-1]-e.F[pos[i]]-need')
def build_stairs():
    raw=one((build.SRC/'r23.cpp').read_text(),body(),header())
    raw=one(raw,'int main(){','int main(){Sweep::RankCut::Price::style=atoi(getenv("PS_STYLE"));')
    raw=one(raw,'RankCut::run(end,-1);','RankCut::run(end,-1);')
    raw=one(raw,'using namespace Sweep::RankCut;',r'''using namespace Sweep::RankCut;
    fprintf(stderr,"%lld %d %lld %d\n",Price::before,Price::calls,Price::initial,Price::updates);''')
    src=build.SRC/'stairs.cpp';src.write_bytes(raw.encode())
    build.compile_solver('stairs',src,build.PARENTS['AL262'])
def probe(raw,sec=2,style=2):
    pr=subprocess.run([str(BIN/'stairs.exe')],input=raw,timeout=sec+5,capture_output=True,creationflags=PRIO,
        env=dict(os.environ,CONFLICT_SECONDS=str(sec),PS_STYLE=str(style)))
    if pr.returncode:raise ValueError((pr.returncode,pr.stdout[:100],pr.stderr[:400]))
    t,z=pr.stdout.decode().splitlines();u=t.split()
    a=dict(zip('optimum lower nodes splits depth leaves timeout'.split(),map(int,u[:-1])))
    b=dict(zip('initial_lb calls relaxed updates'.split(),map(int,pr.stderr.split())))
    assert b['relaxed']<=b['initial_lb']<=a['lower']<=a['optimum']
    return dict(**a,**b,time=float(u[-1]),order=list(map(int,z.split())))
def big(sec,styles,save=None,rare=False):
    rows=list(map(json.loads,COLD.read_text().splitlines()))
    if rare:rows=[r for r in rows if r['seconds']>.25]
    data=[]
    folder=WORK/('steps'+str(sec));folder.mkdir(exist_ok=True)
    r=random.Random(47577)
    for info in rows:
        opts=styles[:];r.shuffle(opts)
        name=info['case'];file=casefile(name);raw=file.read_bytes();z=bench.parse(file)
        for style in opts:
            dest=folder/(name+'-'+str(style)+'.json')
            if not dest.exists():
                a=probe(raw,sec,style)
                dump(dest,dict(case=name,style=style,exe_sha=sha(BIN/'stairs.exe'),input_sha=sha(file),B=info['B'],**a))
            a=json.loads(dest.read_text())
            assert a['exe_sha']==sha(BIN/'stairs.exe') and a['input_sha']==info['sha256']
            v=bench.inspect(z,' '.join(map(str,a['order'])))
            assert v['cost']==a['optimum'] and v['status'] in ['ok','budget']
            if info['complete']:assert a['optimum']>=info['B'] and (a['timeout'] or a['optimum']==info['B'])
            assert a['lower']<=info['B']
            print(name,style,a['time'],a['calls'],a['nodes'],a['timeout'],a['lower']-a['initial_lb'],a['optimum']-info['B'],flush=True)
            data.append({k:v for k,v in a.items() if k!='order'})
    if save:table(save,data)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--small',type=int)
    p.add_argument('--scan',action='store_true');p.add_argument('--save',type=Path);p.add_argument('--sec',type=float,default=1.4)
    p.add_argument('--styles',default='0,1,2');p.add_argument('--rare',action='store_true')
    a=p.parse_args()
    if a.make:build_stairs()
    if a.scan:big(a.sec,list(map(int,a.styles.split(','))),a.save,a.rare)
    if a.small:
        conflict.solve=probe
        small(a.small)
