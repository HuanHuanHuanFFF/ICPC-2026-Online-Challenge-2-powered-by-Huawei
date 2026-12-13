"""Single alternating-circuit certificate. Only write in the experiment build folder."""
from pathlib import Path
import os
import subprocess as sp
import sys

base = Path("build/cf2291")
dst = base / "blankE13"
target = dst / "barrier"
target.mkdir(exist_ok=True)
exe = dst / ((sys.argv[1] if len(sys.argv)>1 else "e13")+".exe")
for k in (17, 25, 27, 33):
    n = 180
    cuts = [20+4*i for i in range(k)]
    nxt = {cuts[i]:cuts[(i+1)%k]+1 for i in range(k)}
    opt = [1]
    while opt[-1] != n:
        opt.append(nxt.get(opt[-1],opt[-1]+1))
    assert sorted(opt)==list(range(1,n+1))
    stem = target / str(k)
    inp = stem.with_suffix(".in")
    init = stem.with_suffix(".warm")
    ref = stem.with_suffix(".opt")
    init.write_text(" ".join(map(str,range(1,n+1)))+"\n")
    ref.write_text(" ".join(map(str,opt))+"\n")
    with inp.open("w") as f:
        print(n,1,100000000,file=f)
        for i in range(n):
            print(50,1,1,1,file=f)
        for i in range(1,n+1):
            print(*(70 if i+1==j else 72 if nxt.get(i)==j else 0 for j in range(1,n+1)),file=f)
        for i in range(n):
            print(*([0]*n),file=f)
        print(n,file=f)
        for j in range(2,n+1):
            print(1,j,file=f)
        print(n-1,n,file=f)
        print(1,1,file=f)
        for i in range(n-2):
            print(1,n,file=f)
        print(n,n,file=f)

    def score(path):
        raw=sp.check_output([base / "score.exe",inp,path],text=True)
        assert "valid: yes" in raw
        return raw
    initial, expected=score(init),score(ref)
    print(f"k={k} initial {initial.split()[-1]} optimum {expected.split()[-1]}")
    for dep in (1,12,(k-1)//2):
        out=stem.with_suffix(f".d{dep}.out")
        with inp.open("rb") as fi, out.open("wb") as fo:
            task=sp.run([exe,init,"2"],stdin=fi,stdout=fo,stderr=sp.PIPE,check=True,text=True,
                        env=dict(os.environ,DEP=str(dep),EP="1",TRACE="1",PACK="0"))
        actual=score(out)
        out.with_suffix(".log").write_text(task.stderr+"\nInitial:\n"+initial+"\nCertified:\n"+expected+"\nOutput:\n"+actual)
        assert actual in [initial,expected]
        print("  depth",dep,"=>",actual.split()[-1])
