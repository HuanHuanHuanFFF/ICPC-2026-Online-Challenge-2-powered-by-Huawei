"""Single-file V7 adapter. No modification outside the two order13 directories."""
from run import *
def merge(name, mode='wave', width=76):
    text=Path('research/solvers/CF2291A-Direct-Budget-Astra-V7.cpp').read_text(encoding='utf8')
    def edit(old,new):
        nonlocal text
        assert text.count(old)==1,old
        text=text.replace(old,new)
    iso=(src/'iso.hpp').read_text(encoding='utf8')
    kernel=(src/'wave.hpp').read_text(encoding='utf8')
    if mode!='seed':
        iso+='\n#define WAVE_FORCE\n'+kernel+'\n#undef WAVE_FORCE\n'
    edit('void optimizeRoute() {',iso+'\nvoid optimizeRoute() {')
    # If standard constructors found no feasible route, keep all original
    # rescues. Only add cheap, ordered candidates before entering them.
    edit('    if (fixed) return;', '''    if (fixed) return;
    if (best.cost > budget && n > 20) iso13::propose(false);''')
    if mode!='seed':
        old='''    chainPath::solve(false, 76, start + 0.080 * span);
    chainPath::solve(true, 76, start + 0.160 * span);'''
        new='''    iso13::Projection order;
    order.init(true);
    if (elapsed() < start + 0.08 * span)
        wave13::grow(order,false,1.,%d,start + .080 * span);
    if (elapsed() < start + 0.16 * span)
        wave13::grow(order,true,1.,%d,start + .160 * span);'''%(width,width)
        if mode=='dual':
            new+='''\n    if (elapsed() < start + 0.1 * span)
        chainPath::solve(false, 52, start + 0.125 * span);
    if (elapsed() < start + 0.14 * span)
        chainPath::solve(true, 52, start + 0.160 * span);'''
        if mode=='spread':
            new='''    iso13::Projection order;
    order.init(true);
    double room=max(1e-9,1.-order.pure);
    // Adapt the coefficient only to slack relative to the dual floor.
    double q=clamp((budget-cheapest.cost)/double(budget)/room*1.45,.24,1.);
    for(double weight : {1.,.45,.75}) {
        if(elapsed()>start+.13*span)break;
        for(bool rev:{false,true}) {
            if(elapsed()>start+.150*span)break;
            wave13::grow(order,rev,q*weight,%d,start+.16*span);
        }
    }'''%width
        edit(old,new)
    text=text.replace('// CF2291A - Multi-Agent Collaboration Routing - V7',
                      '// CF2291A - Multi-Agent Collaboration Routing - V7 + order13')
    path=out/(name+'.cpp')
    path.write_text(text,encoding='utf8')
    build(name,path)
if __name__=='__main__':
    name=sys.argv[1]
    merge(name,sys.argv[2] if len(sys.argv)>2 else 'wave',int(sys.argv[3]) if len(sys.argv)>3 else 76)
    run(name,name)
