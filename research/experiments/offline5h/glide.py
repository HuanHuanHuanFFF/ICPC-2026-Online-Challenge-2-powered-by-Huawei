"""Paid integration of ordered rotations into AL262."""
from trial import *
def add(s):
    s=one(s,'void chained(double end){','\n'+(HERE/'glide.hpp').read_text()+'\nvoid chained(double end){')
    s=one(s,'if(reroute.valid){using namespace Recourse;',r'''if(!k&&Glide::fire(r,progress,book,wait)){
        trail[0].b=1;trail[0].c=2;lo=0;hi=n;
        retain();++steps;kbest=cur.value();keep=cur;changed=1;Learn::sample(r.pivot,kbest);
        continue;
    }if(reroute.valid){using namespace Recourse;''')
    s=one(s,'{cur=keep;if(kbest!=orig)','{if(Glide::active){++Glide::accepts;if(bestVal>record)++Glide::records;}cur=keep;if(kbest!=orig)')
    return s
def make():
    s=add_mode(add(al()),'Glide',r'''fprintf(stderr,"Glide %lld %lld %lld %lld %lld %lld %lld %lld\n",Glide::calls,Glide::paths,Glide::installed,Glide::accepts,Glide::records,Glide::span,Glide::invalid,Glide::feebad);''')
    aliases('R14',s,range(7))
def analyze(label):
    data=load(label)
    compare(label)
    for v in sorted(set(r['version'] for r in data)):
        a=[r for r in data if r['version']==v]
        stats=np.array([list(map(int,r['diagnostics'].splitlines()[0].split()[1:])) for r in a])
        c,p,i,u,w,s,k,b=stats.sum(axis=0);chains=sum(r['loops'] for r in a)
        print(v,len(a),'eligible',c,'installed',i,'rate',round(i/max(1,chains),4),'accepted',u,
              'improved',w,'size',round(s/max(1,i),3),'invalid',k,'budget',b)
        assert not k
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--label',default='r14dev');p.add_argument('--names',default='R14_0,R14_1,R14_2,R14_3,R14_4,R14_5,R14_6')
    p.add_argument('--start',type=int,default=0);p.add_argument('--count',type=int,default=16)
    p.add_argument('--slots',type=int,default=3);p.add_argument('--time',type=float,default=2.)
    p.add_argument('--indices',default='0,1');p.add_argument('--until')
    opt=p.parse_args()
    if opt.make:make()
    if opt.run:
        jobs=design(opt.names.split(','),'dev',opt.start,opt.count,opt.time,list(map(int,opt.indices.split(','))))
        execute(opt.label,jobs,opt.slots,dt.datetime.fromisoformat(opt.until).timestamp() if opt.until else None,False)
    analyze(opt.label)
