"""T55. Initial pivot sampling only. No modification of scores or subsequent repair scans."""
from bench10 import *
def integrate(s):
    s=one(s,'void chained(double end){',(HERE/'starter.hpp').read_text()+'\nvoid chained(double end){')
    s=one(s,'Repair r{};r.pivot=pick(n+1);','Starter::begin(progress);Repair r{};r.pivot=pick(n+1);')
    s=one(s,'auto w=[](int k){return W[cur.a[k]][cur.a[k+1]];};if(w(d)<w(r.pivot))r.pivot=d;',
          'if(Starter::priceAt(d)<Starter::priceAt(r.pivot))r.pivot=d;')
    s=one(s,'}++chains;int lo=n,hi=0;', '}Starter::take(r.pivot);++chains;int lo=n,hi=0;')
    return one(s,'Learn::sync();','Learn::sync();Starter::done(kbest>orig+1.e-12,cur.value()!=orig);')
def source():
    return harness(integrate(al()),'Starter',stats=r'''fprintf(stderr,"Start %d %d %d %d %d %d\n",Starter::stamp,Starter::changes,Starter::lit,Starter::chosen,Starter::swaps,Starter::improves);''')
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--variants',default=','.join(map(str,range(18))));p.add_argument('--dev',default='2');p.add_argument('--slots',type=int,default=1)
    p.add_argument('--seconds',type=float,default=2.2);p.add_argument('--label',default='t55')
    o=p.parse_args()
    if o.make:modes('T55',source(),range(18))
    if o.run:
        jobs=panel(['T55_'+k for k in o.variants.split(',')],dev(*map(int,o.dev.split(','))),o.seconds,[417592421,613796521] if o.label=='t55' else [18889571,3452394121])
        execute(o.label,jobs,o.slots);report(o.label,'T55_0',True)
