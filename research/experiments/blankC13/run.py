"""Sequential local driver. Invoke from repository root with python -B."""
import os, argparse, subprocess as sp, csv, time, ctypes
from pathlib import Path

src=Path("research/experiments/blankC13")
base=Path("build/cf2291")
out=base/"blankC13"
out.mkdir(parents=True,exist_ok=True)
ap=argparse.ArgumentParser()
ap.add_argument("stages",nargs="+",help="name:seconds:mode:seed or name (submission build)")
ap.add_argument("--set",default="0",choices=["0","1","01"])
ap.add_argument("--audit",action="store_true",help="check all incumbents")
ap.add_argument("--only",default="")
ap.add_argument("--old",default="",help="use a snapshot under build/cf2291/blankC13")
args=ap.parse_args()

def safename(s):
    if not s or not s.replace("-","").replace("_","").isalnum(): raise ValueError(s)
    return s
def peak_kib(proc):
    if os.name!="nt": return ""
    class ProcessMemoryCounters(ctypes.Structure):
        _fields_=[("size",ctypes.c_uint32),("faults",ctypes.c_uint32),("values",ctypes.c_size_t*8)]
    data=ProcessMemoryCounters()
    data.size=ctypes.sizeof(data)
    ok=ctypes.windll.kernel32.K32GetProcessMemoryInfo(ctypes.c_void_p(int(proc._handle)),ctypes.byref(data),data.size)
    return data.values[0]//1024 if ok else ""
source=out/safename(args.old)/"candidate.cpp" if args.old else src/"candidate.cpp"
snapshot=source.read_bytes()
for stage in args.stages:
    name,*opt=stage.split(":")
    dst=out/safename(name)
    dst.mkdir(exist_ok=True)
    exe=dst/"solve.exe"
    (dst/"candidate.cpp").write_bytes(snapshot)
    cc=["g++","-std=c++23","-O3","-Wall","-Wextra"]
    if opt: cc+=["-DLOCAL"]
    if args.audit: cc+=["-DAUDIT","-D_GLIBCXX_ASSERTIONS"]
    cmd=cc+[str(dst/"candidate.cpp"),"-o",str(exe)]
    (dst/"run.txt").write_text(" ".join(cmd)+"\n"+" ".join([str(exe),*opt])+"\n")
    sp.run(cmd,env={**os.environ,**{k:str(out.resolve()) for k in ("TMP","TEMP","TMPDIR")}},check=True)
    points=[]
    with open(dst/"results.csv","w",newline="") as f:
        wr=csv.writer(f)
        wr.writerow(["case","points","seconds","valid","cost","gain","risk","reason","peak_kib"])
        for group in args.set:
            for p in sorted(base.glob("bench"+group+"-*.in")):
                key=p.stem
                if args.only and key.partition("-")[2] not in args.only.split(","):continue
                path=dst/(key+".out")
                with p.open("rb") as inp,path.open("wb") as o,(dst/(key+".log")).open("wb") as log:
                    start=time.perf_counter()
                    with sp.Popen([exe,*opt],stdin=inp,stdout=o,stderr=log) as proc:
                        try:rc=proc.wait(timeout=20)
                        except sp.TimeoutExpired:
                            proc.kill()
                            raise
                        wall=time.perf_counter()-start
                        if rc:raise sp.CalledProcessError(rc,proc.args)
                        peak=peak_kib(proc)
                ans=sp.run([base/"score.exe",p,path],stdout=sp.PIPE,text=True)
                (dst/(key+".score")).write_text(ans.stdout)
                v=dict(line.split(": ",1) for line in ans.stdout.splitlines() if ": " in line)
                wr.writerow([key,v["points"],round(wall,4),v["valid"],v.get("cost"),v.get("gain"),v.get("risk"),v.get("reason"),peak])
                f.flush()
                points.append(float(v["points"]))
                print(f"{name} {key:17} {points[-1]:.6f} {wall:.3f}s {v.get('reason','')}",flush=True)
    print(name,"mean",sum(points)/len(points),flush=True)
