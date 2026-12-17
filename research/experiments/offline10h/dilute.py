"""T61. Offer-only sparse hints on first breakthroughs from the strong T43 roots."""
from thread_hint import transitions,minimal,sol
from bench10 import *
import elite
AREA=WORK/'dilute';AREA.mkdir(exist_ok=True)
def source():
    s=one(elite.source(),'namespace Motion {','extern int W[N][N];\nnamespace Motion {')
    l=s.index('void tick(double progress){');r=s.index('int ix[N],po[N]',l)
    s=s[:l]+r'''
int pairs0[N][2],size0,signed0;
void tick(double p){
    int m=mode%100;
    weight=(m==1||m==2||m==3||m==13)?edgeScale*(m==2?.0009:.0006)*clamp((.94-p)*6.,0.,1.):0.;
}
void root(){
    char tmp[480];snprintf(tmp,sizeof(tmp),"%s-%d.txt",getenv("HELPROOT"),mode);
    auto f=fopen(tmp,"r");if(!f)abort();
    for(int i=1;i<=n;i++)if(fscanf(f,"%d",&cur.a[i])!=1)abort();
    for(int i=1;i<=n;i++)if(fscanf(f,"%d",&guide[i])!=1)abort();
    if(fscanf(f,"%d%d",&signed0,&size0)!=2)abort();
    for(int i=0;i<size0;i++)if(fscanf(f,"%d%d",pairs0[i],pairs0[i]+1)!=2)abort();
    fclose(f);cur.assess();best=cheap=cur;bestVal=base=cur.value();feasible=true;
    offset=.57;assert(cur.c<=B);
}
void patch(){
    int bump=lround(signed0*.5*edgeScale);
    for(int i=0;i<size0;i++)W[pairs0[i][0]][pairs0[i][1]]+=bump;
}
}
'''+s[r:]
    return one(s,'fluxCredit();Learn::init();','fluxCredit();Motion::patch();Learn::init();')
def edges(p):
    return set(zip([0]+p,p+[0]))
def prepare():
    files=[];targets={}
    for c,tag,t,p,q in transitions(False):
        z,h=run.readcase(c);n=len(p);a=edges(p);b=edges(q);g=sol(z,p)[-1];y=sol(z,q)[-1]
        j=int(tag[-1])*100
        rnd=random.Random(17736583+int(h[:5],16)+j)
        def scrambled(x):return rnd.sample(sorted(x),len(x))
        broken=scrambled(a-b);new=scrambled(b-a);old=scrambled(a)
        marked,_,_=minimal(p,q,1)
        r=np.argsort(np.array(p)-1)+1;s=np.argsort(np.array(q)-1)+1
        alert=np.argsort(-abs(r-s),kind='stable')[:16]
        targets[c,j]=(t,g,y,p,q)
        for i in range(17):
            price=np.zeros(n,dtype=int);items=[];sign=0
            if i==1:price=s
            if i==2:price=np.sign(s-r)*16
            if i==3:price=(s-1)//32*32+16
            if i==4:items=sorted(b);sign=1
            if i==5:items=broken;sign=-1
            if i==6:items=new;sign=1
            if 7<=i<=9:items=new[:[8,24,64][i-7]];sign=1
            if 10<=i<=12:items=broken[:[8,24,64][i-10]];sign=-1
            if i==13:price[alert]=np.sign((s-r)[alert])*32
            if i==14:items=[(x,y0) for x,y0 in sorted(a) if x in marked];sign=-1
            if i==15:items=old[:64];sign=-1
            if i==16:items=sorted(a&b);sign=1
            name=AREA/(c+'-'+str(i+j)+'.txt')
            text=' '.join(map(str,p+price.tolist()+[sign,len(items)]+list(sum(items,()))))+'\n'
            if name.exists():assert name.read_text()==text
            else:name.write_text(text,newline='\n')
            files.append(dict(case=c,source=tag,mode=i,rate=sign,edges=len(items),jobs=int(np.sum(price!=0)),sha=sha(name)))
    return targets,files
def summary(label,ref):
    rows=[]
    for x in load(label):
        k=int(x['version'].split('_')[-1]);i=k%100;c=x['case']
        t,s,b,p,q=ref[c,k-i];y=x['score']
        assert x['status']=='ok' and y>=s-1.e-9
        rows.append(dict(case=c,source='T43_'+str(k//100),mode=i,seed=x['seed'],seconds=x['seconds'],wait=t,root=s,target=b,gain=y-s,won=int(y-s>1.e-9),
                      hit=int(y>=b-1.e-9),same=int(x['order']==q),fraction=min(1.,max(0.,(y-s)/(b-s))),score=y,source_sha=x['source_sha'],order=' '.join(map(str,x['order'])),input_sha=x['input_sha']))
    write(HERE/'evidence'/(label+'-out.csv'),rows)
    results=[]
    for i in sorted({x['mode'] for x in rows}):
        a=[x for x in rows if x['mode']==i]
        item=dict(mode=i,n=len(a),**{k:sum(x[k] for x in a) for k in ['won','hit','same']},avg=np.mean([x['gain'] for x in a]),capture=np.mean([x['fraction'] for x in a]))
        print(item,flush=True);results.append(item)
    write(HERE/'evidence'/(label+'-summary.csv'),results)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--variants',default=','.join(map(str,range(17))));p.add_argument('--slots',type=int,default=1)
    p.add_argument('--seconds',type=float,default=2.);p.add_argument('--label',default='t61')
    o=p.parse_args()
    v,files=prepare();write(HERE/'evidence'/(o.label+'-hints.csv'),files)
    tools0=[200+i for i in range(17)]+[800+i for i in range(17)]
    if o.make:modes('T61',source(),tools0)
    if o.run:
        jobs=[];r=random.Random(29513073)
        for seed in [76319577803,1917389231]:
            a=list(v);r.shuffle(a)
            for c,j in a:
                z=[j+int(k) for k in o.variants.split(',')];r.shuffle(z)
                jobs.extend([('T61_'+str(k),c,o.seconds,seed) for k in z])
        execute(o.label,jobs,o.slots,extra=dict(HELPROOT='build/cf2291/offline10h/dilute/%CASE%'))
        report(o.label,'T61_200',True)
        summary(o.label,v)
