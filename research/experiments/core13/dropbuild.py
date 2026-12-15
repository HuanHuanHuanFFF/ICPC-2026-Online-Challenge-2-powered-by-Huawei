"""Move the route-conditioned dual credits into the fast full solver."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import auto,raw,header,replace
from pack import packed,shorten
import argparse

def change(s,period):
    extra=header('core13/liquid.hpp')
    extra=extra[:extra.index('int market;')]+'''void rescale(int style){
'''+extra[extra.index('    static float a[N][N];'):]
    extra=replace(extra,'double temp=market==2?.06:market==3?.24:.125;','double temp=.125;')
    extra=replace(extra,'double cost=market==5||market==6||market==8?1.:0.;','double cost=1.;')
    extra=replace(extra,'double local=market==4?0.:market==7?.020:style?.0016:.0065;',
                  'double local=style?.0016:.0065;')
    extra=extra[:extra.index('    float fraction')]+'''    for(int x=0;x<=n;++x)for(int y=0;y<=n;++y){
        Arc &e=tab[x][y];
        e.credit=max(0.,row[x]+col[y]-e.value);
    }
}
'''
    s=replace(s,'void orbit(double until,int width) {',extra+'\nvoid orbit(double until,int width) {')
    s=replace(s,'    Arc backup[N];','    int counter=0;\n    Arc backup[N];')
    s=replace(s,'        int target=36;',f'        if(counter++%{period}==0)rescale(lens::style);\n        int target=36;')
    return s

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('--period',type=int,default=15)
    p.add_argument('--base',default='v16')
    p.add_argument('--compete',action='store_true')
    a=p.parse_args()
    s=change((auto/'solvers'/source_name(a.base)).read_text(encoding='utf8'),a.period)
    dst=auto/'solvers'/source_name(a.name) if a.compete else raw/(a.name+'.cpp')
    if a.compete:
        s='// CF2291A - '+a.name.upper()+' - transport-aware entropic endpoint credits\n'+s.split('\n',1)[1]
    with dst.open('xb') as f:f.write(s.encode())
    d=shorten(packed(s,a.name));print(len(d)+d.count(b'\n'))
