"""Reproduce P38 strict witnesses and certify two improvements to the C50 archive."""
from labfast import *
from verify_positive import info,cmp
from duel import validate,thousand
def main():
    starts={}
    for line in (HERE/'near-orders.txt').read_text().splitlines():
        c,i,n,*a=line.split();n=int(n)
        starts[c,i]=(list(map(int,a[:n])),list(map(int,a[n:2*n])),list(map(int,a[2*n:])))
    assert len(starts)==38
    d=HERE.parent/'corridor/data';idx={r['case']:r for r in read(d/'frontier-index.csv')}
    more=[]
    for line in (HERE/'end-near-orders.txt').read_text().splitlines():
        c,t,*q=line.split()
        if t!='fusion':continue
        source=idx[c]['origin']
        p=next(r for r in read(d/(source+'-verified.csv')) if r['case']==c)
        assert abs(float(p['score'])-float(idx[c]['score']))<1e-9
        u=list(map(int,p['order'].split()));starts[c,'0']=(u,list(map(int,q)),u)
        more.append(c)
    assert len(more)==2
    exe=WORK/'near.exe'
    if not exe.exists():
        code=(HERE/'whole.cpp').read_text().split('int main(){')[0]+(HERE/'break_check.cpp').read_text().split('void tiny(){')[0]
        p=WORK/'near.cpp';p.write_text(code+'#include <numeric>\n'+(HERE/'near.cpp').read_text())
        run(['g++','-O3','-std=gnu++23','-I',str(HERE),str(p),'-o',str(exe)],subprocess.DEVNULL,{},'cc',8)
    best={};finished=set()
    for it in range(4):
        inp=WORK/'freeze.in'
        with inp.open('w') as f:
            for (c,i),(p,q,r) in starts.items():print(c,i,len(p),*p,*r,file=f)
        with inp.open('rb') as f:st,out,err=run([exe],f,{},'p40',4)
        print(it,st,cost());assert len(out.splitlines())==len(starts)
        next0={};prev=None
        for line in out.decode().splitlines():
            c,i,cover,legal,pos,us,delta,goal,*raw=line.split()
            part=OLD/'cases'/(c+'.in')
            if c!=prev:limit,score=info(part);prev=c
            p,q,r=starts[c,i];u=list(map(int,raw))
            assert legal=='1'
            if q is not None:assert u==q
            x=score(p);z=score(u);target=score(r)
            gap=limit*(500000*(z[0]-x[0])-x[0]*(z[1]-x[1]))-500000*x[0]*(z[2]-x[2])
            assert gap>=0 and int(pos)==(gap>0)
            if i!='0':
                assert cmp(z,x,limit)[0]>0 and cmp(target,x,limit)[0]>0
                continue
            if gap==0:finished.add(c);continue
            assert cmp(z,x,limit)[0]>0
            val,fee,g,e=validate(part,(' '.join(raw)+'\n').encode())
            words=part.read_bytes().split(None,3+4*len(u))
            q0=sum(thousand(words[j]) for j in range(3,3+4*len(u),4))
            assert (g+q0,e,fee)==z
            b=float(idx[c]['score']);assert val>b and sha(part)==idx[c]['input_sha']
            best[c]=dict(case=c,source=idx[c]['origin'],base=b,score=val,delta=val-b,H=g+q0,E=e,fee=fee,
                         input_sha=idx[c]['input_sha'],order=' '.join(raw),round=it+1)
            print(c,val,val-b)
            next0[c,i]=(u,None,u)
        starts=next0
        if not starts:break
    assert set(best)==finished==set(more)
    report(best.values(),HERE/'advances.csv')
    print('done',len(best),sum(r['delta'] for r in best.values()))
if __name__=='__main__':main()
