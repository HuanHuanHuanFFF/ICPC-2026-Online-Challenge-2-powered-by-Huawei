import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import replace,raw,auto,header
from pack import packed,shorten
import argparse

def splice(s,where):
    s=replace(s,'namespace defect {',header('core13/slice.hpp')+'\nnamespace defect {')
    if where in ('end','both'):
        if 'void orbit(' in s:
            s=replace(s,'        int target=36;', '        Route anchor=cur;\n        int target=36;')
            s=replace(s,'        for(int x=0;x<=n;++x)tab[x][old[x]]=backup[x];',
                         '        slice::join(anchor,cur);\n        for(int x=0;x<=n;++x)tab[x][old[x]]=backup[x];')
        else:
            s=replace(s,'        bool broad=!rnd(3);','        Route anchor=cur;\n        bool broad=!rnd(3);')
            s=replace(s,'        for(int j=l;j<=r;++j)old[j].set(0);',
                       '        slice::join(anchor,cur);\n        for(int j=l;j<=r;++j)old[j].set(0);')
    if where in ('both','tide'):
        s=replace(s,'        int period=2*n;', '        Route anchor=cur;\n        int period=2*n;')
        s=replace(s,'        for(int j=0;j<=n;++j)old[j].set(0);',
                     '        if(!flex)slice::join(anchor,cur);\n        for(int j=0;j<=n;++j)old[j].set(0);')
    return s

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('--base',default='v14')
    p.add_argument('--where',default='both')
    p.add_argument('--compete',action='store_true')
    a=p.parse_args()
    if a.base=='vector':path=auto/'experiments/vector13/candidate.cpp'
    else:path=auto/'solvers'/source_name(a.base)
    s=splice(path.read_text(encoding='utf8'),a.where)
    s='// CF2291A - '+a.name.upper()+' - optimize a space-time section of the search\n'+s.split('\n',1)[1]
    dest=auto/'solvers'/source_name(a.name) if a.compete else raw/(a.name+'.cpp')
    with dest.open('xb')as f:f.write(s.encode())
    data=shorten(packed(s,a.name));print(len(data)+data.count(b'\n'))
