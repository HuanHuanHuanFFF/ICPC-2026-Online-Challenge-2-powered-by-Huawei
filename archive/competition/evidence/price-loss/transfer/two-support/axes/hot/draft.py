"""Numerical diagnostics restricted to 21 prescribed physical patterns."""
from patterns import *
from importlib import reload
import contextlib
import io


def pulse_at(j,order):
    f=assign(j,order)
    import alternate_incidence,pulse,adapt
    for module in (alternate_incidence,pulse,adapt):
        reload(module)
    return f,pulse,adapt


def diagnose(j,order,target=3000):
    f,P,A=pulse_at(j,order)
    np=P.np
    log=io.StringIO()
    with contextlib.redirect_stdout(log):
        p=A.run(f"h{j}",steps=32,target=target)
    s=P.Pulse()
    q=np.maximum(np.rint(p),0)
    q[s.ng:]=np.rint(p[s.ng:]/100)*100
    for i in range(4):
        cut=s.eq[i].astype(bool)
        delta=round(s.target[i]-s.eq[i]@q)
        free=[a for a in range(s.n) if cut[a] and s.eq[:,a].sum()==1 and 0<q[a]<100000]
        free.sort(key=lambda a:((q[a]-p[a])*delta,a))
        step=(100 if i==3 else 1)*(1 if delta>0 else -1)
        if delta%step or len(free)<abs(delta//step):
            print(j,"round",i,delta,flush=True)
            return None
        for a in free[:abs(delta//step)]:
            q[a]+=step
    assert np.all(s.eq@q==s.target)
    ans=s.record(q)
    print(j,"margin",np.rint(ans[0]).astype(int),"bounds",min(q),max(q),flush=True)
    saved={}
    for arc,i in s.gidxi.items():
        g=int(q[i])
        r=int(q[s.ridxi[arc]])//100 if arc in s.ridxi else (0 if arc in P.ARCS[0] else 1000)
        if arc==(19,487):
            r-=207
        saved[arc]=(g,r)
    if min(ans[0])<50 or max(q)>100000:
        print(log.getvalue()[:500])
        return None
    return saved


if __name__=="__main__":
    for j in (0,11,20):
        diagnose(j,HEAT)
