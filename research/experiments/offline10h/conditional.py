"""T79. Test the cost-only conditional measure in a paid full solver."""
from qview import parent,P
from bench10 import *
def integrate(s):
    h=(HERE/'pair_fees.hpp').read_text()+'\n'+(HERE/'fee_control.hpp').read_text()
    s=one(s,'void chained(double end){',h+'\nvoid chained(double end){')
    return one(s,'Flux::capture(progress);','if(!(chains&15))Gate2::tick(progress);Flux::capture(progress);')
def source():
    return harness(integrate(parent()),'Gate2',stats=r'''fprintf(stderr,"Pair %d %d %d %d %.7g %.7g\n",Gate2::count,Gate2::good,Gate2::usable,Gate2::clips,Gate2::spent,Gate2::mean);''')
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--run',action='store_true')
    a.add_argument('--variants',default=','.join(map(str,range(16))));a.add_argument('--dev',default='1');a.add_argument('--slots',type=int,default=1)
    a.add_argument('--seconds',type=float,default=2.2);a.add_argument('--label',default='t79')
    p=a.parse_args()
    if p.make:modes('T79',source(),range(16),parent=('V213',P))
    if p.run:
        j=panel(['T79_'+k for k in p.variants.split(',')],dev(*map(int,p.dev.split(','))),p.seconds,[514029451,246214321] if p.label=='t79' else [710452211,116765381])
        execute(p.label,j,p.slots);report(p.label,'T79_0',True)
