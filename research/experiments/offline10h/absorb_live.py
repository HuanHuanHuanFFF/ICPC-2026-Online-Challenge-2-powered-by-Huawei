from bench10 import *
from qview import parent,P
def integrate(s):
    h=(HERE/'absorb.hpp').read_text()+'\n'+(HERE/'absorb_live.hpp').read_text()
    s=one(s,'void chained(double end){',h+'\nvoid chained(double end){')
    return one(s,'Flux::capture(progress);','if(!(chains&31))Absorb::tick(progress);Flux::capture(progress);')
def source():
    return harness(integrate(parent()),'Absorb',stats=r'''fprintf(stderr,"Link %d %d %d %d %d %.9g\n",Absorb::visited,Absorb::nodes,Absorb::open0,Absorb::changed,Absorb::high,Absorb::alone);''')
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--run',action='store_true')
    a.add_argument('--variants',default=','.join(map(str,range(13))));a.add_argument('--dev',default='0');a.add_argument('--slots',type=int,default=1)
    a.add_argument('--seconds',type=float,default=2.2);a.add_argument('--label',default='t83')
    p=a.parse_args()
    if p.make:modes('T83',source(),range(13),parent=('V213',P))
    if p.run:
        j=panel(['T83_'+k for k in p.variants.split(',')],dev(*map(int,p.dev.split(','))),p.seconds,[523951931,319864073] if p.label=='t83' else [72411503,716557847])
        execute(p.label,j,p.slots);report(p.label,'T83_0',True)
