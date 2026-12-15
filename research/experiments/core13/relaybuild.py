"""Build the guarded defect walk. Historical inputs are frozen by SHA-256."""
from assemble import auto, raw, replace, guard, header
from pathlib import Path
import sys
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
import argparse, hashlib
from pack import packed

def relay():
    path=raw.parent/'relay13'/'candidateA2.cpp'
    assert hashlib.sha256(path.read_bytes()).hexdigest()=='2e0761cd5bcf4fb2651b5b3f69d75758fed64bf038088c177ccf1c13dbbc3df1'
    return path.read_text(encoding='utf-8')

def strong(s):
    # Retain the externally evaluated relay schedule except when hard
    # constraints require a specialized phase.
    start=s.index('    // 自由度很高的实例')
    end=s.index('\n}',start)
    s=guard(s[:start]+'    relink::search(timeLimit);'+s[end:])
    s=replace(s,'    relink::search(until-.045);','''    double now=elapsed();
    if(now>=until)return;
    double width=double(chainPath::chains.size())/n;
    double frac=clamp(0.14+1.8*max(0.,width-0.32),0.14,1.);
    double end=until-(probe(best).sparse()?.045:0.);
    relink::search(now+frac*max(0.,end-now));
    if(frac<1)relink::polish(end,width<.17);''')
    s=replace(s,'    double mix=policy.pivotShare*routeEnd;',
              '''    bool tight=best.cost>.984*budget || cheapest.cost>.96*budget;
    double mix=(tight?1.:policy.pivotShare)*routeEnd;''')
    return s

def build(args):
    s=strong(relay())
    if args.triangle:
        s=replace(s,'constexpr int maxDepth=20;',header('core13/triangle.hpp')+'\nconstexpr int maxDepth=20;')
        s=replace(s,'Select pick{discount,jitter,prefix,{},{}};', 'TriSelect pick(h,discount,jitter,prefix);')
        # Remove the now-unused unspecialized rotation picker.
        a=s.index('    inline void operator()(int p,int q,int r) {')
        b=s.index('    inline void operator()(int p,int q,int r,int s) {',a)
        s=s[:a]+s[b:]
    if args.hybrid:
        s=replace(s,'void optimizeRoute() {',header('core13/twin.hpp')+'void optimizeRoute() {')
        s=replace(s,'    pivot::run(until(0.49*mix), 0, start, end);',
                  '''    int pins=0;
    for(int i=1;i<=n;++i) pins+=lo[i]==hi[i]&&lo[i]>1&&hi[i]<n;
    if(!tight && !pins) twin::run(end);
    else {
    pivot::run(until(0.49*mix), 0, start, end);''')
        s=replace(s,'    pivot::run(end, 2, start, end);','    pivot::run(end, 2, start, end);\n    }')
    if args.ratio:
        s=replace(s,'    double mix=(tight?1.:policy.pivotShare)*routeEnd;',
                  f'    double mix=(tight?1.:{args.ratio})*routeEnd;')
    if args.longer:
        s=replace(s,'double routeEnd=0.69-open*0.11;','double routeEnd=0.81-open*0.07;')
        s=replace(s,'until(0.72 + open * 0.13)','until(0.83 + open * 0.055)')
    if args.compete:
        s='// CF2291A - '+args.name.upper()+' - priced open seam chains and structural safeguards\n'+s.split('\n',1)[1]
    return s

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('--compete',action='store_true')
    p.add_argument('--ratio',type=float)
    p.add_argument('--hybrid',action='store_true')
    p.add_argument('--longer',action='store_true')
    p.add_argument('--triangle',action='store_true')
    args=p.parse_args()
    s=build(args)
    dest=auto/'solvers'/(source_name(args.name)) if args.compete else raw/(args.name+'.cpp')
    with dest.open('xb') as f:f.write(s.encode())
    small=packed(s,args.name)
    print(dest.name,len(s.encode()),len(small),len(small)+small.count(b'\n'),hashlib.sha256(s.encode()).hexdigest())
