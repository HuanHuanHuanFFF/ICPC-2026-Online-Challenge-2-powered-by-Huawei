import os,sys,time,subprocess as sub, pathlib as p,ctypes as ct,ctypes.wintypes as wt

base=p.Path("build/cf2291")
root=base/"blank13"
os.environ["TMP"]=os.environ["TEMP"]=os.environ["TMPDIR"]=str(root.absolute())
class Stat(ct.Structure):
    _fields_=[("cb",wt.DWORD),("err",wt.DWORD)]+[(s,ct.c_size_t) for s in ("peak","working","ap","a","bp","b","c","d")]
def run(exe,tag,pat,*args):
    cwd=root/tag
    cwd.mkdir(exist_ok=True)
    fs=sorted(base.glob(f"bench{pat}.in"))
    if not fs and ',' in pat:
        fs=[base/f"bench{x}.in" for x in pat.split(',')]
    scores=[]
    with open(cwd/"results.tsv","w") as tab:
        print("id\tpoints\tseconds\tpeakKB\tvalid",file=tab)
        for path in fs:
            nm=path.stem[5:]
            dest=cwd/(nm+".out")
            with open(path,"rb") as f,open(dest,"wb") as g,open(cwd/(nm+".log"),"wb") as h:
                t0=time.perf_counter()
                arg=[x.replace("%",nm) for x in args]
                c=sub.Popen([root/(exe+".exe")]+arg,stdin=f,stdout=g,stderr=h)
                try:
                    rc=c.wait(5)
                except sub.TimeoutExpired:
                    c.kill(); c.wait();rc=-1
                dt=time.perf_counter()-t0
                m=Stat();m.cb=ct.sizeof(m)
                ct.windll.psapi.GetProcessMemoryInfo(wt.HANDLE(int(c._handle)),ct.byref(m),m.cb)
            raw=sub.run([base/"score.exe",path,dest],capture_output=True).stdout.decode().strip()
            (cwd/(nm+".score")).write_text(raw+"\n")
            sc=float(raw.splitlines()[-1].split()[-1]) if not rc and "valid: yes" in raw else 0
            scores.append(sc)
            print(nm,sc,round(dt,4),m.peak//1024,not rc and "valid: yes" in raw,sep="\t",file=tab,flush=True)
            print(nm,sc,round(dt,4),m.peak//1024,flush=True)
    print(tag,sum(scores),len(scores))
if __name__=="__main__":run(*sys.argv[1:])
