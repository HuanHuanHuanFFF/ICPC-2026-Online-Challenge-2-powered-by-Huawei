"""T84. Apply the exact end routine of V214 to saved original full-program outputs."""
from junction import *
import check,ship_link
STAGE=WORK/'tail214';STAGE.mkdir(exist_ok=True)
def make():
    s=ship_link.full().decode().split('int main(){')[0]
    s+='''
int main(){
    read();auto f=fopen(getenv("FROM"),"r");assert(f);
    for(int i=1;i<=n;i++)assert(fscanf(f,"%d",&best.a[i])==1);
    fclose(f);best.assess();bestVal=best.value();feasible=true;
    LIMIT=cpu();double t=cpu();Absorb::finish();
    printf("%.9f %.13f",cpu()-t,bestVal);
    for(int i=1;i<=n;i++)printf(" %d",best.a[i]);puts("");
}
'''
    return compile_cpp('tail214',s,('V214',sha(check.file('V214'))))
def go(label,versions):
    exe=BIN/'tail214.exe';path=STAGE/(label+'.txt')
    rows=[];winners=[];E=HERE/'evidence';scorer=check.scorer()
    rec=read(E/(label+'-results.csv'));every=[x for i in range(3) for x in read(E/(label+'-judge-'+str(i)+'.csv'))]
    table={(x['case'],x['seed'],x['v']):x for x in rec}
    for x in every:
        c=x['case'];v=x['v']
        if v not in versions or x['admitted']!='1':continue
        r=table[c,x['seed'],v];p=check.loc(c);assert sha(p)==r['input_sha']
        path.write_text(x['order']+'\n');z=bench.parse(p);b=list(map(int,x['order'].split()));a=sol(z,b)
        assert abs(a[3]-float(x['score']))<1.e-9 and a[2]<=z.B
        t,out,err=invoke([exe],p,dict(FROM=str(path)))
        assert t['exit']==0,(t,err)
        q=out.decode().split();u=list(map(int,q[2:]));w=sol(z,u)
        assert w and w[2]<=z.B and w[3]>=a[3]-1.e-10
        assert abs(math.log(w[0])-w[1]*.000002-w[2]/z.B-float(q[1]))<1.e-9
        r0,r1=arcs(np.array([b,u]));changes=int(np.sum(r0!=r1))
        row=dict(case=c,v=v,seed=x['seed'],panel=r['panel'],family=r['family'],early_clock=float(r['os_lifetime']),extra=float(q[0]),
                 old=a[3],score=w[3],gain=w[3]-a[3],changes=changes,source=exe_info('tail214')['source_sha'],**t);rows.append(row)
        if changes:
            z0=dict(case=c,input_sha=r['input_sha'],seed=x['seed'],version=v+'-plus-link',order=u,**bench.score(z,np.array(u)-1))
            z0.update(check.check_record(z0,scorer));assert z0['verdict']=='valid'
            z0['order']=' '.join(map(str,u));winners.append(z0)
    write(E/(label+'-tail214.csv'),rows)
    if winners:write(E/(label+'-tail214-wins.csv'),winners)
    for v in versions:
        for label0 in ['standard','all']:
            a=[r for r in rows if r['v']==v and (r['panel']==label0 or label0=='all')]
            print(v,label0,len(a),sum(x['gain']>1.e-10 for x in a),np.mean([x['gain'] for x in a]),np.mean([x['extra'] for x in a]),max(x['extra'] for x in a))
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--versions',default='V213,AL262');a.add_argument('--panel',default='e2')
    p=a.parse_args()
    if p.make:make()
    go(p.panel,p.versions.split(','))
