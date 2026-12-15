import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import auto,raw,replace
from pack import packed,shorten
import argparse

def graft(s):
    src=(auto/'experiments/sprawl13/sprawl75.cpp').read_text(encoding='utf8')
    pilot=src[src.index('// Early annealing'):src.index('void optimizeRoute() {')]
    hook='    if(!tight && !pins) twin::run(end);'
    condition=src[src.index('    if(broad && chainPath::chains.size()>.75*n'):src.index(hook)]
    s=replace(s,'void optimizeRoute() {',pilot+'void optimizeRoute() {')
    return replace(s,hook,condition+hook)

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('--base',default='v17')
    p.add_argument('--compete',action='store_true')
    a=p.parse_args()
    s=graft((auto/'solvers'/source_name(a.base)).read_text(encoding='utf8'))
    s='// CF2291A - '+a.name.upper()+' - wide antichain search with adaptive acceptance\n'+s.split('\n',1)[1]
    path=auto/'solvers'/source_name(a.name) if a.compete else raw/f'{a.name}.cpp'
    with path.open('xb')as f:f.write(s.encode())
    q=shorten(packed(s,a.name),0,True);print(len(q)+q.count(b'\n'))
