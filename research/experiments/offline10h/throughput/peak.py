"""Default: certificate of the 15 archived bridges. --burst: additional local trace witnesses."""
from labfast import *
from verify_mosaic import cmp,info,split
def check(group):
    burst=group=='burst'
    start=time.process_time()
    rows={(r['case'],r['index']):r for r in read(HERE/('center-'+group+'.csv')) if r['valid']=='1'}
    src=(HERE/'whole.cpp').read_text().split('int main(){')[0]+(HERE/'break_check.cpp').read_text().split('void tiny(){')[0]
    src+=(HERE/'twolayer.cpp').read_text().split('void tiny(){')[0]
    src+='#include "center.hpp"\nusing twolayer::Wide;\nvoid write128(Wide x){'+(HERE/'center.cpp').read_text().split('void write128(Wide x){')[1].split('int main(){')[0]
    src+=(HERE/'peak.cpp').read_text()
    p=WORK/'peak.cpp';exe=p.with_suffix('.exe');p.write_text(src)
    if not burst or not exe.exists():
        run(['g++','-O3','-std=gnu++23','-I',str(HERE),str(p),'-o',str(exe)],subprocess.DEVNULL,{},'cc',10)
    inp=HERE/'center-wait.txt'
    if burst:
        mids={}
        for line in (WORK/'center-burst.txt').read_text().splitlines()[1:]:
            c,i,*v=line.split();mids[c,i]=v
        inp=WORK/'peak-burst.in'
        with inp.open('w') as f:
            for line in (WORK/'center-burst.in').read_text().splitlines():
                c,n,_,_,i,_,*x=line.split();j=int(n)
                if (c,i) in rows:print(c,i,n,*x[:j],*mids[c,i],*x[j:],file=f)
    with inp.open('rb') as f:st,out,err=run([exe],f,{},'p35',16 if burst else 7)
    assert not err
    print(st,'budget',cost())
    (WORK/('peak-'+group+'.txt')).write_bytes(out)
    gaps={}
    for line in out.decode().splitlines():
        c,i,j,h,*u=line.split();assert int(j)==len(gaps.get((c,i),[]))
        gaps.setdefault((c,i),[]).append((int(h),list(map(int,u))))
    assert set(gaps)==set(rows)
    data=[];oldcase=None
    for line in inp.read_text().splitlines():
        c,i,n,*s=line.split();n=int(n);r=rows[c,i]
        if c!=oldcase:
            file=OLD/'cases'/(c+'.in');limit,score=info(file);finger=sha(file);oldcase=c
        if not burst:assert finger==r['input_sha']
        p,m,q=(list(map(int,s[j:j+n])) for j in range(0,3*n,n))
        a=score(p);b=score(m);d=score(q)
        assert cmp(d,a,limit)[0]>0
        assert int(r['direction'])==cmp(b,a,limit)[0] and int(r['vs_goal'])==cmp(b,d,limit)[0]
        for x,y,name in ((p,m,'left'),(m,q,'right')):
            assert split(x,y)[0]==[tuple(map(int,z.split(','))) for z in r[name].split()]
        def tangent(y):
            return limit*(500000*(y[0]-b[0])-b[0]*(y[1]-b[1]))-500000*b[0]*(y[2]-b[2])
        proved=gaps[c,i][-1][0]==0
        for h,u in gaps[c,i]:
            if not u:continue
            split(p,u);split(u,q)
            w=score(u);assert tangent(w)==h
            if cmp(w,b,limit)[0]>0:proved=False
        if not burst:
            extra=[s.split() for s in (HERE/'forbid-wait.txt').read_text().splitlines()]
            for x,j,k,*s in extra:
                if (x,j)!=(c,i):continue
                w=list(map(int,s));split(p,w);split(w,q)
                v=score(w)
                if int(k)==2:assert cmp(v,a,limit)[0]==1 and cmp(v,d,limit)[0]==-1
                else:assert cmp(v,d,limit)[0]==1
        data.append(dict(case=c,index=i,gap=gaps[c,i][0][0],rounds=len(gaps[c,i]),
            H=b[0],E=b[1],fee=b[2],delta=r['change'],goal=r['goal'],proved=int(proved)))
    assert len(data)==len(rows)
    report(data,HERE/('peak-'+group+'.csv'))
    print('group',group,'rows',len(data),'simple',sum(r['gap']==0 for r in data),'proved',sum(r['proved'] for r in data),'controller',time.process_time()-start)
if __name__=='__main__':check('burst' if '--burst' in sys.argv else 'wait')
