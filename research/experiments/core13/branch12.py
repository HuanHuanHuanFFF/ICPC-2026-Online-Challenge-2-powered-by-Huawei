"""Freeze the sparse third-cut strategy, discarding the screen-only policies."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import auto,raw,replace
from sparsebuild import series
from pack import packed
import argparse

def make():
    s=series(6)
    a=s.index('// 在欠边两侧按位置分层')
    b=s.index('} // namespace lens',a)
    s=s[:a]+s[b:]
    a=s.index('// Inspect the third cut')
    b=s.index('// For x=a[u]',a)
    s=s[:a]+s[b:]
    s=replace(s,'constexpr int dispatch=6;\n','')
    s=replace(s,'    if(style==1&&dispatch<=1&&rnd(6)==0)style=0,radius=11;\n','')
    a=s.index('            if(dispatch==1)')
    b=s.index('        else {\n            neighbors(',a)
    s=s[:a]+'''            neighbors(node.h,extent<0?6:min(12,extent),take);
            fillPorts(node.h,take,5,9,10);
        }
'''+s[b:]
    return s

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('--compete',action='store_true')
    a=p.parse_args()
    s=make()
    s='// CF2291A - '+a.name.upper()+' - sparse search of priced residual triangles\n'+s.split('\n',1)[1]
    dest=(auto/'solvers'/(source_name(a.name)) if a.compete else raw/(a.name+'.cpp'))
    with dest.open('xb') as f:f.write(s.encode())
    t=packed(s,a.name)
    print(dest.name,len(t)+t.count(b'\n'))
