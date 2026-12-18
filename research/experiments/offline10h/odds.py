from bench10 import *
def calendar():
    s=build.original('A299').read_text()
    h=s[s.index('namespace Cal{'):s.index('namespace Signal{')]
    h=h[:h.index('void combine(){')]+h[h.index('void fit(){'):]
    return one(h,'}}combine();}}','}}}}').replace('invB/ES','invB/edgeScale')
def source():
    s=one(al(),'void chained(double end){',calendar()+'\n'+(HERE/'odds.hpp').read_text()+'\nvoid chained(double end){')
    s=one(s,'initW();Learn::init();','initW();Odds::patch();Learn::init();')
    return harness(s,'Odds',stats=r'''fprintf(stderr,"Odds %.5f %.5f %d %.6f\n",Odds::sec,Odds::tot,Odds::trigger,Odds::excess);''')
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--label',default='t16');p.add_argument('--slots',type=int,default=3)
    p.add_argument('--dev',default='3');p.add_argument('--variants',default='0,1,2,3,4,5,6,7,8')
    p.add_argument('--seconds',type=float,default=4.52);a=p.parse_args()
    if a.make:modes('T16',source(),range(9))
    if a.run:
        j=panel(['T16_'+k for k in a.variants.split(',')],dev(*map(int,a.dev.split(','))),a.seconds,[609252293,4312721] if a.label=='t16' else [3475901381,401850619,71028197])
        execute(a.label,j,a.slots)
        report(a.label,'T16_0',True)
