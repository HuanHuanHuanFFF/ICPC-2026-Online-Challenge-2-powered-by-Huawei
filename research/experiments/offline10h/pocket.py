from bench10 import *
import odds,publish
from throughput.modify import modify
def root():
    return modify(publish.hall(publish.parent()),'C')
def source():
    s=one(root(),'void chained(double end){',odds.calendar()+'\n'+(HERE/'odds.hpp').read_text()+'\n'+(HERE/'pocket.hpp').read_text()+'\nvoid chained(double end){')
    s=one(s,'fluxCredit();Learn::init();','fluxCredit();Pocket::patch();Learn::init();')
    return harness(s,'Pocket',stats=r'''fprintf(stderr,"Pocket %.5f %.5f %d\n",Pocket::elapsed,Pocket::tag,Pocket::visits);''')
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--slots',type=int,default=3);p.add_argument('--dev',default='2');p.add_argument('--label',default='t23')
    p.add_argument('--seconds',type=float,default=4.52);p.add_argument('--variants',default=','.join(map(str,range(12))))
    a=p.parse_args()
    if a.make:modes('T23',source(),range(12),('V207',sha(publish.file('V207'))))
    if a.run:
        group=dev(*map(int,a.dev.split(',')))
        j=panel(['T23_'+k for k in a.variants.split(',')],group,a.seconds,[18247477,98933371] if a.label=='t23' else [23714491,62387731])
        execute(a.label,j,a.slots)
        report(a.label,'T23_0',True)
