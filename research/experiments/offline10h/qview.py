"""T72. Paid historical cycle interventions, parent V213, no sidecars."""
from bench10 import *
import publish
P='951fc1aea9ad4b0d2e36b42437fbd3684032459875f4d32faa5b15d9aac0d548'
def parent():
    assert sha(publish.file('V213'))==P
    return publish.full('V213').decode()
def integrate(s):
    h=(HERE/'circulation.hpp').read_text()+'\n'+(HERE/'qview.hpp').read_text()
    s=one(s,'void chained(double end){',h+'\nvoid chained(double end){')
    return one(s,'Flux::capture(progress);','if((chains&15)==0)QView::tick(progress);Flux::capture(progress);')
def source():
    return harness(integrate(parent()),'QView',stats=r'''fprintf(stderr,"QView %d %d %d %d %d\n",QView::visits,QView::epochs,QView::support,QView::noteCount,QView::tried);''')
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--variants',default=','.join(map(str,range(19))));p.add_argument('--dev',default='1');p.add_argument('--slots',type=int,default=1)
    p.add_argument('--seconds',type=float,default=2.2);p.add_argument('--label',default='t72')
    o=p.parse_args()
    if o.make:modes('T72',source(),range(19),parent=('V213',P))
    if o.run:
        jobs=panel(['T72_'+k for k in o.variants.split(',')],dev(*map(int,o.dev.split(','))),o.seconds,[191396309,4012987041] if o.label=='t72' else [27993157,682950091])
        execute(o.label,jobs,o.slots);report(o.label,'T72_0',True)
