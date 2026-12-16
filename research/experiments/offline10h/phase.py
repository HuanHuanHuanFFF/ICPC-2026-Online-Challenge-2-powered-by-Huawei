from bench10 import *
import odds
def integrate(s):
    body=odds.calendar()+'\n'+(HERE/'odds.hpp').read_text()+'\n'+(HERE/'phase.hpp').read_text()+'\n'
    s=one(s,'void chained(double end){',body+'void chained(double end){')
    return one(s,'initW();Learn::init();','initW();Phase::run();Learn::init();')
def source():
    return harness(integrate(al()),'Phase',stats=r'''fprintf(stderr,"Phase %.7g %.7g %.7g %.7g\n",Phase::elapsed,Phase::err,Phase::high,Phase::bonus);''')
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--variants',default='0,1,2,3,4,5,6,7,8,9,10,11,12');p.add_argument('--dev',default='1');p.add_argument('--slots',type=int,default=2)
    p.add_argument('--seconds',type=float,default=2.2);p.add_argument('--label',default='t38')
    o=p.parse_args()
    if o.make:modes('T38',source(),range(13))
    if o.run:
        jobs=panel(['T38_'+k for k in o.variants.split(',')],dev(*map(int,o.dev.split(','))),o.seconds,[4481926803,814751733] if o.label=='t38' else [2055500573,803840321,97153651])
        execute(o.label,jobs,o.slots);report(o.label,'T38_0',True)
