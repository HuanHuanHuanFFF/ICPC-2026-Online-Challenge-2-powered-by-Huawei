"""Only endogenous anchor and direction fields. No external file, order or observation."""
from trial import *
def add_motion(s,header=None):
    if header is None:header=(HERE/'motion.hpp').read_text()
    s=one(s,'int ix[N],po[N]','extern double edgeScale;\n'+header+'\nint ix[N],po[N]')
    s=one(s,'ix[x]=i;po[i]=','ix[x]=i;Motion::pref[i]=Motion::pref[i-1]+Motion::guide[x];po[i]=')
    s=one(s,'int u=po[b],v=pp[b];','int u=po[b],v=pp[b],g0=Motion::pref[b];')
    s=one(s,'po[k]+=u;pp[k]+=v;','po[k]+=u;pp[k]+=v;Motion::pref[k]+=Motion::pref[b]-g0;')
    s=one(s,'if(paid>=0)h-=Ledger::toll[paid]*edgeScale;if(active&&h>second-extra)h+=add(a,b,b,d,x,y,z);',
            'h+=Motion::tilt(a,b,b,d);if(paid>=0)h-=Ledger::toll[paid]*edgeScale;if(active&&h>second-extra)h+=add(a,b,b,d,x,y,z);')
    s=one(s,'if(paid>=0)h-=Ledger::toll[paid]*edgeScale;if(active&&h>second-extra)h+=add(i-1,i,j-1,j,x,y,z,t);',
            'h+=Motion::tilt(i-1,i,j-1,j);if(paid>=0)h-=Ledger::toll[paid]*edgeScale;if(active&&h>second-extra)h+=add(i-1,i,j-1,j,x,y,z,t);')
    s=one(s,'if(rescue){++rok;',r'''z+=D>0?Motion::tilt(a,b,c,d):Motion::tilt(n-d,n-c,n-b,n-a);
       if(rescue){++rok;''')
    return one(s,'Flux::capture(progress);','Motion::tick(progress);Flux::capture(progress);')
def check_math():
    # Verify the direction and friction split for integer ranks including the two sentinel ends.
    r=random.Random(38248)
    for _ in range(10000):
        n=r.randint(5,500);p=list(range(1,n+1));q=p[:];r.shuffle(q)
        a,b,c,d=sorted(r.sample(range(n+1),4))
        if r.randrange(3)==0:c=b
        ans=p[:a]+p[c:d]+p[b:c]+p[a:b]+p[d:]
        diff=sum((k-q[x-1])**2 for k,x in enumerate(p,1))-sum((k-q[x-1])**2 for k,x in enumerate(ans,1))
        t=sum(q[a:b])*(d-b)+sum(q[b:c])*(d-c-b+a)-sum(q[c:d])*(c-a)
        assert 2*t==diff
        L=(b-a)*(d-b)**2+(c-b)*(d-c-b+a)**2+(d-c)*(c-a)**2
        assert L==sum((k-x)**2 for k,x in enumerate(ans,1))
        assert 2*t+L==2*sum((q[x-1]-x)*(k-x) for k,x in enumerate(ans,1))
    print('motion identity 10000')
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true');p.add_argument('--test',action='store_true')
    p.add_argument('--slots',type=int,default=3);p.add_argument('--until');p.add_argument('--label',default='r17motion')
    p.add_argument('--names',default=','.join(f'R17_{i}' for i in range(9)))
    p.add_argument('--start',type=int,default=32);p.add_argument('--count',type=int,default=16);p.add_argument('--time',type=float,default=2.2)
    p.add_argument('--indices',default='0,1');a=p.parse_args()
    if a.test:check_math()
    if a.make:
        s=add_mode(add_motion(al()),'Motion',r'''fprintf(stderr,"updates %d\n",Motion::updates);''')
        assert 'OFF_GUIDE' not in s and 'fopen(' not in s
        aliases('R17',s,range(9))
    if a.run:
        jobs=design(a.names.split(','),'dev',a.start,a.count,a.time,list(map(int,a.indices.split(','))))
        execute(a.label,jobs,a.slots,dt.datetime.fromisoformat(a.until).timestamp() if a.until else None,False)
    compare(a.label)
