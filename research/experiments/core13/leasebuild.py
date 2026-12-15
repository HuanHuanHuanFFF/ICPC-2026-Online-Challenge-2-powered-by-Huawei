"""Isolate temporary displacement pricing from construction changes."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import raw,auto,replace
from treebuild import strip_probe
from pack import packed
from portbuild import extend
import hashlib,argparse

def a3():
    orig=raw.parent/'relay13'/'candidateA3.cpp'
    assert hashlib.sha256(orig.read_bytes()).hexdigest()=='26711d469eea5460b043382d52dc01926df3f2ba451d82befa0bafbe50dc02a9'
    return orig.read_text(encoding='utf8')

def base():
    s=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V9.cpp').read_text(encoding='utf8')
    def part(text):
        return text[text.index('namespace defect {'):text.index('} // namespace defect')]
    s=replace(s,part(s),strip_probe(part(a3())))
    # No separate unpriced circuit polishing. Both searches can still
    # restore multiple broken connections in one compound operation.
    return s[:s.index('// 有向 k-opt：')]+s[s.index('namespace relink {'):]

def build(a):
    s=base()
    if a.port:
        s=extend(s,8,.86)
        s=replace(s,'if(!width && globalSearch::numArcs > 0.86 * n * (n-1))',
                'if(!width && globalSearch::numArcs > .86*n*(n-1) && reachPorts)')
        s=replace(s,'constexpr int maxNodes=36;','bool reachPorts;\nconstexpr int maxNodes=36;')
    s=replace(s,'    defect::campaign(until(routeEnd),policy.bridgeWidth);\n    circuits::search(until(0.83 + open * 0.055));',
      '''    bool broad=open>.85 && chainPath::chains.size()>.55*n;
    int width=policy.bridgeWidth;
    if(broad || width)defect::campaign(until(routeEnd),width);
    else defect::tide(until(routeEnd),width);
    if(!tight)defect::surge(until(width?.876:.948),width);''')
    if a.port:
        s=replace(s,'    int width=policy.bridgeWidth;','    defect::reachPorts=broad;\n    int width=policy.bridgeWidth;')
    if a.surge_only:
        s=replace(s,'if(broad || width)defect::campaign','if(true)defect::campaign')
    if a.no_surge:
        s=replace(s,'if(!tight)defect::surge(until(width?.876:.948),width);','')
    if a.earlier:
        s=replace(s,'    double routeEnd=0.81-open*0.07;','    double routeEnd=0.71-open*0.055;')
    if a.rent is not None:
        s=replace(s,'            old[j]={&e,e,.18*f};',f'            old[j]={{&e,e,{.18*a.rent}*f}};')
        s=replace(s,'            old[j]={&e,e,.16*f};',f'            old[j]={{&e,e,{.16*a.rent}*f}};')
    return s

if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('name')
    for flag in ['--compete','--port','--surge-only','--no-surge','--earlier']:
        parser.add_argument(flag,action='store_true')
    parser.add_argument('--rent',type=float)
    a=parser.parse_args()
    s=build(a)
    s='// CF2291A - '+a.name.upper()+' - edge leases, seam tree and local recovery\n'+s.split('\n',1)[1]
    dest=(auto/'solvers'/(source_name(a.name)) if a.compete else raw/(a.name+'.cpp'))
    data=packed(s,a.name)
    print(dest.name,'bytes',len(s.encode()),'packed+CR',len(data)+data.count(b'\n'))
    with dest.open('xb') as f:f.write(s.encode())
