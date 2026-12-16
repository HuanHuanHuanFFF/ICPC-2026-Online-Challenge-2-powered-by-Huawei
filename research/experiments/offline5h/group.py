from trial import *
def expr():
    raw=one(al(),'struct Repair {',(HERE/'group.hpp').read_text()+'\nstruct Repair {')
    raw=one(raw,'Repair r{};r.pivot=pick(n+1);','Coupling::chainSalt=Coupling::key(uint32_t(seed>>32));Repair r{};r.pivot=pick(n+1);')
    raw=one(raw,'r.prepare(wait,k+2<depth,k);r.scan();','Coupling::tag=Coupling::key(uint32_t(seed>>32));r.prepare(wait,k+2<depth,k);r.scan();')
    a='-coeff*dc+temp*jitter();'
    assert raw.count(a)==2
    for b in ['three(a,b,d,x,y,z,weak)','four(i,j,x,y,z,t,weak)']:
        raw=raw.replace(a,'-coeff*dc+temp*Coupling::'+b+';',1)
    return add_mode(raw,'Coupling')
def register():aliases('R27',expr(),range(10))
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--start',type=int,default=16);p.add_argument('--count',type=int,default=16)
    p.add_argument('--time',type=float,default=2.2);p.add_argument('--slots',type=int,default=2)
    p.add_argument('--label',default='r27');p.add_argument('--until')
    p.add_argument('--modes',default='0,1,2,3,4,5,6,7,8,9');p.add_argument('--indices',default='4,6')
    o=p.parse_args()
    if o.make:register()
    if o.run:
        jobs=design(['R27_'+v for v in o.modes.split(',')],'dev',o.start,o.count,o.time,list(map(int,o.indices.split(','))))
        execute(o.label,jobs,o.slots,dt.datetime.fromisoformat(o.until).timestamp() if o.until else None,False)
    compare(o.label)
