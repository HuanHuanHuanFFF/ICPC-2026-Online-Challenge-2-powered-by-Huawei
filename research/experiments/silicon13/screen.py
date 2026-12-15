"""Local-only parameter sweep: same binary, same seed and wall clock."""
from times import *
def tune(s,k=None):
    def c(id,x,y):
        if k is None:return f'(option=={id}?({x}):({y}))'
        return x if k==id else y
    if k is None:
        s=one(s,'using namespace std;','using namespace std;\nstatic int option;')
        s=one(s,'int main(int argc,char **argv) {','int main(int argc,char **argv) {\n    option=atoi(argv[3]);')
    s=one(s,'int target=36;', 'int target='+c(1,'20',c(2,'57','36'))+';')
    s=one(s,'draw(j,r,v>=16 && rnd(2)?5:r);','draw(j,r,'+c(3,'min(6,r)','v>=16 && rnd(2)?5:r')+');')
    s=one(s,'if(!width&&extent>0&&at%4)extent=min(4,extent);',
        'if(!width&&extent>0&&at%'+c(4,'8','4')+')extent=min('+c(4,'2','4')+',extent);')
    s=one(s,'int(7+14*t)','int('+c(5,'12+18*t','7+14*t')+')')
    s=one(s,'int radius=!width&&v<4?-1-rnd(5):11;', 'int radius=!width&&v<4?-1-rnd(5):'+c(4,'9','11')+';')
    s=one(s,'double mix=(tight?.58:policy.pivotShare)*routeEnd;',
          'double mix=(tight?.58:'+c(6,'policy.pivotShare*.7','policy.pivotShare')+')*routeEnd;')
    s=one(s,'if(counter++%15==0)rescale(lens::style);',
          'if(counter++%'+c(7,'5','15')+'==0)rescale(lens::style);')
    return s
def run(label,kind,seconds,seeds,names):
    with (here/(label+'.csv')).open('x',newline='') as f:
        import threading
        lock=threading.Lock()
        w=csv.writer(f);w.writerow('case seed build slot budget_s wall_s valid cost gain risk score sha256 reason exit'.split())
        def task(item):
            i,j,g,seed=item
            order=names[:]
            random.Random(233+i).shuffle(order)
            if j%2:order.reverse()
            for idx,k in enumerate(order):
                out=d/'test'/f'{label}-{g.stem}-{seed}-{k}.ans'
                with out.open('wb')as dest,g.open('rb')as src:
                    begin=time.perf_counter()
                    sp.run([d/'params.exe',str(seed),'0',str(k)],stdin=src,stdout=dest,env=dict(os.environ,LIMIT=str(seconds)),timeout=5.1,check=True)
                    wall=time.perf_counter()-begin
                a=dict(l.split(': ',1) for l in sp.check_output([d/'scorer.exe',g,out],text=True).splitlines())
                assert wall<5 and a['valid']=='yes'
                row=[g.stem,seed,str(k),idx,seconds,round(wall,6),1,a['cost'],a['gain'],a['risk'],a['points'],hashlib.sha256(out.read_bytes()).hexdigest(),'',0]
                with lock:w.writerow(row);f.flush()
            print(g.stem,seed,flush=True)
        tasks=[(i,j,g,s) for j,s in enumerate(seeds) for i,g in enumerate(bank(kind))]
        with cf.ThreadPoolExecutor(4) as pool:list(pool.map(task,tasks))
    summary(label,'0')
if __name__=='__main__':
    if sys.argv[1]=='build':
        build(tune(harness(variant('perfisa'))),'params')
    else:
        label,kind,t,seeds,*options=sys.argv[1:]
        run(label,kind,float(t),[int(x) for x in seeds.split(',')],[int(x)for x in options])
