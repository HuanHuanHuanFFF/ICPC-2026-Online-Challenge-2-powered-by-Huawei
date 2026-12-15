"""Match the full-temperature protocol to the input's chain width.
Only the broad path enters the sparse port engine and burst-only tail.
All other free-budget paths use the continuous phase before the bursts."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import auto,raw,replace
from pack import packed,shorten
import argparse

def build(short=False,control=False):
    s=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V17.cpp').read_text(encoding='utf8')
    b=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V15.cpp').read_text(encoding='utf8')
    lo=s.index('    bool combine=chainPath::chains.size()>.15*n;')
    s=s[:lo]+replace(s[lo:],'    bool combine=chainPath::chains.size()>.15*n;',
                              '    bool combine=defect::lens::style;')
    s=replace(s,'    double end = until(mix);',r'''    bool broad=open>.85 && chainPath::chains.size()>.55*n;
    defect::cruise=!tight&&!broad&&!policy.bridgeWidth&&n>=80&&
           double(budget-best.cost)/budget>max(5*edgeScale,n*costScale);
    if(defect::cruise){
        routeEnd=.84;
        mix=(.69-.11*open)*policy.pivotShare*.63;
    }
    double end = until(mix);''')
    s=replace(s,'    bool broad=open>.85 && chainPath::chains.size()>.55*n;\n    // Keep','    // Keep')
    s=replace(s,'    else if(pins || chainPath::chains.size()<=.15*n){','    else if(pins || !broad){')
    s=replace(s,'    if(!tight)defect::orbit(until(width?.876:.948),width);',
              '    if(!tight)(broad?defect::orbit:defect::surge)(until(width?.876:.948),width);'
              if not short else '    if(!tight)defect::orbit(until(width?.876:.948),width);')
    s=replace(s,'namespace defect {','namespace defect {\nbool cruise;')
    s=replace(s,'descend<true>(h,int(5+15*t),radius,','descend<true>(h,int(5+15*t),cruise?min(radius,11):radius,')
    if not short:
        ext=b[b.index('void surge(double'):b.index('// 移动一个点跨越全图')]
        s=replace(s,'void orbit(double',ext+'void orbit(double')
        s=replace(s,'if(!flex)slice::join(anchor,cur);','if(!flex&&!cruise)slice::join(anchor,cur);')
    if not control:
        # Keep the same three-cut representation, edge pricing and queue.
        # Swap the dense scorer for the directional-arm implementation.
        ext=b[b.index('namespace wing {'):b.index('inline bool move(const Move &m)')]
        ext=replace(ext,'namespace wing {','namespace wing {\nunsigned blocked[N],epoch;')
        ext=ext.replace('Selector<true>', 'Selector').replace('compass::draw[','rolls[')
        ext=replace(ext,'Grid grid{take,budget-cur.cost,gate-slack,h,rnd(16384)};',
                    'Grid grid{take,flex?LLONG_MAX:budget-cur.cost,gate-slack,h,int(take.cursor)};')+'}\n'
        s=replace(s,'template<bool tilted=false>',ext+'template<bool tilted=false>')
        if short:
            s=replace(s,'        if(style==1){',r'''        if(cruise){
            wing::search(node.h,extent,take,max(cutoff,finish.rank),.35);
        }else if(style==1){''')
        else:
            s=s[:s.index('// Outside arm h fixed.')]+s[s.index('namespace lens {'):]
            s=replace(s,'            neighbors(node.h,4,take);',
                      '            wing::search(node.h,4,take,max(cutoff,finish.rank),.35);')
            s=replace(s,'            neighbors(node.h,extent,take);',
                      '            wing::search(node.h,extent,take,max(cutoff,finish.rank),.35);')
        s=replace(s,'            if(!width&&extent>0&&at%4)extent=min(4,extent);',
                  '            if(!cruise&&!width&&extent>0&&at%4)extent=min(4,extent);')
    return s

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('--short',action='store_true')
    p.add_argument('--control',action='store_true')
    p.add_argument('--compete',action='store_true')
    a=p.parse_args()
    s=build(a.short,a.control)
    s='// CF2291A - '+a.name.upper()+' - width-sensitive route dynamics\n'+s.split('\n',1)[1]
    dst=auto/'solvers'/source_name(a.name) if a.compete else raw/(a.name+'.cpp')
    with dst.open('xb')as f:f.write(s.encode())
    data=shorten(packed(s,a.name),0);print(len(data)+data.count(b'\n'))
