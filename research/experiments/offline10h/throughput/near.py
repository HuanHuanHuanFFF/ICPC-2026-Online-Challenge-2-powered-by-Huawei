"""No target at selection. Exact band-order DP on archived pre-jump roots."""
from labfast import *
from verify_positive import info,cmp
def run0():
    start=time.process_time()
    code=(HERE/'whole.cpp').read_text().split('int main(){')[0]+(HERE/'break_check.cpp').read_text().split('void tiny(){')[0]
    code+='#include <numeric>\n'+(HERE/'near.cpp').read_text()
    p=WORK/'near.cpp';exe=p.with_suffix('.exe');p.write_text(code)
    run(['g++','-O3','-std=gnu++23','-I',str(HERE),str(p),'-o',str(exe)],subprocess.DEVNULL,{},'cc',7)
    tests={(r['case'],r['index']):r for r in read(HERE/'layer-pairs.csv') if float(r['wait'])>=10}
    roots={};inp=WORK/'near.in'
    with inp.open('w') as f:
        for s in (WORK/'breaks.in').read_text().splitlines():
            if s.startswith('dev'):c,n,_=s.split();n=int(n);continue
            g,i,_,*a=s.split()
            if g!='wait' or (c,i) not in tests:continue
            roots[c,i]=list(map(int,a[:n])),list(map(int,a[n:]))
            print(c,i,n,*a,file=f)
    assert len(roots)==len(tests)==98
    with inp.open('rb') as f:st,out,err=run([exe],f,{},'p38',9)
    raw=WORK/'near.txt';raw.write_bytes(out)
    print(st,err.decode(),cost())
    rows=[];previous=None;orders=[]
    for line in out.decode().splitlines():
        c,i,cover,legal,positive,us,delta,goal,*q=line.split()
        if c!=previous:
            limit,score=info(OLD/'cases'/(c+'.in'));previous=c
        p,w=roots[c,i];u=list(map(int,q))
        base=score(p);target=score(w)
        if legal=='1':
            z=score(u)
            direction=cmp(z,base,limit)[0];beats=cmp(z,target,limit)[0]
            assert (direction>0)==(float(delta)>0)
            if direction>0:orders.append(' '.join(map(str,[c,i,len(p),*p,*u,*w])))
        else:direction=beats=-1
        row=dict(case=c,index=i,wait=tests[c,i]['wait'],cover=cover,legal=legal,positive=positive,us=us,delta=delta,goal=goal,
            direction=direction,vs_goal=beats,match=int(u==w))
        rows.append(row)
        if direction>0 or cover=='1':print(row)
    assert len(rows)==98
    report(rows,HERE/'near.csv')
    (HERE/'near-orders.txt').write_text('\n'.join(orders)+'\n',encoding='ascii',newline='\n')
    print('rises',len(orders),'match',sum(r['match'] for r in rows),'beats or tie',sum(r['vs_goal']>=0 for r in rows),
          'ms',statistics.median(float(r['us']) for r in rows)/1000,'max',max(float(r['us']) for r in rows)/1000,
          'sum',sum(max(0,float(r['delta'])) for r in rows if r['legal']=='1'),'controller',time.process_time()-start)
if __name__=='__main__':run0()
