"""Separate non-broad, mobile trajectories. Preserve the rest of V16."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import auto,raw,replace
from pack import packed,shorten
import argparse

def main(s,profile):
    s=replace(s,'    double end = until(mix);',r'''    bool broad=open>.85 && chainPath::chains.size()>.55*n;
    bool mobile=!tight&&!broad&&chainPath::chains.size()>.15*n;
    for(int i=1;i<=n;++i)if(lo[i]==hi[i]&&lo[i]>1&&hi[i]<n) mobile=false;
    if(mobile){
        mix='''+('.78*mix;' if profile==2 else '(.69-open*.11)*.63*policy.pivotShare;')+r'''
        routeEnd=.84;
    }
    double end = until(mix);''')
    s=replace(s,'    bool broad=open>.85 && chainPath::chains.size()>.55*n;\n    // Keep','    // Keep')
    s=replace(s,'    else if(pins || chainPath::chains.size()<=.15*n){',
                '    else if(pins || !broad){')
    s=replace(s,'descend<true>(h,int(5+15*t),radius,discount',
              'descend<true>(h,int(5+15*t),!width&&!flex&&cap?min(11,radius):radius,discount')
    s=replace(s,'void tide(double until,int width) {','bool cap;\nvoid tide(double until,int width) {')
    s=replace(s,'        routeEnd=.84;', '        routeEnd=.84;defect::cap=true;')
    if profile==1:
        s=replace(s,'bool combine=chainPath::chains.size()>.15*n;',
                    'bool combine=chainPath::chains.size()>.15*n&&!defect::cap;')
    return s

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('--mode',type=int,default=1)
    p.add_argument('--compete',action='store_true')
    a=p.parse_args()
    s=main((auto/'solvers'/'CF2291A-Relay-Search-Astra-V16.cpp').read_text(encoding='utf8'),a.mode)
    s='// CF2291A - '+a.name.upper()+' - conditioned mixed annealing\n'+s.split('\n',1)[1]
    dest=auto/'solvers'/source_name(a.name) if a.compete else raw/(a.name+'.cpp')
    with dest.open('xb')as f:f.write(s.encode())
    data=shorten(packed(s,a.name));print(len(data)+data.count(b'\n'))
