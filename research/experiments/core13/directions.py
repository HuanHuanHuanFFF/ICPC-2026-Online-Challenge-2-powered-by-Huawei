"""Bring the incoming/outgoing grid separation from B6 into V17's
streamed cut-line primitives. Preserve the price and acceptance controller."""
from assemble import replace,auto,raw
from pack import shorten,packed
from pathlib import Path
import sys
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
import argparse,hashlib

def graft(s,scheme):
    a=(raw.parent/'relay13/candidateB6.cpp').read_bytes()
    assert hashlib.sha256(a).hexdigest()=='a8641597d5fe7ae8e9ac94368a5bf343933ee5a32a3fe442d6541889e1bf8383'
    b=a.decode('utf8').replace('\r\n','\n')
    zone=b[b.index('namespace zone {'):b.index('template<bool tilted=false>',b.index('namespace zone {'))]
    zone=replace(zone,'Selector<true>&','Selector&')
    zone=replace(zone,'compass::draw[','rolls[')
    zone=replace(zone,'lens::complete(p,q,width,take);',
                        'auto line=take.line(p,q,true);\n            lens::complete(p,q,width,line);')
    s=replace(s,'template<bool tilted=false>',zone+'template<bool tilted=false>')
    weight={1:6,2:4,3:2}[scheme]
    s=replace(s,'    int style=lens::style;',f'''    int style=lens::style;
    if(style==1&&rnd(6)<{weight})style=2;''')
    s=replace(s,'        if(style==1){','''        if(style==2){
            neighbors(node.h,4,take);
            zone::radial(node.h,take);
        }else if(style==1){''')
    return s
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('--mode',type=int,default=2)
    p.add_argument('--base',default='v17')
    p.add_argument('--compete',action='store_true')
    a=p.parse_args()
    s=graft((auto/'solvers'/source_name(a.base)).read_text(encoding='utf8'),a.mode)
    s='// CF2291A - '+a.name.upper()+' - directional arc competition\n'+s.split('\n',1)[1]
    dst=auto/'solvers'/source_name(a.name) if a.compete else raw/(a.name+'.cpp')
    with dst.open('xb')as f:f.write(s.encode())
    q=shorten(packed(s,a.name),0,True,True);print(len(q)+q.count(b'\n'))
