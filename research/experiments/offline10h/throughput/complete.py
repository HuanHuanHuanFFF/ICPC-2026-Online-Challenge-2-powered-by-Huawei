"""Complete the two wide backtraces and the sole reselection in the short-gap group."""
from labfast import *
from verify_mosaic import info,cmp,split
def main():
    t=time.process_time()
    cases={(r['case'],r['index']):r for r in read(HERE/'center-burst.csv')}
    pending={(r['case'],r['index']) for r in read(HERE/'peak-burst.csv') if r['proved']=='0'}
    pending.update(k for k,v in cases.items() if v['restored']=='0')
    assert len(pending)==3
    data={};inp=WORK/'complete.in'
    with inp.open('w') as f:
        for s in (WORK/'center-burst.in').read_text().splitlines():
            c,n,_,_,i,z,*u=s.split();k=c,i;n=int(n)
            if k not in pending:continue
            data[k]=list(map(int,u[:n])),list(map(int,u[n:]))
            print(c,i,n,*u,file=f)
    assert set(data)==pending
    src=(HERE/'whole.cpp').read_text().split('int main(){')[0]+(HERE/'break_check.cpp').read_text().split('void tiny(){')[0]
    src+=(HERE/'twolayer.cpp').read_text().split('void tiny(){')[0]
    src+=(HERE/'center.hpp').read_text().replace('#pragma once','').replace('8000000','20000000')
    src+='\nusing twolayer::Wide;\nvoid write128(Wide x){'+(HERE/'center.cpp').read_text().split('void write128(Wide x){')[1].split('int main(){')[0]
    src+=(HERE/'complete.cpp').read_text()
    p=WORK/'complete.cpp';exe=p.with_suffix('.exe');p.write_text(src)
    run(['g++','-O3','-std=gnu++23','-I',str(HERE),str(p),'-o',str(exe)],subprocess.DEVNULL,{},'cc',8)
    with inp.open('rb') as f:s,out,err=run([exe],f,{},'p36',9)
    print(s,err,cost())
    (WORK/'complete.txt').write_bytes(out)
    rows=[];closed=set()
    for line in out.decode().splitlines():
        c,i,j,h,g,*u=line.split();k=c,i;p,q=data[k];m=list(map(int,u))
        if j=='0':
            limit,score=info(OLD/'cases'/(c+'.in'));old=score(p);start=old
            assert g==cases[k]['gap']
        z=score(m);left=split(p,m)[0];right=split(m,q)[0]
        assert old[0]==int(h)
        assert int(g)==limit*(500000*(z[0]-old[0])-old[0]*(z[1]-old[1]))-500000*old[0]*(z[2]-old[2])
        if j!='0' and int(g)==0:
            closed.add(k);assert cmp(z,old,limit)[0]<=0
        elif j!='0':assert cmp(z,old,limit)[0]>0
        enc=lambda x:' '.join(','.join(map(str,t)) for t in x)
        rows.append(dict(case=c,index=i,round=j,gap=g,H=z[0],E=z[1],cost=z[2],change=cmp(z,start,limit)[0],left=enc(left),right=enc(right)))
        print(c,i,j,g,z,cmp(z,start,limit)[0])
        old=z
    report(rows,HERE/'complete.csv')
    print('closed',closed,'controller',time.process_time()-t)
    assert closed==pending
if __name__=='__main__':main()
