"""T53. Compare top two, all offers, location, sign reversals and stopping only."""
from bench10 import *
def integrate(s):
    s=one(s,'struct Repair {',(HERE/'reclaim.hpp').read_text()+'\nstruct Repair {')
    s=one(s,'if(estimate>seen*edgeScale){','if(estimate>seen*edgeScale){Reclaim::record(x,y,gap,estimate);')
    s=one(s,'inline void offer(double h,int a,int b,int c,int d,int nx){',r'''inline void offer(double h,int a,int b,int c,int d,int nx){
if(Reclaim::all()){h+=Reclaim::cost(a,b,c,d,nx,beta);if(h<=second)return;}
''')
    s=one(s,'if(z>f.highest){',r'''if(Reclaim::all()&&z>f.highest){
    int wp=weak==v?a:weak==w?a+d-b:weak==m?d:a+d-c;
    z+=D>0?Reclaim::cost(a,b,c,d,wp,f.beta):Reclaim::cost(n-d,n-c,n-b,n-a,n-wp,f.beta);
}
if(z>f.highest){''')
    s=one(s,'if(k)Site::note(r.pivot,r.highest);','Reclaim::choice(r);if(k)Site::note(r.pivot,r.highest);')
    s=one(s,'if(residual<-(cut*edgeScale+branchTax*T)','if(Reclaim::mode>=5&&Reclaim::mode<=7)residual+=Reclaim::tail(r.pivot);if(residual<-(cut*edgeScale+branchTax*T)')
    s=one(s,'trail[k]=q;q.eval();',r'''trail[k]=q;q.eval();
#ifdef CHECK_RECLAIM
int owing=Reclaim::arcId(q.a,q.b,q.c,q.d,r.next);
#endif
''')
    return one(s,'retain();r.pivot=r.next;',r'''retain();r.pivot=r.next;
#ifdef CHECK_RECLAIM
assert(owing==cur.a[r.pivot]*N+cur.a[r.pivot+1]);
#endif
''')
def source():
    return harness(integrate(al()),'Reclaim',stats=r'''fprintf(stderr,"Arc %lld %lld %lld %lld %lld %.5g %.5g\n",Reclaim::samples,Reclaim::pairs,Reclaim::lit,Reclaim::used,Reclaim::flips,Reclaim::mean/edgeScale,sqrt(Reclaim::meanSq)/edgeScale);''')
if __name__=='__main__':
    p=argparse.ArgumentParser()
    for k in ['make','run','test']:p.add_argument('--'+k,action='store_true')
    p.add_argument('--variants',default=','.join(map(str,range(14))));p.add_argument('--dev',default='3');p.add_argument('--slots',type=int,default=1)
    p.add_argument('--seconds',type=float,default=2.2);p.add_argument('--label',default='t53')
    o=p.parse_args();tag='T53V' if o.test else 'T53'
    if o.make:modes(tag,source(),range(14),flags=['-O2','-std=gnu++23']+(['-DCHECK_RECLAIM'] if o.test else []))
    if o.run:
        jobs=panel([tag+'_'+k for k in o.variants.split(',')],dev(*map(int,o.dev.split(','))),o.seconds,[489914155,136935661] if o.label=='t53' else [56340829] if o.test else [146311271,888154813])
        execute(o.label,jobs,o.slots);report(o.label,tag+'_0',True)
