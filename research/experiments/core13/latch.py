"""Explore whether at least one first-class paid seam is needed to
carry a branch to a successful closure. Doesn't affect any legality rule."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import auto,raw,replace
from pack import packed,shorten
import argparse

def apply(s,place):
    if place=='orbit':
        s=replace(s,'struct Selector {','float latch;\nstruct Selector {')
        s=replace(s,'    Arc backup[N];','    latch=.65f;\n    Arc backup[N];')
        s=replace(s,'        for(int x=0;x<=n;++x)tab[x][old[x]]=backup[x];\n    }\n}',
                 '''        for(int x=0;x<=n;++x)tab[x][old[x]]=backup[x];
    }
    latch=0;
}''')
        scale='latch'
    else:scale='.65f'
    return replace(s,'''            double priority=gain+sel.discount*max(credit,max(b.credit,c.credit))
                            +sel.temperature*rolls[(sel.cursor++)&16383];''',r'''            float weak=max(credit,max(b.credit,c.credit));
            float anchor=min(credit,min(b.credit,c.credit));
            double priority=gain+sel.discount*weak-'''+scale+r'''*max(0.f,anchor-.17f)
                            +sel.temperature*rolls[(sel.cursor++)&16383];''')

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('--base',default='v17')
    p.add_argument('--where',default='orbit')
    a=p.parse_args()
    s=apply((auto/'solvers'/source_name(a.base)).read_text(encoding='utf8'),a.where)
    with (raw/f'{a.name}.cpp').open('xb')as f:f.write(s.encode())
    q=shorten(packed(s,a.name),0,True);print(len(q)+q.count(b'\n'))
