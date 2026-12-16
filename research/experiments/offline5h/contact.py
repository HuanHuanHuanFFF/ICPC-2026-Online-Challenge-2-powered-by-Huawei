from trial import *
def compose(s):
    s=one(s,'void chained(double end){','\n'+(HERE/'contact.hpp').read_text()+'\nvoid chained(double end){')
    return one(s,'if(cpu()+1<end)Signal::calibrate();','if(cpu()+1<end){Signal::calibrate();Contact::fit();}')
def make_lab():
    s=add_mode(compose(build.original('A299').read_text()),'Contact',r'''fprintf(stderr,"Contact %lld %lld %.6f\n",Contact::used,Contact::load,Contact::spent);''')
    aliases('R22',s,range(9),'A299')
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--start',type=int,default=32);p.add_argument('--count',type=int,default=16)
    p.add_argument('--time',type=float,default=2.2);p.add_argument('--slots',type=int,default=3)
    p.add_argument('--label',default='r22');p.add_argument('--until')
    p.add_argument('--modes',default='0,1,2,3,4,5,6,7,8');p.add_argument('--indices',default='4,7')
    o=p.parse_args()
    if o.make:make_lab()
    if o.run:
        jobs=design(['R22_'+v for v in o.modes.split(',')],'dev',o.start,o.count,o.time,list(map(int,o.indices.split(','))))
        execute(o.label,jobs,o.slots,dt.datetime.fromisoformat(o.until).timestamp() if o.until else None,False)
    compare(o.label)
