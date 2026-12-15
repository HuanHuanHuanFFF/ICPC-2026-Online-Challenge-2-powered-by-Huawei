import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import replace,raw,auto
from pack import packed,shorten
from flight import wings
import argparse

def build(version,ratio,cap,retro,joint=False):
    s=wings((auto/'solvers'/source_name(version)).read_text(encoding='utf8'))
    s=replace(s,'    double end = until(mix);','''    bool fly=!tight && n>=80 && !policy.bridgeWidth
             && !(open>.85&&chainPath::chains.size()>.55*n)
             && double(budget-best.cost)/budget>max(5*edgeScale,n*costScale);
    if(fly){
        defect::compass::init();
        defect::fastMode=true;
        defect::capMode='''+('true'if cap else 'false')+''';
        if('''+str(float(ratio))+'''>0){
            mix=(.69-open*.11)*policy.pivotShare*'''+str(float(ratio))+''';
            routeEnd=.84;
        }
    }
    double end = until(mix);''')
    if retro:
        s=replace(s,'if(!tight && !pins) twin::run(end);','if(!fly && !tight && !pins) twin::run(end);')
    if joint:
        assert version=='v14'
        s=replace(s,'    bool fly=!tight && n>=80 && !policy.bridgeWidth\n             && !(open>.85&&chainPath::chains.size()>.55*n)',
                     '    bool fly=!tight && n>=80 && !policy.bridgeWidth')
        s=replace(s,'        defect::fastMode=true;','        defect::fastMode=!(open>.85&&chainPath::chains.size()>.55*n);')
        s=replace(s,'mix=(.69-open*.11)*policy.pivotShare*'+str(float(ratio))+';',
                     'mix*='+str(float(ratio))+';')
        s=replace(s,'else if(pins || chainPath::chains.size()<=.15*n){','else if(fly || pins || chainPath::chains.size()<=.15*n){')
    return s
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('--base',default='v12_2')
    p.add_argument('--ratio',type=float,default=.63)
    p.add_argument('--full',action='store_true')
    p.add_argument('--retro',action='store_true')
    p.add_argument('--joint',action='store_true')
    p.add_argument('--compete',action='store_true')
    a=p.parse_args()
    s=build(a.base,a.ratio,not a.full,a.retro,a.joint)
    s='// CF2291A - '+a.name.upper()+' - anchored determinant and dynamic debt search\n'+s.split('\n',1)[1]
    dest=auto/'solvers'/source_name(a.name) if a.compete else raw/(a.name+'.cpp')
    with dest.open('xb')as f:f.write(s.encode())
    data=shorten(packed(s,a.name))
    print(len(data)+data.count(b'\n'))
