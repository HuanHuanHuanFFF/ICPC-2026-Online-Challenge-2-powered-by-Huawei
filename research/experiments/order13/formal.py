from run import *
def make(name,speed=False,tail=False,checkpoint=False):
    text=Path('research/solvers/CF2291A-Direct-Budget-Astra-V7.cpp').read_text(encoding='utf8')
    def sub1(old,new):
        nonlocal text
        assert text.count(old)==1,old
        text=text.replace(old,new)
    header=(src/'iso.hpp').read_text(encoding='utf8')
    if tail:header+=(src/'pressure.hpp').read_text(encoding='utf8')
    sub1('void optimizeRoute() {',header+'\nvoid optimizeRoute() {')
    sub1('    if (fixed) return;','    if (fixed) return;\n    iso13::propose(true);')
    if speed:
        sub1('    chainPath::solve(false, 76, start + 0.080 * span);','')
        sub1('    chainPath::solve(true, 76, start + 0.160 * span);','')
    if checkpoint:
        sub1('    optimizeRoute();',
             '    cerr << "seed "<<best.value()<<" "<<elapsed()<<" ";\n    optimizeRoute();')
        sub1('    double freedom = double(globalSearch::numArcs)',
             '    cerr<<"beam "<<best.value()<<" "<<elapsed()<<" ";\n    double freedom = double(globalSearch::numArcs)')
        sub1('    double end = until(0.69 - open * 0.11);','    double end = until(0.69 - open * 0.11);')
        sub1('        circuits::search(until(0.8150000000000001 + open * .045));',
             '        cerr<<"ann "<<best.value()<<" "<<elapsed()<<" ";\n        circuits::search(until(0.8150000000000001 + open * .045));')
        sub1('    best.measure();','    cerr<<"last "<<best.value()<<" "<<elapsed()<<" ";\n    best.measure();')
    if tail:
        sub1('        slot13::tail(timeLimit);','''        relink::search(until(.906));
        char a[]="66",b[]="58",c[]=".91",d[]="0"; char *opts[]={a,b,c,d};
        pressure13::run(until(.986),4,opts);
        slot13::tail(timeLimit);''')
    path=out/(name+'.cpp')
    path.write_text(text,encoding='utf8')
    build(name,path)
if __name__=='__main__':
    name=sys.argv[1]
    make(name,'fast' in sys.argv,'tail' in sys.argv,'trace' in sys.argv)
    run(name,name)
