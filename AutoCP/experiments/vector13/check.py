"""Compare all offered local rotations with brute force on synthetic legal DAG routes."""
from run import lab, src, text, variant, compile_cpp, flags
import subprocess as sp
import sys

tag = sys.argv[1] if len(sys.argv)>1 else 'candidate'
unit = lab / f'check_{tag}.cpp'
exe = unit.with_suffix('.exe')
s = variant(tag)
unit.write_text(s[:s.index('void optimizeRoute()')]+text(src/'check.hpp'),encoding='utf8')
compile_cpp(unit,exe)
sp.run([exe],check=True,**flags)
