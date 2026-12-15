"""Run sequentially. The only shared inputs are V9 and public official scorer."""
from subprocess import run
from pathlib import Path
import sys
d=Path("research/experiments/infeas13")
def py(name,*args):
    run([sys.executable,"-B",str(d/(name+".py")),*args],check=True)
py("traps","final","candidate")
py("traps","var")
py("wire")
py("bench","checkpoint=prefix","-","","var","0123")
py("bench","paired=final","checkpoint","candidate:75,newtail:600,tail:600","var","0123")
py("bench","smoke=integrated","-","","iso48d8s0,var72s0,var104s3","-")
