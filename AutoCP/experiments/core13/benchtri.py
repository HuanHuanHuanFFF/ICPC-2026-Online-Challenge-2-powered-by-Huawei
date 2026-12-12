from probe import work,root,build
import subprocess as sp
from pathlib import Path
exe=root/'testtri.exe'
sp.run(['g++','-std=gnu++23','-O2','-fno-strict-aliasing','-D_GLIBCXX_ASSERTIONS',work/'testtri.cpp','-o',exe],check=True)
with (root/'tri.csv').open('x') as out:
    out.write('name,count,equal,errors,worst,original,trial,speedup,checksum\n')
    for p in sorted(root.glob('*.base.out')):
        name=p.name.split('.')[0]
        r=sp.run([exe,p],stdin=(build/(name+'.in')).open('rb'),timeout=60,capture_output=True)
        row=name+','+r.stdout.decode().strip()
        print(row)
        out.write(row+'\n')
        out.flush()
        if r.returncode:print('return',r.returncode,r.stderr[:200])
