"""T49. Parametric cuts to infer task groups from weighted directed neighbors."""
from bench10 import *
import motion
def source():
    s=motion.add_motion(al(),(HERE/'nested_guide.hpp').read_text())
    s=one(s,'void chained(double end){',(HERE/'nested.hpp').read_text()+'\n'+(HERE/'nested_power.hpp').read_text()+'\nvoid chained(double end){')
    s=one(s,'initW();Learn::init();','initW();Motion::start();Learn::init();')
    return harness(s,'Motion',stats=r'''fprintf(stderr,"Nest %d %d %.8g\n",Nested::height,Nested::steps0,Motion::sec);''')
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--variants',default=','.join(map(str,range(13))));p.add_argument('--dev',default='2');p.add_argument('--slots',type=int,default=1)
    p.add_argument('--seconds',type=float,default=2.2);p.add_argument('--label',default='t49')
    o=p.parse_args()
    if o.make:modes('T49',source(),range(13))
    if o.run:
        jobs=panel(['T49_'+k for k in o.variants.split(',')],dev(*map(int,o.dev.split(','))),o.seconds,[7756403891,445187173] if o.label=='t49' else [1503459751,906439911])
        execute(o.label,jobs,o.slots);report(o.label,'T49_0',True)
