"""A backward proof on all 832 segment domains. Export only cuts and a small set of starting permutations."""
from phase import roots
from verify_mosaic import split,cmp,info
from labfast import *
import collections
def digest(seq):return hashlib.sha256(' '.join(map(str,seq)).encode('ascii')).hexdigest()
def all_data():
    meta={(r['case'],r['stage']):r for r in read(HERE/'phase.csv')}
    updates={(r['case'],r['stage']):r for r in read(HERE/'label-summary.csv') if r['proved']=='1'}
    start={};values={};alt={}
    for s in (HERE/'label-orders.txt').read_text().splitlines():
        i,c,t,idx,h,e,cost,lead,*a=s.split();k=c,t
        if updates[k]['round']!=i:continue
        if int(lead):
            assert k not in alt
            alt[k]=list(map(int,a))
        else:
            assert (h,e,cost)==(updates[k]['H'],updates[k]['E'],updates[k]['fee'])
            values[k]=list(map(int,a))
    assert len(values)==8 and len(alt)==5
    out=WORK/'suffix.in'
    with out.open('w') as f:
        for c,n,stages in roots():
            print(c,n,len(stages),file=f)
            for s,_,_,a in stages:
                k=c,s;r=meta[k];start[k]=list(a)
                if k in updates:
                    x=updates[k];g,e,b=x['H'],x['E'],x['fee']
                else:g,e,b=r['qg'],r['risk'],r['fee']
                print(s,g,e,b,int(k in values),int(k in alt),*a,*values.get(k,[]),*alt.get(k,[]),file=f)
    return start,values,alt,meta,out
def check():
    t0=time.process_time()
    starts,values,alt,meta,f=all_data()
    head=(HERE/'whole.cpp').read_text().split('int main(){')[0]
    p=WORK/'suffix.cpp';p.write_text(head+(HERE/'suffix.cpp').read_text())
    exe=p.with_suffix('.exe');run(['g++','-O3','-std=gnu++23','-I',str(HERE),str(p),'-o',str(exe)],subprocess.DEVNULL,{},'cc',20)
    with f.open('rb') as file:st,out,err=run([exe],file,{},'p27',75)
    assert len(out.splitlines())==len(starts)==832 and not err
    print('backward process',st,cost(),flush=True)
    rows=[];samples=[];previous=None
    for line in out.decode().splitlines():
        c,t,masked,upper,us,*a=line.split();k=c,t
        if c!=previous:
            limit,exact=info(OLD/'cases'/(c+'.in'))
            source=sha(OLD/'cases'/(c+'.in'))
            previous=c
        order=list(map(int,a));u=starts[k]
        base=exact(u);target=exact(order)
        cuts,adj=split(u,order)
        H,E,C=target
        def tangent(b):
            return limit*(500000*(b[0]-base[0])-H*(b[1]-base[1]))-500000*H*(b[2]-base[2])
        assert int(upper)==tangent(target) and cmp(target,base,limit)[0]>=0
        assert int(masked)==(k in alt)
        other=[]
        if int(masked):
            x=alt[k];other=split(u,x)[0]
            z=exact(x)
            assert tangent(z)>int(upper) and cmp(target,z,limit)[0]>=0
        enc=lambda x:' '.join(','.join(map(str,v)) for v in x)
        if t=='t440' or k in values:
            samples.append(' '.join(map(str,[c,t,*u])))
        rows.append(dict(case=c,stage=t,input_sha=source,origin=digest(u),result=digest(order),H=H,E=E,cost=C,
                         cuts=enc(cuts),blocked=enc(other),upper=upper,us=us))
    assert len(rows)==len(set((r['case'],r['stage']) for r in rows))==832
    report(rows,HERE/'suffix.csv')
    (HERE/'roots.txt').write_text('\n'.join(samples)+'\n',encoding='ascii',newline='\n')
    print('proved',len(rows),'blocked',sum(bool(r['blocked']) for r in rows),'controller cpu',time.process_time()-t0)
if __name__=='__main__':check()
