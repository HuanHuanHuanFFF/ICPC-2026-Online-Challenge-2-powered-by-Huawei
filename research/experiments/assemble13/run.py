"""Run the selected release/paired builds and their groups serially, from repo root."""
import sys,subprocess as sp
from pathlib import Path
here=Path(__file__).resolve().parent
b=here.parents[2]/'build/cf2291/assemble13'
def run(*cmd):
    sp.run(list(map(str,cmd)),check=True)
def compile(name,*flags):
    run('g++','-O3','-std=c++23',*flags,b/'candidate.cpp','-o',b/(name+'.exe'))
def bench(group,bin,regex='.',*args):
    run(sys.executable,here/'bench.py',group,bin,regex,*args)
run(sys.executable,here/'pack.py')
if 'release' in sys.argv:
    compile('release')
    bench('release','release')
if 'paired' in sys.argv:
    compile('gated','-DASSEMBLE_PAIRED','-DASSEMBLE_LOG','-DASSEMBLE_VERIFY')
    bench('gated1','gated','.','--paired',1234)
    bench('gated2','gated','cluster|corr|cost|mix|risk|sparse|wide','--paired',2468)
if 'rerun' in sys.argv:
    compile('release')
    bench('release2','release')
