"""Compact the V16_1 variant of sprawl75, then check release assembly."""
from pathlib import Path
import re, subprocess as sp, sys, hashlib
sys.dont_write_bytecode=True
import candidate
import lab
def generate():
    plain=candidate.candidate(75)
    base=(lab.v16.parent/'solvers'/'CF2291A-Relay-Search-Astra-V16.1.cpp').read_text(encoding='utf-8')
    pilot=plain[plain.index('// Early annealing'):plain.index('void optimizeRoute() {')]
    gate=plain[plain.index('    if(broad && chainPath::chains.size()>.75*n'):plain.index('    if(!tight && !pins) twin::run(end);')]
    def squash(code):
        code=re.sub(r'//[^\n]*','',code)
        return ''.join(x.strip() for x in code.splitlines())
    base=lab.change(base,'void optimizeRoute(){',squash(pilot)+'\nvoid optimizeRoute(){')
    base=lab.change(base,'if(!tight&&!pins)twin::run(end);',squash(gate)+'if(!tight&&!pins)twin::run(end);')
    base=base.replace('| v16_1','| sprawl75')
    # Reversible token aliases, applied only after the include.
    head,body=base.split('using namespace std;',1)
    aliases=[]
    candidates=['timeLimit','bestValue','candidate','defect','width','chains','price','before','after',
                'until','radius','refresh','temp','delta','value','count','lower','start','length',
                'penalty','phase','current','prefix','quality','cheapest','shift','score','first',
                'second','degree','remaining','savedPressure','record','edgeScale','priceEdges',
                'selector','position','progress','limit','finish','charge','struct','inline','vector',
                'break','void','true','constexpr','static','while','size','risk','cost','gain']
    for i,token in enumerate(sorted(candidates,key=lambda t:(len(t)-2)*len(re.findall(r'\b'+t+r'\b',body)),reverse=True)):
        alias='Y'+chr(97+i)
        if i>=26:break
        if re.search(r'\b'+alias+r'\b',body):continue
        body=re.sub(r'\b'+token+r'\b',alias,body)
        aliases.append(f'#define {alias} {token}\n')
        if len(body)+sum(map(len,aliases))<63000:break
    mini=head+''.join(aliases)+'using namespace std;'+body
    data=mini.encode('utf-8')
    assert len(data)<=65535
    path=lab.src/'sprawl75_1.cpp'
    path.write_bytes(data)
    print('compact',len(data),hashlib.sha256(data).hexdigest())
    return path
def assembly(path):
    out=lab.work/f'{path.stem}.s'
    sp.run(['g++','-std=c++23','-O3','-DNDEBUG','-S',path,'-o',out],check=True)
    return b'\n'.join(x for x in out.read_bytes().splitlines() if not x.strip().startswith(b'.file'))
def verify():
    mini=generate()
    full=lab.src/'sprawl75.cpp'
    if not full.exists():full.write_text(candidate.candidate(75),encoding='utf-8')
    assert full.read_text(encoding='utf-8')==candidate.candidate(75)
    a=assembly(full)
    b=assembly(mini)
    print('assembly identical:',a==b,hashlib.sha256(a).hexdigest())
    assert a==b
if __name__=='__main__':
    if 'verify' in sys.argv:verify()
    else:generate()
