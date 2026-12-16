from bench10 import *
def branch(s):
    s=one(s,'void chained(double end){','\n'+(HERE/'branch.hpp').read_text()+'\nvoid chained(double end){')
    return one(s,'if(r.highest< -1e10)break;double before=', 'if(r.highest< -1e10)break;Branch::select(r,k,depth,progress);double before=')
def source():
    return harness(branch(al()),'Branch',stats=r'''fprintf(stderr,"Branch %lld %lld %.1f\n",Branch::total,Branch::changed,Branch::mass);''')
if __name__=='__main__':
    arg=argparse.ArgumentParser()
    arg.add_argument('--make',action='store_true');arg.add_argument('--run',action='store_true')
    arg.add_argument('--slots',type=int,default=3);arg.add_argument('--label',default='t03b')
    arg.add_argument('--dev',default='2');arg.add_argument('--variants',default='0,1,2,3,4,5,6,7')
    arg.add_argument('--seconds',type=float,default=2.2)
    opt=arg.parse_args()
    if opt.make:modes('T03B',source(),range(8))
    if opt.run:
        group=dev(*map(int,opt.dev.split(',')))
        jobs=panel(['T03B_'+v for v in opt.variants.split(',')],group,opt.seconds,[8163329,7241231])
        execute(opt.label,jobs,opt.slots)
        report(opt.label,'T03B_0',True)
