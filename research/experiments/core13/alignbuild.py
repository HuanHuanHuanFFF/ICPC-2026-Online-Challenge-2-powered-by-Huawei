"""Price only the arcs on selected chains, then amortize over the whole run."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import auto,replace,raw
from alignlab import price
from pack import packed
import argparse

def build(mode=2,cover=.4,base='v13'):
    s=price((auto/'solvers'/source_name(base)).read_text(encoding='utf8'))
    s=replace(s,'int style=0;',f'constexpr int style={mode};\nextern int groups;')
    s=replace(s,'        int m=aligncost::style;',f'        if(aligncost::groups<={cover}*n){{\n        int m=aligncost::style;')
    s=replace(s,'            charge[x][y]+=adjust;loss[x][y]+=adjust;',
              '            charge[x][y]+=adjust;loss[x][y]+=adjust;\n        }')
    return s

if __name__=='__main__':
    a=argparse.ArgumentParser()
    a.add_argument('name')
    a.add_argument('--mode',type=int,default=2)
    a.add_argument('--cover',type=float,default=.4)
    a.add_argument('--base',default='v13')
    p=a.parse_args()
    s=build(p.mode,p.cover,p.base)
    with (raw/(p.name+'.cpp')).open('x',encoding='utf8')as f:f.write(s)
    print(len(packed(s,p.name)))
