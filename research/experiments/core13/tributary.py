"""Compare the stream of recent arc occupations against a single lease,
in the packet with a separate broad branch. Never use learning at tight B."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import auto,raw,replace
from pack import packed,shorten
from crossbuild import build
import argparse,hashlib

def merge(s,mode):
    a=(raw.parent/'relay13/candidateA6.cpp').read_bytes()
    assert hashlib.sha256(a).hexdigest()=='a227c8574ab8c2749249b90f0f25b10fefb3f46395a3399ac647b9c691144804'
    a=a.decode('utf8').replace('\r\n','\n')
    ext=a[a.index('namespace market {'):a.index('// 单段攻坚：',a.index('namespace stream {'))]
    ext=replace(ext,'void tide(double until,int width)','void streamSearch(double until,int width)')
    if mode=='dense':
        ext=ext[ext.index('namespace stream {'):]
        ext=replace(ext,'            market::quote();','            priceEdges(cur.quality);\n            rescale(0);')
    if mode=='rebase':
        ext=ext[ext.index('namespace stream {'):]
        ext=replace(ext,'            market::quote();','            priceEdges(cur.quality);')
    s=replace(s,'void orbit(double until,int width) {',ext+'void orbit(double until,int width) {')
    s=replace(s,'        else defect::tide(until(routeEnd),width);',
              '        else if(defect::cruise)defect::streamSearch(until(routeEnd),width);\n        else defect::tide(until(routeEnd),width);')
    return s

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('--mode',default='sparse',choices=['sparse','dense','rebase'])
    p.add_argument('--short',action='store_true')
    p.add_argument('--compete',action='store_true')
    a=p.parse_args()
    s=merge(build(short=a.short),a.mode)
    s='// CF2291A - '+a.name.upper()+' - recent occupancy, local auction and wide search\n'+s.split('\n',1)[1]
    dst=auto/'solvers'/source_name(a.name) if a.compete else raw/(a.name+'.cpp')
    with dst.open('xb')as f:f.write(s.encode())
    data=shorten(packed(s,a.name),0,True);print('minimum compressed length',len(data)+data.count(b'\n'))
