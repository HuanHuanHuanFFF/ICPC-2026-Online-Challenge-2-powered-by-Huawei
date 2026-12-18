"""T20. Offline reference improvement only. Never package with a submission."""
from bench10 import *
from throughput.modify import modify
import motion,publish
DIR=WORK/'elite';DIR.mkdir(exist_ok=True)
def roots():
    archive=OLD/'findings'/'reference'
    start={r['case']:r['order'] for r in map(json.loads,(archive/'frontier.jsonl').read_text().splitlines())}
    for row in read(HERE/'evidence'/'cp-valid.csv'):
        start[row['case']]=list(map(int,row['order'].split()))
    return start
def material(group,src=None,base='root'):
    orders=src or roots()
    result={}
    dest=DIR/base;dest.mkdir(exist_ok=True)
    for c in group:
        z,h=run.readcase(c);u=orders[c]
        v=bench.score(z,[x-1 for x in u])
        assert v['status']=='ok'
        result[c]=v['score']
        # Closest by value among structurally distinct independent hundred-second teachers.
        candidates=[]
        for name in run.BASE:
            p=CACHE/'runs'/'ref'/(run.key((name,c,100,run.SEED[7]))+'.json')
            j=json.loads(p.read_text());assert j['input_sha']==h
            if j['order']!=u:candidates.append((j['score'],j['order']))
        other=max(candidates)[1] if candidates else u
        text=' '.join(map(str,u+other))+'\n';p=dest/(c+'.txt')
        if p.exists():assert p.read_text()==text
        else:p.write_text(text)
    return result
header=r'''
namespace Motion {
int mode,guide[N],pref[N],start[N],second[N];
double base,weight,offset;
inline double tilt(int a,int b,int c,int d){
 if(!weight)return 0;
 int t=(pref[b]-pref[a])*(d-b)+(pref[c]-pref[b])*(d-c-b+a)-(pref[d]-pref[c])*(c-a);
 return clamp(weight*t,-.95*edgeScale,.95*edgeScale);
}
void tick(double progress){
 weight=edgeScale*clamp((.80-progress)*5.,0.,1.)*(mode==4?.0006:mode==5?-.00013:mode==6?.00023:mode==7?.00022:0.);
}
void root(){
 auto f=fopen(getenv("ELITE"),"r");if(!f)abort();
 for(int t=1;t<=n;t++){
  int x;if(fscanf(f,"%d",&x)!=1||x<1||x>n)abort();
  cur.a[t]=x;start[x]=t;
 }
 for(int t=1;t<=n;t++){
  int x;if(fscanf(f,"%d",&x)!=1||x<1||x>n)abort();
  second[x]=t;
 }
 fclose(f);
 cur.assess();best=cheap=cur;bestVal=base=cur.value();feasible=true;
 assert(cur.c<=B);
 offset=mode==0?0.:mode==1?.32:mode==2?.57:mode==3?.76:mode==4?.12:.40;
 for(int i=1;i<=n;i++)guide[i]=mode==4?second[i]:mode==7?second[i]-start[i]:start[i];
}
}
'''
def source():
    s=motion.add_motion(al(),header)
    s=modify(publish.hall(s),'C')
    s=one(s,'double start=cpu(),blockT=heat*edgeScale;', 'double start=cpu(),blockT=heat*edgeScale*(1.-Motion::offset);')
    assert s.count('progress=(now-start)/(end-start);')==2
    s=s.replace('progress=(now-start)/(end-start);','progress=Motion::offset+(1.-Motion::offset)*(now-start)/(end-start);')
    s=s[:s.index('int main(){')]+r'''
int main(){
 read();Motion::root();
 if(n>1){
    for(int i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);
    Trim::run();reset();lists(Q+n*85000.);initSpan();chained(LIMIT);
 }
 auto& res=feasible?best:cheap;
 for(int i=1;i<=n;i++)printf("%d%c",res.a[i]," \n"[i==n]);
}
'''
    return harness(s,'Motion',stats=r'''fprintf(stderr,"Seed %.10f %.10f\n",Motion::base,bestVal);''')
def summary(label,vals):
    rows=load(label)
    result=[];by=collections.defaultdict(list)
    for x in rows:
        c=x['case'];k=x['version'];u=vals[c];d=x['score']-u
        assert d>=-1e-8,(label,c,k,d)
        result.append(dict(case=c,version=k,seconds=x['seconds'],seed=x['seed'],score=x['score'],base=u,delta=d,cpu=x['cpu'],wall=x['wall'],steps=x['steps'],peak_ws=x['peak_ws'],input_sha=x['input_sha'],src=x['source_sha'],order=' '.join(map(str,x['order']))))
        by[k].append(d)
    if rows:write(HERE/'evidence'/(label+'.csv'),result)
    for k,d in sorted(by.items()):
        print(k,len(d),sum(x>1e-9 for x in d),round(statistics.mean(d),6),round(sum(d)-max(d),6))
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--slots',type=int,default=2);p.add_argument('--dev',default='0');p.add_argument('--label',default='t20')
    p.add_argument('--time',type=float,default=6.);p.add_argument('--variants',default=','.join(map(str,range(8))))
    p.add_argument('--seed',type=int,default=8451261279431)
    a=p.parse_args()
    if a.make:modes('T20',source(),range(8))
    group=dev(*map(int,a.dev.split(',')));v=material(group)
    if a.run:
        j=panel(['T20_'+k for k in a.variants.split(',')],group,a.time,[a.seed])
        execute(a.label,j,a.slots,extra=dict(ELITE='build/cf2291/offline10h/elite/root/%CASE%.txt'))
    summary(a.label,v)
