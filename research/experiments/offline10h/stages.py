from bench10 import *
import hint,motion
def src():
    s=motion.add_motion(al(),(HERE/'stages.hpp').read_text())
    s=one(s,'initW();Learn::init();','initW();Learn::init();Motion::enter();')
    s=one(s,'Ledger::now=k;r.prepare','Ledger::now=k;Motion::choose(k);r.prepare')
    s=one(s,'if(r.highest< -1e10)break;double before=',r'''if(r.highest< -1e10)break;
    if(Motion::mode==13&&r.second> -1.e10){
        ++Motion::steps0;
        auto fit=[](Move q){return Motion::shift(q.a,q.b,q.c,q.d);};
        if(fit(r.backup)-fit(r.move)>r.highest-r.second){
            ++Motion::flip;swap(r.highest,r.second);swap(r.move,r.backup);swap(r.next,r.alternate);
        }
    }
    double before=''')
    return harness(s,'Motion',stats=r'''fprintf(stderr,"Motion %d %d %d\n",Motion::age,Motion::steps0,Motion::flip);''')
if __name__=='__main__':
    arg=argparse.ArgumentParser()
    arg.add_argument('--make',action='store_true');arg.add_argument('--run',action='store_true')
    arg.add_argument('--slots',type=int,default=3);arg.add_argument('--label',default='t04')
    arg.add_argument('--dev',default='1');arg.add_argument('--variants',default=','.join(map(str,range(17))))
    arg.add_argument('--seconds',type=float,default=2.2)
    opt=arg.parse_args()
    if opt.make:modes('T04',src(),range(17))
    if opt.run:
        group=dev(*map(int,opt.dev.split(',')));hint.prep(group)
        jobs=panel(['T04_'+v for v in opt.variants.split(',')],group,opt.seconds,[413724127,1015151251])
        execute(opt.label,jobs,opt.slots,extra=dict(GUIDE='build/cf2291/offline10h/hint/%CASE%.txt'))
        report(opt.label,'T04_0',True)
