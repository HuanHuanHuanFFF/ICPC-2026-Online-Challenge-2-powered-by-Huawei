from junction import *
import triad
from qview import parent,P
FOLD=WORK/'absorb';FOLD.mkdir(exist_ok=True)
def make():
    s=parent().split('int main(){')[0]
    s+=(HERE/'absorb.hpp').read_text()+'\n'+(HERE/'absorb_run.hpp').read_text()
    s+=r'''
int main(){
    read();
    auto in=fopen(getenv("ORDERS"),"r");
    int h,arm;assert(in&&fscanf(in,"%d%d",&h,&arm)==2);
    for(int i=0;i<h;i++){
        for(int j=1;j<=n;j++)assert(fscanf(in,"%d",&cur.a[j])==1);
        cur.assess();assert(cur.c<=B);
        Absorb::audit(arm);
    }
    fclose(in);
}
'''
    return compile_cpp('absorb',s,('V213',P))
def main(label,suite,group,count,mask):
    process=[];report=[];best=[]
    for c in group:
        if memory()<2000:print('drain',memory());break
        z,h,a,tags=triad.subset(c,suite,count)
        if not a:continue
        keys=[i for i in range(9) if mask>>i&1]
        path=FOLD/(label+'-'+c+'.txt')
        path.write_text(str(len(a))+' '+str(mask)+'\n'+'\n'.join(' '.join(map(str,x)) for x in a)+'\n')
        spec=dict(root=sha(path),code=exe_info('absorb')['source_sha'],h=h)
        keep=path.with_suffix('.json')
        if not keep.exists():
            t,out,err=invoke([BIN/'absorb.exe'],run.inputfile(c),dict(ORDERS=str(path)),timeout=180)
            assert t['exit']==0,(t,err)
            dump(keep,dict(spec=spec,log=out.decode(),time=t))
        v=json.loads(keep.read_text());assert v['spec']==spec
        process.append(dict(case=c,**v['time']))
        data=[]
        for (i,u),line in zip(itertools.product(range(len(a)),keys),v['log'].splitlines(),strict=True):
            t=line.split();assert (int(t[0]),int(t[1]))==(mask,u)
            calls,nodes,better,over,hits,x,y=map(int,t[3:10]);tim=float(t[2])
            new=list(map(int,t[11:])) if x else a[i];p=sol(z,a[i]);w=sol(z,new)
            assert w and w[2]<=z.B and w[3]>=p[3]-1.e-9
            assert abs(math.log(w[0])-w[1]*.000002-w[2]/z.B-float(t[10]))<1.e-9
            r=dict(case=c,key=tags[i][0],lag=tags[i][1],target=tags[i][2],mode=u,calls=calls,nodes=nodes,seconds=tim,
                   better=better,over=over,hits=hits,x=x,y=y,old=p[3],score=w[3],gain=w[3]-p[3])
            if x:best.append(dict(case=c,input_sha=h,key=tags[i][0],mode=u,score=w[3],gain=w[3]-p[3],order=' '.join(map(str,new))))
            report.append(r);data.append(r)
        print(c,len(a),v['time']['cpu'],round(max(x['gain'] for x in data),5),flush=True)
    for tail,items in [('time',process),('records',report),('winners',best)]:
        if items:write(HERE/'evidence'/(label+'-'+tail+'.csv'),items)
    for u in keys:
        a=[t for t in report if t['mode']==u]
        print(label,u,len(a),sum(t['gain']>1.e-9 for t in a),*(np.mean([t[k] for t in a]) for k in ['calls','nodes','seconds','gain']))
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--label',default='t82short');a.add_argument('--suite',default='short5')
    a.add_argument('--dev',default='0,1,2,3');a.add_argument('--count',type=int,default=5);a.add_argument('--mask',type=int,default=511)
    p=a.parse_args()
    if p.make:make()
    main(p.label,p.suite,dev(*map(int,p.dev.split(','))),p.count,p.mask)
