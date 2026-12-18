"""T92. Compare the compact direct scan against all singleton landing pairs."""
from junction import *
from qview import parent,P
import triad
DD=WORK/'crossing';DD.mkdir(exist_ok=True)
def header():return (HERE/'cross_lock.hpp').read_text()
def make():
    h=one(header(),'    if(a){','    report=o;\n    if(a){')
    s=parent().split('int main(){')[0]+'double report;\n'+h+'\n'+(HERE/'cross_test.cpp').read_text()
    return compile_cpp('crossCheck',s,('V213',P))
def micro():
    t,out,e=invoke([BIN/'crossCheck.exe'],HERE/'cross_test.cpp',timeout=90)
    assert t['exit']==0,(t,e)
    p=HERE/'evidence/t92-small.csv';p.write_bytes(out.replace(b'\r\n',b'\n'));r=read(p)
    print(len(r),*[sum(int(x[k]) for x in r) for k in ('all','legal','profitable','reported','admitted')],max(float(x['max_err']) for x in r),t['cpu'])
def run0(label,suite):
    observed=[];wins=[];times=[]
    for c in dev():
        z,h,a,meta=triad.subset(c,suite,1000)
        if not a:continue
        p=DD/(label+'.in')
        p.write_text(str(len(a))+'\n'+'\n'.join(' '.join(map(str,x))for x in a)+'\n')
        t,out,e=invoke([BIN/'crossCheck.exe'],run.inputfile(c),dict(CROSS_ROOT=str(p)),timeout=60)
        assert t['exit']==0,(t,e)
        times.append(dict(case=c,**t))
        for j,(x,line) in enumerate(zip(a,out.decode().splitlines(),strict=True)):
            bits=line.split();i,k=map(int,bits[:2]);val,score=map(float,bits[2:4]);y=list(map(int,bits[4:]))
            assert i==j;u=sol(z,x);v=sol(z,y)
            assert v and v[2]<=z.B and v[3]>=u[3]-1.e-10
            assert abs(math.log(v[0])-v[1]*.000002-v[2]/z.B-score)<1.e-9
            key,lag,target=meta[i]
            observed.append(dict(case=c,key=key,lag=lag,target=target,root=u[3],score=v[3],gain=v[3]-u[3],tangent=val,ns=k))
            if x!=y:
                assert abs(tangent(z,u,v)/(500000.*z.B)-val)<1.e-4
                wins.append(dict(case=c,key=key,input_sha=h,score=v[3],gain=v[3]-u[3],order=' '.join(map(str,y))))
    for name,table in [('time',times),('records',observed),('winners',wins)]:
        if table:write(HERE/'evidence'/(label+'-'+name+'.csv'),table)
    print(label,len(observed),len(wins),sum(x['gain'] for x in observed),np.quantile([x['ns']/1.e6 for x in observed],[0,.5,.9,1]))
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--test',action='store_true');a.add_argument('--suites',default='')
    p=a.parse_args()
    if p.make:make()
    if p.test:micro()
    for suite in p.suites.split(','):
        if suite:run0('t92'+suite,suite)
