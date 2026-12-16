from bench10 import *
import moments,grouping
DIR=WORK/'contact';DIR.mkdir(exist_ok=True)
def matrix(c):
    z,scale,P,W,mask,greedy=moments.readprob(c);n=z.n;x=np.arange(1,n+1)
    goal=np.argsort(grouping.archived(c,100,7))+1
    params=json.loads((CACHE/'moments/weights.json').read_text())
    mu=moments.predict_m(c,params)['rich']
    u=P@x;var=np.maximum(16.,P@(x*x)-u*u)
    m=(mu[:,None]+mu[None,:]-1)*.5
    g=(mu[:,None]-mu[None,:]+1)*.5*(var[None,:]-var[:,None])/(var[:,None]+var[None,:]+75.)
    b=P[:,:-1]@P[:,1:].T
    a=(P[:,:-1]*x[:-1])@P[:,1:].T
    joint=np.where(b>1.e-40,a/np.maximum(b,1.e-40)-m,0.)
    data=b''.join(np.rint(t).astype('<i4').tobytes() for t in [goal,mu,np.clip(g,-38.,38.),np.clip(joint,-38.,38.)])
    p=DIR/(c+'.dat')
    if p.exists():assert p.read_bytes()==data
    else:p.write_bytes(data)
    idx=np.argsort(goal)
    key=(idx[:-1],idx[1:])
    return dict(case=c,n=n,sha=sha(p),initial=np.mean(abs(m[key]-x[:-1])),gauss=np.mean(abs((m+g)[key]-x[:-1])),joint=np.mean(abs((m+joint)[key]-x[:-1])))
def add(s):
    s=one(s,'int ix[N],po[N]','extern double edgeScale;\n'+(HERE/'contact.hpp').read_text()+'\nint ix[N],po[N]')
    s=one(s,'lost[r]=E[a[r]][a[r+1]];','lost[r]=E[a[r]][a[r+1]];Contact::refresh(l,r);')
    s=one(s,'Learn::init();','Learn::init();Contact::init();')
    s=one(s,'Flux::capture(progress);','Contact::tick(progress);Flux::capture(progress);')
    for x,q in [('a,b,b,d,x,y,z','a,b,b,d'),('i-1,i,j-1,j,x,y,z,t','i-1,i,j-1,j')]:
        p='if(active&&h>second-extra)h+=add('+x+');'
        s=one(s,p,'if(Contact::weight&&h>second-(active?extra:0.)-Contact::limit)h+=Contact::bias('+q+');'+p)
    loc='if(f.active&&z>f.highest-f.extra)z+='
    s=one(s,loc,'if(Contact::weight&&z>f.highest-(f.active?f.extra:0.)-Contact::limit)z+=D>0?Contact::bias(a,b,c,d):Contact::bias(n-d,n-c,n-b,n-a);'+loc)
    return s
def source():
    return harness(add(al()),'Contact',stats=r'''fprintf(stderr,"Contact %.6f %d %.4f\n",Contact::spent,Contact::calls,Contact::check);''')
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--run',action='store_true');a.add_argument('--prep',action='store_true')
    a.add_argument('--slots',type=int,default=2);a.add_argument('--dev',default='2');a.add_argument('--label',default='t32');a.add_argument('--seconds',type=float,default=2.2);a.add_argument('--variants',default=','.join(map(str,range(13))))
    v=a.parse_args();group=dev(*map(int,v.dev.split(',')))
    if v.make:modes('T32',source(),range(13))
    if v.prep:write(HERE/'evidence'/(v.label+'-material.csv'),[matrix(c) for c in group])
    if v.run:
        jobs=panel(['T32_'+k for k in v.variants.split(',')],group,v.seconds,[746108913,29714471])
        execute(v.label,jobs,v.slots,extra=dict(CONTACT='build/cf2291/offline10h/contact/%CASE%.dat'));report(v.label,'T32_0',True)
