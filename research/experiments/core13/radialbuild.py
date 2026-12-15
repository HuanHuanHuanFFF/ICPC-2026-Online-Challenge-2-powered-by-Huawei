"""Rebase the position-stratified B3 ports onto the V10 safeguards and warm-up."""
from assemble import raw,auto,replace
from treebuild import strip_probe
import hashlib,sys
from pack import packed

def build(skip,allStages):
    s=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V10.cpp').read_text(encoding='utf8')
    f=raw.parent/'relay13'/'candidateB3.cpp'
    assert hashlib.sha256(f.read_bytes()).hexdigest()=='39df3bd37bc94a1457af4eceb558004ae4c692df93b3517863d8c35fffec893f'
    def defect(x):
        return x[x.index('namespace defect {'):x.index('} // namespace defect')]
    d=strip_probe(defect(f.read_text(encoding='utf8')))
    # Only experimental preprocessor guards are present at this point.
    assert '#if' not in d.replace('#ifdef B3_OPTIONS','').replace('#ifdef B3_TRAIL','')
    d=replace(d,'#else\n            return tree[tail].depth+1;\n#endif',
              '#endif\n            return tree[tail].depth+1;')
    assert '#else' not in d
    d=strip_probe(d.replace('#ifdef B3_OPTIONS','#ifdef DEFECT_PROBE').replace('#ifdef B3_TRAIL','#ifdef DEFECT_PROBE'))
    assert 'return tree[tail].depth+1;' in d
    s=replace(s,defect(s),d)
    s=replace(s,'void prepare() {','''bool unrestricted;
void prepare() {
    unrestricted=true;
    for(int x=1;x<=n;++x)unrestricted&=lo[x]==1&&hi[x]==n;''')
    s=replace(s,'    defect::reachPorts=broad;', '    defect::lens::style=broad;')
    if not allStages:
        s=replace(s,'    if(!tight)defect::surge','    defect::lens::style=0;\n    if(!tight)defect::surge')
    if skip:
        s=replace(s,'    double end = until(mix);','''    if(!tight && open>.85 && !policy.bridgeWidth && chainPath::chains.size()>.55*n
            && policy.pivotShare<.50 && (budget-best.cost)/double(budget)>max(5*edgeScale,n*costScale)){
        routeEnd=.80;mix=0;
    }
    double end = until(mix);''')
    return s

if __name__=='__main__':
    text=build('--skip'in sys.argv,'--both'in sys.argv)
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8') as f:f.write(text)
    print(len(packed(text,sys.argv[1])))
