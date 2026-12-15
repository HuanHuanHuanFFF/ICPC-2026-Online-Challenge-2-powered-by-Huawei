"""Switch off a single precedence/position cut for several successive trees."""
from assemble import auto,raw,header,replace
import sys

def make():
    s=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V13.cpp').read_text(encoding='utf8')
    s=s[:s.index('void optimizeRoute() {')]
    s=replace(s,'void record(const Route &s) {','''namespace gate { bool denied(); }
void record(const Route &s) {
    if(gate::denied())return;''')
    s=replace(s,'namespace defect {',header('core13/gatesearch.hpp')+'\nnamespace defect {')
    s=replace(s,'              + (left.value-tab[x][i].value)','''              + (gate::on?gate::adjustment(p,q,r):0.)
              + (left.value-tab[x][i].value)''')
    # Variations are always relative to the current parent, not the tree root.
    s=replace(s,'        Selector<true> take{discount,jitter,prefix,{},{}};',
        '''        if(gate::on)gate::violations=int(gate::denied());
        Selector<true> take{discount,jitter,prefix,{},{}};''')
    return s+header('core13/gatetest.hpp')

if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(make())
