"""Generate versioned, independent competition candidates; refuse to overwrite."""
import argparse, sys, hashlib
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name

here=Path(__file__).resolve().parent
exper=here.parent
auto=exper.parent
raw=auto.parent/'build'/'cf2291'/'core13'
sys.path.insert(0,str(exper/'budget13'))
from build import solver, replace

def header(part):
    return (exper/part).read_text(encoding='utf-8').replace('#pragma once\n','')+'\n'

def guard(text):
    s=solver('E',text)
    s=replace(s,'void optimizeRoute() {',header('rescue13/rescue13.inc')+
              header('slot13/slot13.hpp').replace('throw logic_error("slot13 cost/seam mismatch");','return;')+
              header('slot13/tail.hpp')+'void optimizeRoute() {')
    s=replace(s,'    relink::search(timeLimit);','    slot13::tail(timeLimit);')
    s=replace(s,'        if (best.cost > budget) bandDP(cheapest, 6, true);',
              '''        if (best.cost > budget) bandDP(cheapest, 6, true);
        if (best.cost > budget) rescue13::run(run, timeLimit);''')
    # Even a nonbinding start can run over the cap by the hard phase.
    s=replace(s,'        samples += 256;', '''        if (!active && penalty < 0 && cur.cost > budget) {
            cur = best;
            refresh(1, n);
        }
        samples += 256;''')
    s=replace(s,'    optimizeRoute();', '''    Route fallback = best;
    optimizeRoute();
    best.measure();
    if (best.cost > budget || !rescue13::valid(best) || best.value() < fallback.value())
        best = fallback;''')
    return s

def build(args):
    text=(auto/'solvers'/'CF2291A-Legacy-Start-Unknown-V5.cpp').read_text(encoding='utf-8')
    if not args.plain:text=guard(text)
    if args.seam:
        seam=header('core13/seam.hpp')
        if args.plain:seam=seam.replace('softBudget','double(budget)')
        text=replace(text,'namespace pivot {',seam+'\nnamespace pivot {')
        text=replace(text,'                sample(j, r, temp, penalty);',
            f'''                if (rnd(100)<{args.seam}) seam::draw(j, r+3, temp, penalty);
                else sample(j, r, temp, penalty);''')
    if args.twin:
        twin=header('core13/twin.hpp')
        twin=replace(twin,'if(abs(ref-cur.quality)>.009*max(1,cur.quality)) price();',
                     'if(abs(ref-max(1,cur.quality))>.009*max(1,cur.quality)) price();')
        if args.bridge:
            twin=replace(twin,'void run(double until) {',header('core13/bridge.hpp')+'void run(double until) {')
            twin=replace(twin,'            draw(j,r,v>=16 && rnd(2)?5:r);',f'''            if (rnd(100)<{args.bridge}) {{
                int d=min(n,2+rnd(min(54,r+3)));
                int l=rnd(n-d+1);
                bridge::draw(l,l+d,min(33,r+2));
            }} else draw(j,r,v>=16 && rnd(2)?5:r);''')
        text=replace(text,'void optimizeRoute() {',twin+'void optimizeRoute() {')
        text=replace(text,'    double end = until(0.69 - open * 0.11);',
            f'''    if (best.cost <= .984 * budget && cheapest.cost <= .96 * budget) {{
        twin::run(until({args.twin} - open * .075));
        circuits::search(until({args.twin+.025} + open * .045));
        {"relink::search" if args.plain else "slot13::tail"}(timeLimit);
        return;
    }}
    double end = until(0.69 - open * 0.11);''')
        if args.gate:
            text=replace(text,'    if (best.cost <= .984 * budget && cheapest.cost <= .96 * budget) {',
                '''    // Pure rotations cannot exchange jobs across pinned positions.
    int pins=0;
    for(int v=1;v<=n;++v) pins+=lo[v]==hi[v] && lo[v]>1 && lo[v]<n;
    if (!pins && best.cost <= .984 * budget && cheapest.cost <= .96 * budget) {''')
        if args.worm:
            assert not args.plain and 0<args.depth<=18
            text=replace(text,'void optimizeRoute() {',header('core13/worm.hpp')+'void optimizeRoute() {')
            text=replace(text,f'twin::run(until({args.twin} - open * .075));',
                f'''twin::run(until({args.twin-args.worm} - open * .075));
        worm::run(until({args.twin} - open * .075), {args.wh}f, {args.depth});''')
    if args.fan is not None:
        text=replace(text,'void optimizeRoute() {',header('core13/fan.hpp')+'void optimizeRoute() {')
        text=replace(text,'    circuits::search(until(0.72 + open * 0.13));',
                     f'    fan::run(until(0.81 + open * 0.08), {args.fan}, {args.mode});')
    if args.compete:
        text=replace(text,' - V5\n',' - '+args.name.upper()+'\n')
        text=replace(text,'// 标签：','// 费用救援：位置 SCC 与混合进制 DP；紧预算动态定价；稀疏槽联合换位。\n// 标签：')
        if args.twin:
            text=replace(text,'// 费用救援：','// 双侧旋转：给定接缝，按新端口分别优化左右臂，再连接；半径 R 的一步 O(R^2+m)。\n// 费用救援：')
    if args.project:
        assert args.twin and args.gate and not args.plain
        text=replace(text,'void optimizeRoute() {',header('core13/project.hpp')+'void optimizeRoute() {')
        text=replace(text,'    if (!pins && best.cost <= .984 * budget',
                     '''    if (pins && best.cost <= .984*budget && cheapest.cost <= .96*budget) {
        project::run(until(.72));
        circuits::search(until(.76));
        slot13::tail(timeLimit);
        return;
    }
    if (!pins && best.cost <= .984 * budget''')
    if args.completion:
        assert args.twin and not args.plain
        bsrc=raw.parent/'relay13'/'candidateB.cpp'
        assert hashlib.sha256(bsrc.read_bytes()).hexdigest()=='b933433deebec77f9df1dc0b7f92367dc8622737db112dea5469f9226f09f042'
        def block(s):
            return s[s.index('namespace relink {'):s.index('} // namespace relink')]
        text=replace(text,block(text),block(bsrc.read_text(encoding='utf-8')))
        text=replace(text,'    relink::search(until-.045);','''    double now=elapsed();
    if (now>=until) return;
    double width=double(chainPath::chains.size())/n;
    double frac=clamp(0.14+1.8*max(0.,width-0.32),0.14,1.);
    double end=until-(probe(best).sparse()?.045:0.);
    relink::search(now+frac*max(0.,end-now));
    if (frac<1) relink::polish(end,width<.17);''')
    if args.stitch:
        assert args.twin and not args.plain and not args.completion
        s=header('soft13/stitch.inc').replace('int count,bool rev','int num,bool rev').replace(
            'cuts,count,rev,0','cuts,num,rev,0')
        tag='} // namespace relink\n'
        text=replace(text,tag,tag+s)
        text=replace(text,'    relink::search(until-.045);','''    double end=until-(probe(best).sparse()?.045:0.);
    soft::stitch::run(end,true,true);''')
    return text

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('--compete',action='store_true')
    p.add_argument('--plain',action='store_true')
    p.add_argument('--fan',type=float)
    p.add_argument('--seam',type=int,default=0)
    p.add_argument('--twin',type=float)
    p.add_argument('--bridge',type=int,default=0)
    p.add_argument('--worm',type=float)
    p.add_argument('--depth',type=int,default=10)
    p.add_argument('--wh',type=float,default=.21)
    p.add_argument('--gate',action='store_true')
    p.add_argument('--project',action='store_true')
    p.add_argument('--completion',action='store_true')
    p.add_argument('--stitch',action='store_true')
    p.add_argument('--mode',type=int,default=0)
    args=p.parse_args()
    data=build(args).encode('utf-8')
    path=auto/'solvers'/(source_name(args.name)) if args.compete else raw/(args.name+'.cpp')
    with path.open('xb') as f:f.write(data)
    print(path.name,len(data),hashlib.sha256(data).hexdigest())
