"""Transfer independent warm and recent-occupation branches to V17."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import auto,raw,replace
from tributary import merge
from openshift import graft
from pack import packed,shorten
import argparse

def inject(s,mode):
    s=merge(s,mode)
    return replace(s,'else if(defect::cruise)defect::streamSearch(until(routeEnd),width);\n        else defect::tide(until(routeEnd),width);',
                  'else defect::streamSearch(until(routeEnd),width);')

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('--mode',choices=['sparse','dense','rebase','none'],default='sparse')
    p.add_argument('--warm',action='store_true')
    p.add_argument('--compete',action='store_true')
    a=p.parse_args()
    s=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V17.cpp').read_text(encoding='utf8')
    if a.mode!='none':s=inject(s,a.mode)
    if a.warm:s=graft(s)
    s='// CF2291A - '+a.name.upper()+' - adaptive search over a precedence-constrained route\n'+s.split('\n',1)[1]
    path=auto/'solvers'/source_name(a.name) if a.compete else raw/f'{a.name}.cpp'
    with path.open('xb')as f:f.write(s.encode())
    q=shorten(packed(s,a.name),0,True);print(len(q)+q.count(b'\n'))
