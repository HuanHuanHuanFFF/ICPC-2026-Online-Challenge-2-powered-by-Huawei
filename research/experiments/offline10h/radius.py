from bench10 import *
import motion,hint
def source():
    s=motion.add_motion(al(),(HERE/'radius.hpp').read_text())
    s=one(s,'initW();Learn::init();','initW();Learn::init();Motion::enter();')
    return harness(s,'Motion',stats=r'''fprintf(stderr,"Geo %d %.8g\n",Motion::age,Motion::scale);''')
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--run',action='store_true')
    a.add_argument('--slots',type=int,default=2);a.add_argument('--label',default='t27b')
    a.add_argument('--dev',default='0');a.add_argument('--variants',default=','.join(map(str,range(14))))
    a.add_argument('--seconds',type=float,default=2.2)
    v=a.parse_args()
    if v.make:modes('T27B',source(),range(14))
    if v.run:
        group=dev(*map(int,v.dev.split(',')));hint.prep(group)
        jobs=panel(['T27B_'+k for k in v.variants.split(',')],group,v.seconds,[893720121,749911393])
        execute(v.label,jobs,v.slots,extra=dict(GUIDE='build/cf2291/offline10h/hint/%CASE%.txt'))
        report(v.label,'T27B_0',True)
