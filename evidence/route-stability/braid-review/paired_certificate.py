"""Finite exclusions at n=244 and n=500, both paired-cell improvement examples."""
from pathlib import Path
from random import Random
from subprocess import run, Popen, PIPE
from tempfile import TemporaryDirectory
import argparse
import json
import os

from reverse import reverse,literal

HERE = Path(__file__).resolve().parent


def exclude(m,check):
    K,sigma,t,finish = {
        61: (1026,0,30, (4,8)),
        125:(4175,183,64,(5,11))
    }[m]
    M = m*m
    cap_product = M*K-(M-K-sigma)*(M-K-sigma+1)//2
    cap = max(z for z in range(K//2+1) if z*(K-z)<=cap_product)
    stages = []
    def narrow(q,p,floor,A,lam,cut,R,base):
        stage = dict(q=q,p=p,minimum=floor,A=A,lam=lam,cut=cut,R=R,base=base,results=[])
        stages.append(stage)
        while A>=floor:
            v,n = check(m,K,q,p,A-base,lam,cut,R,sigma)
            stage["results"].append(dict(A=A,bound=v,states=n))
            if v>=A:
                break
            A = v
        return A

    # F is the last index inspected to choose q; R=F-q.
    F = m//4 if m==61 else 30
    survivors = []
    for q in range(F+1):
        for p in range(cap//(t+1)+1):
            base = q*(m+1-2*q)+(t+1-q)*p
            if base>cap:
                continue
            high = narrow(q,p,base,cap,2,t,F-q,base)
            if high>=base:
                survivors.append((q,p,high))
    assert survivors==({61:[(0,0,29),(0,1,38),(0,2,62)],
                       125:[(0,0,68),(0,1,96),(0,2,164),(0,3,196)]}[m])
    final=[]
    for q,p,A in survivors:
        # u_1..u_{t+1} >= p. Above that floor at most slack units remain.
        slack = A-(t+1)*p
        cut = ({61:(30,38,38),125:(68,96,99,66)}[m])[p]
        lam,R = finish
        assert cut>=t and cut>=(A if not p else t+1+slack)
        assert R<=t and m-(p+slack)>=lam*R
        base = (t-R)*p
        v = narrow(0,0,(t+1)*p,A,lam,cut,R,base)
        assert v<(t+1)*p
        final.append(v)
    print(m,"K",K,"product",cap_product,"cap",cap,"survivors",survivors,"final",final,flush=True)
    return dict(m=m,K=K,sigma=sigma,product=cap_product,cap=cap,
                survivors=survivors,final=final,stages=stages)


def verify(check):
    # Finite two-sided inequalities at arbitrary surplus, compared directly.
    seed = 24070852
    rng = Random(seed)
    for _ in range(400):
        m = rng.randint(2,6)
        t = rng.randrange(m)
        q = rng.randrange(t+1)
        args = (m,rng.randrange(m*m+1),q,rng.randrange(m//2+1),
                rng.randrange(2*m+1),rng.randrange(1,m+1),t,rng.randrange(t-q+1),
                rng.randrange(m*m+1))
        assert reverse(*args)[0] == literal(*args)
    return dict(seed=seed,small=400,checks=[exclude(m,check) for m in (61,125)])


if __name__=="__main__":
    assert __debug__
    ap = argparse.ArgumentParser()
    ap.add_argument("--python",action="store_true")
    args = ap.parse_args()
    if args.python:
        report = verify(reverse)
    else:
        with TemporaryDirectory(dir=HERE,prefix="verify-") as tmp:
            assert Path(tmp).resolve().parent == HERE
            exe = Path(tmp)/("gate.exe" if os.name=="nt" else "gate")
            run([os.environ.get("CXX","g++"),"-std=c++17","-O2",
                 str(HERE/"finite_gate.cpp"),"-o",str(exe)],check=True)
            with Popen([str(exe)],stdin=PIPE,stdout=PIPE,text=True) as process:
                def compiled(m,K,q,p,free,lam,t,R,sigma):
                    assert (m,K,sigma) in ((61,1026,0),(125,4175,183))
                    print(m,q,p,free,lam,t,R,file=process.stdin,flush=True)
                    return tuple(map(int,process.stdout.readline().split()))
                report = verify(compiled)
                process.stdin.close()
                assert process.wait()==0
    raw = (json.dumps(report,indent=2)+"\n").encode()
    file = HERE/"paired-certificate.json"
    if file.is_file():
        assert file.read_bytes()==raw
    else:
        file.write_bytes(raw)
