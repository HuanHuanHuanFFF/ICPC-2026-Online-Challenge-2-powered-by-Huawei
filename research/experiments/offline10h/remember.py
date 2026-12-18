from bench10 import *
def source():
    s=one(al(),'void retain(){','namespace Catalog{void hit(bool);}void retain(){')
    s=one(s,'best=cur;bestVal=v;','best=cur;bestVal=v;Catalog::hit(false);')
    s=one(s,'void chained(double end){','\n'+(HERE/'remember.hpp').read_text()+'\nvoid chained(double end){')
    s=one(s,'Flux::capture(progress);','Catalog::tick(progress);Flux::capture(progress);')
    return harness(s,'Catalog',stats=r'''fprintf(stderr,"Catalog %d %d %d %d\n",Catalog::k,Catalog::epoch,Catalog::refresh,Catalog::notes);''')
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--slots',type=int,default=3);p.add_argument('--dev',default='0');p.add_argument('--label',default='t19')
    p.add_argument('--seconds',type=float,default=2.2);p.add_argument('--variants',default=','.join(map(str,range(11))))
    a=p.parse_args()
    if a.make:modes('T19',source(),range(11))
    if a.run:
        group=dev(*map(int,a.dev.split(',')))
        j=panel(['T19_'+k for k in a.variants.split(',')],group,a.seconds,[815902121,513601243] if a.label=='t19' else [520999257,782739945])
        execute(a.label,j,a.slots)
        report(a.label,'T19_0',True)
