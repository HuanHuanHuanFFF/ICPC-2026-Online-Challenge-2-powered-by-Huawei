from pathlib import Path
import hashlib,sys
D=Path(__file__).resolve().parents[1];H=D.parent/'src/BaseOwned.cpp';assert hashlib.sha256(H.read_bytes()).hexdigest()=='a4c7e191fc4acca0450b63cccebbfcef67fa69a8b4b0ec7528caacc7bcac8fd3'
s=H.read_text();src=D/'src'
def once(p,q):
 global s
 assert s.count(p)==1,p;s=s.replace(p,q)
once('void chained(double end){',(src/'online.inc').read_text()+'\nvoid chained(double end){')
once('int main(){read();','int main(){read();TrailOnline::init();')
once('double progress=(now-start)/(end-start);static bool weave=false;','double progress=(now-start)/(end-start);TrailOnline::consider(progress,end);static bool weave=false;')
once('chained(LIMIT);}}auto& res=feasible?best:cheap;','chained(LIMIT);}}TrailOnline::merge();auto& res=feasible?best:cheap;')
once('book.undo();if(Learn::count)','TrailOnline::collect(progress,changed,kbest,record,keep);book.undo();if(Learn::count)')
once('if((ctrl&8)&&cur.value()<bestVal-24.*T/price)','if((ctrl&8)&&now>=TrailOnline::shield&&cur.value()<bestVal-24.*T/price)')
s='#include "TrailMaker.hpp"\n'+s
(src/'TrailFiber-live.cpp').write_text(s)
# Portable TU = same live, concatenate owned headers, leave system headers untouched.
hdr=''
for fn in ['tb_graph.hpp','TrailCollector.hpp','TrailPrice.hpp','TrailFiber.hpp','TrailMaker.hpp']:
 hdr+='// '+fn+'\n'+'\n'.join(l for l in (src/fn).read_text().splitlines() if l!='#pragma once' and not l.startswith('#include "'))+'\n'
a=hdr+s.removeprefix('#include "TrailMaker.hpp"\n');(src/'TrailFiber-standalone.cpp').write_text(a)
print('standalone bytes',len(a.encode()),hashlib.sha256(a.encode()).hexdigest())
