"""Run from project root: python -B research/experiments/infeas13/bench.py v9
Use unique tags for different cpp builds. All runs sequential, including scoring."""

from pathlib import Path
from subprocess import run
import time, sys, os, re, csv

root=Path("build/cf2291")
b=root/"infeas13"
d=Path("research/experiments/infeas13")
families="chains dense fixed tight sparse small corr risk mix cluster cost wide".split()

def compile(exe):
    src=Path("research/solvers/CF2291A-Relay-Search-Astra-V9.cpp") if exe=="v9" else d/"test.cpp"
    env={**os.environ, "TEMP":str(b.resolve()), "TMP":str(b.resolve())}
    run(["g++","-std=c++23","-O3","-DNDEBUG",*(["-DWAIVER_VERIFY"] if exe.startswith("check") else []),str(src),"-o",str(b/(exe+".exe"))],check=True,env=env)

def score(infile,outfile):
    s=run([str(root/"score.exe"),str(infile),str(outfile)],capture_output=True,check=True,text=True).stdout
    assert "valid: yes" in s
    return float(re.search(r'points: ([\d.]+)',s).group(1))

def bench(exe,methods,files,start,tag=None):
    tag=tag or exe
    result={m:[] for m in methods}
    with open(b/(tag+".csv"),"w",newline="") as log:
        w=csv.writer(log)
        w.writerow(["file","start","method","initial","points","delta","solve","elapsed","extra"])
        for f in files:
            inp=(root if f.startswith("bench") else b)/(f+".in")
            init=b/(f+"."+start)
            initial=score(inp,init) if start!="-" else 0.
            for met in methods:
                out=b/(f+"."+tag+("."+met.replace(":","_") if met else ""))
                args=[str(b/(exe+".exe")),met,str(init)] if met else [str(b/(exe+".exe"))]
                with inp.open("rb") as fi,out.open("wb") as fo:
                    st=time.perf_counter()
                    proc=run(args,stdin=fi,stdout=fo,stderr=-1,check=True,timeout=40)
                    span=time.perf_counter()-st
                p=score(inp,out)
                extra=proc.stderr.decode('utf-8').strip()
                solve=extra.split()[0] if extra else "-"
                w.writerow([f,start,met,initial,p,p-initial,solve,span,extra])
                if len(files)*len(methods)<=17:
                    print(f"{f} {start} {met} {p:.5f} {p-initial:+.6f} {span:.3f} {extra}",flush=True)
                result[met].append(p-initial)
                log.flush()
    for k,v in result.items():print(k,len(v),sum(x>1e-7 for x in v),sum(v))

if __name__=="__main__":
    a=sys.argv[1:]
    exe=a[0]
    start=a[1] if len(a)>1 else "-"
    methods=a[2].split(",") if len(a)>2 else [""]
    fs=a[3].split(",") if len(a)>3 and a[3]!="-" else families
    ids=a[4] if len(a)>4 else "012"
    if fs==["iso"]:
        files=[f"iso{n}d{d}s{i}" for n,d in ((24,2),(24,4),(48,2),(48,4),(48,8),(80,4)) for i in ids]
    elif fs==["var"]:
        files=[f"var{n}s{i}" for n in (48,72,104) for i in ids]
    else:files=[f"bench{i}-{s}" for s in fs for i in ids] if ids!="-" else fs
    if "=" in exe:tag,exe=exe.split("=")
    else:tag=exe;compile(exe)
    if methods!=["-"]:
        bench(exe,methods,files,start,tag)
        if len(files)*len(methods)>17:
            run([sys.executable,"-B",str(d/"report.py"),tag],check=True)
