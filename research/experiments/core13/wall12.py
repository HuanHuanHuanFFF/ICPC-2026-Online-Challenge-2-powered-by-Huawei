"""Freeze the protected sparse-port policy and conditional dual reopening."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import auto,raw,replace
from debtbudget import make as guarded
from pack import packed
import argparse

def make():
    s=guarded('dual','v12')
    s=replace(s,'    defect::lens::style=broad;', '''    // Keep the cross-island bridges live if many positions are pinned.
    defect::lens::style=broad&&!policy.bridgeWidth;''')
    s=replace(s,'            if(flex){','''            // Only the search state may spend above B. Every recorded
            // answer still has its exact integer costs checked against B.
            if(flex){''')
    return s

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('--compete',action='store_true')
    a=p.parse_args()
    s=make()
    s='// CF2291A - '+a.name.upper()+' - dual reopening, sparse port search and bridges\n'+s.split('\n',1)[1]
    dest=(auto/'solvers'/(source_name(a.name)) if a.compete else raw/(a.name+'.cpp'))
    with dest.open('xb') as f:f.write(s.encode())
    t=packed(s,a.name)
    print(dest.name,len(t)+t.count(b'\n'))
