"""Verify 72 archived roots using regenerated development inputs and no local time tapes."""
from verify_mosaic import split,info,cmp
from labfast import *
def digest(seq):return hashlib.sha256(' '.join(map(str,seq)).encode('ascii')).hexdigest()
def replay(p,cuts):
    q=p.copy();old=0
    for triple in cuts.split():
        a,b,d=map(int,triple.split(','))
        assert old<=a<b<d<=len(p);old=d
        q[a:d]=p[b:d]+p[a:b]
    assert split(p,q)[0]==[tuple(map(int,t.split(','))) for t in cuts.split()]
    return q
def check():
    t0=time.process_time()
    facts={(r['case'],r['stage']):r for r in read(HERE/'suffix.csv')}
    roots={}
    for s in (HERE/'roots.txt').read_text().splitlines():
        c,t,*a=s.split();roots[c,t]=list(map(int,a))
    assert len(roots)==72 and sum(t=='t440' for c,t in roots)==64 and len(facts)==832
    inp=WORK/'sample.in';previous=None
    expected={}
    with inp.open('w') as f:
        for k,p in sorted(roots.items()):
            c,t=k;r=facts[k]
            if c!=previous:
                path=OLD/'cases'/(c+'.in')
                limit,score=info(path);source=sha(path);previous=c
            assert source==r['input_sha'] and digest(p)==r['origin']
            q=replay(p,r['cuts'])
            assert digest(q)==r['result']
            before=score(p);after=score(q);x,y,z=after
            assert after==tuple(int(r[t]) for t in ('H','E','cost'))
            assert cmp(after,before,limit)[0]>=0
            def tangent(w):
                return limit*(500000*(w[0]-before[0])-x*(w[1]-before[1]))-500000*x*(w[2]-before[2])
            assert tangent(after)==int(r['upper'])
            denied=[]
            if r['blocked']:
                denied=replay(p,r['blocked']);alt=score(denied)
                assert tangent(alt)>tangent(after) and cmp(after,alt,limit)[0]>=0
            print(c,len(p),1,t,x,y,z,1,int(bool(denied)),*p,*q,*denied,file=f)
            expected[k]=(q,int(bool(denied)))
    src=WORK/'sample.cpp';exe=src.with_suffix('.exe')
    src.write_text((HERE/'whole.cpp').read_text().split('int main(){')[0]+(HERE/'suffix.cpp').read_text())
    run(['g++','-O3','-std=gnu++23','-I',str(HERE),str(src),'-o',str(exe)],subprocess.DEVNULL,{},'cc',10)
    with inp.open('rb') as f:st,out,err=run([exe],f,{},'p31',10)
    assert not err and len(out.splitlines())==len(expected)
    masked=0
    for line in out.decode().splitlines():
        c,t,m,score,us,*q=line.split()
        assert expected.pop((c,t))==(list(map(int,q)),int(m))
        assert score==facts[c,t]['upper']
        masked+=int(m)
    assert not expected and masked==5
    print('verified 72 optimal witnesses, including',masked,'single exclusions',st,'charge',cost(),'controller',time.process_time()-t0)
if __name__=='__main__':check()
