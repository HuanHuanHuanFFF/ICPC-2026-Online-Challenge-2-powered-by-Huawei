from bench10 import *
def add(s):
    s=one(s,'void chained(double end){',(HERE/'stream.hpp').read_text()+'\nvoid chained(double end){')
    return one(s,'Flux::capture(progress);','Stream::run(progress,end);Flux::capture(progress);')
def source():
    return harness(add(al()),'Stream',stats=r'''fprintf(stderr,"Stream %d %d %d %.8f %.8f %.8f\n",Stream::calls,Stream::changes,Stream::wins,Stream::total,Stream::saved,Stream::paid);''')
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--run',action='store_true')
    a.add_argument('--slots',type=int,default=2);a.add_argument('--dev',default='0');a.add_argument('--label',default='t31');a.add_argument('--seconds',type=float,default=4.52);a.add_argument('--variants',default=','.join(map(str,range(8))))
    v=a.parse_args()
    if v.make:modes('T31',source(),range(8))
    if v.run:
        jobs=panel(['T31_'+k for k in v.variants.split(',')],dev(*map(int,v.dev.split(','))),v.seconds,[702048131,117702741])
        execute(v.label,jobs,v.slots);report(v.label,'T31_0',True)
