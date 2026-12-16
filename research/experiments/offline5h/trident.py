"""Use a price step as a three-way separator. Exact solver below uses no hidden order."""
from stairs import *
import stairs
def split():
    raw=header()
    raw=one(raw,'int x=0,y=0;bool bad=false;', 'int x=0,y=0;bool bad=false;const Arc *pick=nullptr;')
    raw=one(raw,'bestCut=key,x=i,y=j,bad=diff>0;','bestCut=key,x=i,y=j,bad=diff>0,pick=&e;')
    st=raw.index('    // Two disjoint children.')
    en=raw.index('        ++ways;',st)
    return raw[:st]+r'''    int a=pos[x],b=pos[y],t=0;
    I w=-1;
    for(int j=bad?b:a+1;j<=(bad?a:b-1);j++){
        if(r[x]<j&&l[y]>j)continue;
        I v0=pick->F[j]-pick->F[j-1];
        if(v0>w||(v0==w&&abs(2*j-a-b)<abs(2*t-a-b)))t=j,w=v0;
    }
    assert(t);
    for(int s=0;s<3;s++){
        int pass=s<2?(s^(a+b>2*t)):2;
        auto w=make_unique<State>(*this);
        if(pass!=1)w->r[x]=min(r[x],t-1);
        if(pass!=0)w->l[y]=max(l[y],t+1);
        if(!pass)w->r[y]=min(r[y],t);
        if(pass==1)w->l[x]=max(l[x],t);
''' + raw[en:]
def make_test():
    old=(build.SRC/'stairs.cpp').read_text()
    z=one(old,header(),split())
    p=build.SRC/'r26t.cpp';p.write_bytes(z.encode())
    build.compile_solver('r26t',p,build.PARENTS['AL262'])
def test(raw,sec=2,style=2):
    pr=subprocess.run([str(BIN/'r26t.exe')],input=raw,timeout=sec+5,capture_output=True,creationflags=PRIO,
        env=dict(os.environ,CONFLICT_SECONDS=str(sec),PS_STYLE=str(style)))
    if pr.returncode:raise ValueError((pr.returncode,pr.stdout[:100],pr.stderr[:400]))
    t,z=pr.stdout.decode().splitlines();u=t.split()
    a=dict(zip('optimum lower nodes splits depth leaves timeout'.split(),map(int,u[:-1])))
    b=dict(zip('initial_lb calls relaxed updates'.split(),map(int,pr.stderr.split())))
    assert b['relaxed']<=b['initial_lb']<=a['lower']<=a['optimum']
    return dict(**a,**b,time=float(u[-1]),order=list(map(int,z.split())))
def roots():
    for a in map(json.loads,COLD.read_text().splitlines()):
        if not a['complete']:
            old=json.loads((WORK/'steps32.0'/(a['case']+'-2.json')).read_text())
            assert not old['timeout']
            a=dict(a,B=old['optimum'],order=old['order'],complete=True)
        yield a
def assess(sec,save):
    data=[]
    for a in roots():
        name=a['case'];z=test(casefile(name).read_bytes(),sec)
        assert z['lower']<=a['B']<=z['optimum'] and (z['timeout'] or z['optimum']==a['B'])
        q=bench.inspect(bench.parse(casefile(name)),' '.join(map(str,z['order'])))
        assert q['cost']==z['optimum']
        data.append(dict(case=name,Bmin=a['B'],**{k:v for k,v in z.items() if k!='order'}))
        print(name,z['time'],z['nodes'],z['timeout'],z['optimum']-a['B'],flush=True)
    if save:table(save,data)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--small',type=int)
    p.add_argument('--scan',action='store_true');p.add_argument('--save',type=Path);p.add_argument('--sec',type=float,default=1.4)
    a=p.parse_args()
    if a.make:make_test()
    if a.scan:assess(a.sec,a.save)
    if a.small:conflict.solve=test;small(a.small)
