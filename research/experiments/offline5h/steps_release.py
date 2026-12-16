"""Productionizing R26. No external training labels, paths, or diagnostic input."""
from tree_release import *
import stairs
def adapted(s=None,*,style=2,rounds=10,drive=0):
    if s is None:s=stairs.header()
    s=one(s,'c+=a[z.col[i]][i];','c+=z.U[i]+z.V0[i];')
    s=one(s,'int style,calls;',f'constexpr int style={int(style)};int calls;')
    s=one(s,'if(!z.advance(x)||!z.advance(y))abort();','if(!z.advance(x)||!z.advance(y)){timeout=true;return;}')
    s=one(s,'assert(lower>=previous);','if(lower<previous){timeout=true;return;}')
    s=one(s,'if(calls>=240||cpu()>=end','if(timeout||calls>=240||cpu()>=end')
    s=one(s,'for(int p=0;p<10;p++)','for(int p=0;p<'+str(rounds)+';p++)')
    s=one(s,'Price::run(*z,6);Price::steps(*z);','Price::run(*z,6);if(!timeout&&cheap.c>goal&&cpu()<end)Price::steps(*z);else return;')
    if drive:s=one(s,'del[j]=(forward?1:-1)*min(4000000000LL,w-f);',
        'del[j]=(forward?1:-1)*((min(4000000000LL,w-f)*'+str(100-drive)+'+50)/100);')
    return s
def source(v,cap='.32',style=2,rounds=10,drive=0):
    return lab_source(v,cap,adapted(style=style,rounds=rounds,drive=drive))
def compile_test(label,parent,cap,style,rounds,drive):
    data=source(parent,cap,style,rounds,drive)
    x=pack_lab(data)
    f=build.SRC/(label+'-raw.cpp');f.write_bytes(x)
    build.compile_solver(label+'-raw',f,build.PARENTS[RELEASES[parent][0]])
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run')
    p.add_argument('--label',default='R26');p.add_argument('--parent',default='V202')
    p.add_argument('--cap',default='.32');p.add_argument('--style',type=int,default=2)
    p.add_argument('--rounds',type=int,default=10);p.add_argument('--drive',type=int,default=0)
    p.add_argument('--slots',type=int,default=2);p.add_argument('--until')
    o=p.parse_args()
    if o.make:compile_test(o.label,o.parent,o.cap,o.style,o.rounds,o.drive)
    if o.run:
        import tree_cases
        rows=tree_cases.remake()
        tree_cases.trial(rows,o.run,[o.label],o.slots,dt.datetime.fromisoformat(o.until).timestamp() if o.until else None)
        tree_cases.compare_test([o.run],None)
