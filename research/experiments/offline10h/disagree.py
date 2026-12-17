"""T77. Intervention with long and short forecasts; entirely endogenous at execution."""
from qview import parent,P
from bench10 import *
import odds
def header():
    arr=read(HERE/'evidence/t73-beta.csv')
    fields='bias mark old rare odds cone when distance moveX moveY hist last stable recent risk rank'.split()
    result=[]
    for k in ['clock_independent_long','clock_independent_self']:
        a=next(x for x in arr if x['name']==k)
        assert all(float(v)==0 for t,v in a.items() if t not in fields+['name'])
        result.append('{'+','.join('%.12g'%float(a[f]) for f in fields)+'}')
    return one((HERE/'disagree.hpp').read_text(),'PARAMS_HERE',',\n'.join(result))
def integrate(s):
    h=odds.calendar()+'\n'+(HERE/'odds.hpp').read_text()+'\n'+header()
    s=one(s,'void chained(double end){',h+'\nvoid chained(double end){')
    return one(s,'Flux::capture(progress);','if(!(chains&15))Disagree::tick(progress);Flux::capture(progress);')
def source():
    return harness(integrate(parent()),'Disagree',stats=r'''fprintf(stderr,"Oppose %d %d %d %d %.7g %.7g %.7g %.7g\n",Disagree::built,Disagree::size0,Disagree::applied,Disagree::rounds,Disagree::spent,Disagree::oldTime,Disagree::credit0,Disagree::peak);''')
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--run',action='store_true')
    a.add_argument('--variants',default=','.join(map(str,range(20))));a.add_argument('--dev',default='3');a.add_argument('--slots',type=int,default=1)
    a.add_argument('--seconds',type=float,default=2.2);a.add_argument('--label',default='t77')
    p=a.parse_args()
    if p.make:modes('T77',source(),range(20),parent=('V213',P))
    if p.run:
        j=panel(['T77_'+k for k in p.variants.split(',')],dev(*map(int,p.dev.split(','))),p.seconds,[81696851,512897621] if p.label=='t77' else [270384161,630829337])
        execute(p.label,j,p.slots);report(p.label,'T77_0',True)
