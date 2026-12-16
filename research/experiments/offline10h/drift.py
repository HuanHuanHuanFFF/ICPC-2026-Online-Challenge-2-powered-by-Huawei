from bench10 import *
import motion
def raw():
    s=motion.add_motion(al(),(HERE/'drift.hpp').read_text())
    # Refresh uses the number of nontrivial accepted changes, not wall-clock repetitions.
    s=one(s,'Motion::tick(progress);Flux::capture(progress);','Flux::capture(progress);')
    s=one(s,'Learn::sync();','Learn::sync();if(cur.value()!=orig)Motion::tick(progress);')
    return s
def source():
    return harness(raw(),'Motion',stats=r'''fprintf(stderr,"Drift %d %.5f %.5f\n",Motion::updates,Motion::dist,Motion::lab);''')
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--slots',type=int,default=3);p.add_argument('--dev',default='1');p.add_argument('--label',default='t25')
    p.add_argument('--seconds',type=float,default=2.2);p.add_argument('--variants',default=','.join(map(str,range(15))))
    a=p.parse_args()
    if a.make:modes('T25',source(),range(15))
    if a.run:
        j=panel(['T25_'+k for k in a.variants.split(',')],dev(*map(int,a.dev.split(','))),a.seconds,[534851789,619831321])
        execute(a.label,j,a.slots)
        report(a.label,'T25_0',True)
