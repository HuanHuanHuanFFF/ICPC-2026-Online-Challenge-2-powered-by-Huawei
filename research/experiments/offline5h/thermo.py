from trial import *
def add(s,header=None):
    if header is None:header=(HERE/'thermo.hpp').read_text()
    s=one(s,'void chained(double end){','\n'+header+'\nvoid chained(double end){')
    s=one(s,'if(changed&&kbest>orig+T/price*logt[rng()&65535])',
          'double endorsed=Thermo::enter(orig,kbest,changed,T);if(changed&&endorsed>orig+T/price*logt[rng()&65535])')
    return one(s,'exp(speed*(target-double(accepted)/attempt))','exp(Thermo::logstep(progress,target,accepted,attempt))')
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--start',type=int,default=0);p.add_argument('--count',type=int,default=16)
    p.add_argument('--time',type=float,default=2.1);p.add_argument('--slots',type=int,default=3)
    p.add_argument('--label',default='r20');p.add_argument('--until');p.add_argument('--modes',default='0,1,2,3,4,5,6,7,8,9')
    p.add_argument('--indices',default='6,7');o=p.parse_args()
    if o.make:aliases('R20',add_mode(add(al()),'Thermo'),range(10))
    if o.run:
        jobs=design(['R20_'+v for v in o.modes.split(',')],'dev',o.start,o.count,o.time,list(map(int,o.indices.split(','))))
        execute(o.label,jobs,o.slots,dt.datetime.fromisoformat(o.until).timestamp() if o.until else None,False)
    compare(o.label)
