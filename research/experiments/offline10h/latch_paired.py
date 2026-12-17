"""Replay only the last two additions of V215 on actual V213 E4 endings."""
from junction import *
import check,publish
def make():
    src=publish.full('V215').decode().split('int main(){')[0]+r'''
int main(){
    read();
    auto f=fopen(getenv("ROOTS"),"r");int rows;
    assert(f&&fscanf(f,"%d",&rows)==1);
    for(int k=0;k<rows;k++){
        for(int i=1;i<=n;i++)assert(fscanf(f,"%d",&best.a[i])==1);
        best.assess();bestVal=best.value();feasible=true;
        LIMIT=cpu();Absorb::finish();
        double t=cpu()-LIMIT;
        printf("%d %.7f %.14f",k,t,bestVal);
        for(int i=1;i<=n;i++)printf(" %d",best.a[i]);puts("");
        LockPair::finish();
        printf("%d %.7f %.14f",k,cpu()-LIMIT,bestVal);
        for(int i=1;i<=n;i++)printf(" %d",best.a[i]);puts("");
    }
    fclose(f);
}
'''
    return compile_cpp('postPair',src,('V215',sha(publish.file('V215'))))
def main(label):
    e=HERE/'evidence';folder=WORK/'runs'/label
    records=read(e/(label+'-results.csv'))
    pool=collections.defaultdict(list)
    for v in records:
        if v['v']=='V213':pool[v['case']].append(v)
    exe=make();judge=check.scorer()
    rows=[];wins=[];times=[]
    temp=WORK/'paired-roots.txt'
    for c,rs in pool.items():
        zz=check.loc(c);h=sha(zz);z=bench.parse(zz);a=[]
        for r in rs:
            path=folder/(run.key((r['binary'],c,4.52,0))+'.json')
            j=json.loads(path.read_text())
            assert j['input_sha']==h==r['input_sha'] and j['source_sha']==r['source_sha']
            assert j['status']=='ok' and r['admitted']=='1'
            a.append(j['order'])
        temp.write_text(str(len(a))+'\n'+'\n'.join(' '.join(map(str,p))for p in a)+'\n')
        t,out,err=invoke([exe],zz,dict(ROOTS=str(temp)),timeout=40);assert not t['exit'],(t,err)
        times.append(dict(case=c,**t))
        lines=out.decode().splitlines();assert len(lines)==2*len(a)
        for k,r in enumerate(rs):
            x=a[k];last=sol(z,x)[-1];t0=0.
            assert abs(last-float(r['points']))<1.e-9
            for b in range(2):
                bits=lines[2*k+b].split();assert k==int(bits[0])
                p=list(map(int,bits[3:]));u=sol(z,p)
                assert u and u[2]<=z.B and u[3]>=last-1.e-10 and abs(math.log(u[0])-u[1]/500000-u[2]/z.B-float(bits[2]))<1.e-9
                rows.append(dict(case=c,panel=r['panel'],seed=r['seed'],layer=b+1,root=float(r['points']),score=u[3],gain=u[3]-last,time=float(bits[1])-t0))
                t0=float(bits[1])
                if u[3]>last+1.e-11:
                    rec=dict(case=c,seed=r['seed'],version='tail'+str(214+b),input_sha=h,order=p,**bench.score(z,np.array(p)-1))
                    rec.update(check.check_record(rec,judge));assert rec['verdict']=='valid'
                    rec['order']=' '.join(map(str,p));wins.append(rec)
                last=u[3]
    for k,v in [('layers',rows),('wins',wins),('time',times)]:
        if v:write(e/(label+'-post-'+k+'.csv'),v)
    for k in (1,2):
        a=[r for r in rows if r['layer']==k];print(k,len(a),sum(x['gain']>1.e-10 for x in a),*[np.mean([r[t]for r in a])for t in ['gain','time']])
if __name__=='__main__':main('e4')
