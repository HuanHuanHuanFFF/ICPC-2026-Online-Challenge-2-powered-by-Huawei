from trial import *
def experiment():
    t=one(al(),'void chained(double end){',(HERE/'arcprice.hpp').read_text()+'\nvoid chained(double end){')
    t=one(t,'initW();Learn::init();','initW();if(cpu()+.5<end)ArcPrice::init();Learn::init();')
    return add_mode(t,'ArcPrice',r'''fprintf(stderr,"ArcPrice %.6f %lld %lld\n",ArcPrice::used,ArcPrice::tight,ArcPrice::regret);''')
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--start',type=int,default=32);p.add_argument('--count',type=int,default=16)
    p.add_argument('--time',type=float,default=2.3);p.add_argument('--slots',type=int,default=2)
    p.add_argument('--label',default='r30');p.add_argument('--until')
    p.add_argument('--modes',default='0,1,2,3,4,5,6,7,8,9');p.add_argument('--indices',default='1,4')
    o=p.parse_args()
    if o.make:aliases('R30',experiment(),range(10))
    if o.run:
        jobs=design(['R30_'+v for v in o.modes.split(',')],'dev',o.start,o.count,o.time,list(map(int,o.indices.split(','))))
        execute(o.label,jobs,o.slots,dt.datetime.fromisoformat(o.until).timestamp() if o.until else None,False)
    compare(o.label)
