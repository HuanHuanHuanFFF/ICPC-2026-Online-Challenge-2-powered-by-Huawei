from pathlib import Path
import subprocess as sp,sys
root=Path("build/cf2291/blank13")
src=Path(__file__).parent
resume="resume" in sys.argv
with (root/"verification.txt").open("a" if resume else "w") as f:
    def run(*args):
        result=sp.run(list(args),capture_output=True,text=True,timeout=50)
        text=result.stdout+result.stderr
        print(text,end="",file=f,flush=True)
        print(text,end="",flush=True)
        result.check_returncode()
    if not resume:run(sys.executable,"-B",src/"samples.py")
    run(sys.executable,"-B",src/"build.py","check","verify")
    run(root/"verify.exe")
