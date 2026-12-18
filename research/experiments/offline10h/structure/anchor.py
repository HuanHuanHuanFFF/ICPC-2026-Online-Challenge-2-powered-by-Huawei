"""Replay the compact equality certificates without trusting the solver's primal objective."""
from trials import *
from run import loadtrace
from anchors import FAMILIES
def program(driver):
    s=parent()
    return s[:s.index('namespace Density')]+(HERE/'anchor.hpp').read_text()+'\n'+(HERE/driver).read_text()
def check(z,proof):
    meta,a,*duals=proof.splitlines()
    proofbit,k,m,C,H,E,wall=meta.split();C=int(C);H=int(H);E=int(E)
    order=np.asarray(list(map(int,a.split())))-1
    b=bench.score(z,order)
    assert b['status']=='ok' and (b['cost'],round(b['quality']*1000),round(b['E']*1000))==(C,H,E)
    assert len(duals)==int(m) and int(proofbit)==1
    cert=[tuple(map(int,r.split())) for r in duals]
    row=[i-1 for i,t,u,v in cert];slots=[t-1 for i,t,u,v in cert]
    q={i-1:u for i,t,u,v in cert};r={t-1:v for i,t,u,v in cert}
    # These six archived certificates have no precedence, no tightened window, and rank-one p.
    assert len(z.edges)==0 and np.ptp(z.p)==0
    assert row==list(np.flatnonzero(z.windows[:,0]!=z.windows[:,1]))
    assert slots==list(range(0,z.n,2))
    n=z.n
    for rank,t in enumerate(slots):
        a=int(order[t-1]) if t else None
        e=int(order[t+1])
        assert e==z.n//2+rank
        fO=sum(int(z.o[order[j]]) for j in range(1,t,2))
        fP=sum(int(z.p[order[j]]) for j in range(t+1,n,2))
        for i in row:
            assert z.windows[i,0]<=t<=z.windows[i,1]
            c=fO*int(z.p[i])+fP*int(z.o[i])+(rank+1)*int(z.p[i])*(int(z.o[row[0]])-int(z.o[i]))
            g=int(z.s[i,e]);risk=int(z.r[i,e])
            if t:g+=int(z.s[a,i]);risk+=int(z.r[a,i])
            w=H*(500000*c+risk*z.B)-500000*g*z.B
            assert q[i]+r[t]<=w
            if order[t]==i:assert q[i]+r[t]==w
    return dict(score=b['score'],passes=int(k),internal=float(wall),H=H,E=E,C=C)
def build():
    exe,meta=compile_program('anchor_small',program('anchor_check.cpp'))
    print(subprocess.check_output([str(exe)],timeout=12.,creationflags=PRIO).decode().strip())
    exe,meta=compile_program('anchor_main',program('anchor.cpp'))
    out=[]
    dest=HERE/'proofs';dest.mkdir(exist_ok=True)
    for r in readcsv(HERE/'anchors.csv'):
        p=fn(r['case']);assert sha(p)==r['input_sha']
        raw=p.read_bytes()+b'\n'+p.with_suffix('.witness').read_bytes()+b'\n'
        t=time.perf_counter()
        c=subprocess.Popen([str(exe)],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO)
        x,y=c.communicate(raw,timeout=3.)
        wall=time.perf_counter()-t;cpu,rss=telemetry(c)
        assert not c.returncode and not y
        proof=x.decode().replace('\r\n','\n')
        detail=check(bench.parse(p),proof)
        (dest/(r['kind']+'.txt')).write_bytes(proof.encode())
        out.append(dict(case=r['case'],**detail,cpu=cpu,wall=wall,peak=rss))
        print(out[-1])
    writecsv(HERE/'certified.csv',out)
    bad=b'3 1 303\n0 0 1 1\n0 0 1 1\n0 100 1 1\n0 50 0\n95 0 50\n0 95 0\n0 0 0\n0 0 0\n0 0 0\n0\n1 3\n2 2\n1 3\n1 2 3\n'
    res=subprocess.check_output([str(exe)],input=bad,timeout=1.,creationflags=PRIO).decode().splitlines()
    print('negative',res)
    assert res[0].startswith('0 1 ') and res[1]=='1 2 3'
    print('harness CPU',time.process_time())
def replay():
    table=readcsv(HERE/'certified.csv')
    for r in readcsv(HERE/'anchors.csv'):
        p=fn(r['case']);assert sha(p)==r['input_sha']
        v=check(bench.parse(p),(HERE/'proofs'/(r['kind']+'.txt')).read_text())
        expect=next(q for q in table if q['case']==r['case'])
        assert abs(float(expect['score'])-v['score'])<1.e-8
        print(r['kind'],v['score'])
if __name__=='__main__':
    if len(sys.argv)>1:replay()
    else:build()
