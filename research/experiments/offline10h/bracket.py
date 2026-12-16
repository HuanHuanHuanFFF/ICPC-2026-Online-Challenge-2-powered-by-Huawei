"""Run T22d jointly with its exact earlier comparator."""
from fenchel import *
import fenchel
def source2():
    header=(HERE/'fenchel.hpp').read_text().split('void prepareRun()')[0]
    code=source()
    body=one((HERE/'bracket.hpp').read_text(),'BOUNDS',header)
    return one(code,(HERE/'strand.hpp').read_text(),body)
def run2(z,orders,jobs,path,timeout=100):
    make_file(z,orders,jobs,path)
    st,out,err=invoke([BIN/'bracket.exe'],path,timeout=timeout)
    if st['exit']:raise ValueError((path,st,err[:500]))
    data=[]
    for job,line in zip(jobs,out.decode().splitlines(),strict=True):
        a=line.split();v=[int(x) if not 12<=i<16 else float(x) for i,x in enumerate(a[:18])]
        r=dict(zip(FIELDS,v));assert tuple(v[:3])==tuple(job)
        r['order']=list(map(int,a[18:]))
        assert r['legal0']>=1 and r['legal']>=r['legal0']
        data.append(r)
    return data,st
def test_small():
    from types import SimpleNamespace
    rng=np.random.default_rng(815147);rows=[]
    for n in [4,5,6,7,8,9,10,11,13,17,21,30,45,64,120]:
        for k in range(5):
            z=SimpleNamespace(n=n,L=7211,Q=n*42000,B=10**15,p=rng.integers(1,10001,n),o=rng.integers(0,50001,n),q=rng.integers(1,10001,n),edges=np.empty((0,2),int),windows=np.tile([0,n-1],(n,1)),r=rng.integers(0,1001,(n,n)),s=rng.integers(0,100001,(n,n)))
            if k==0:z.o[:]=0
            if k==1:z.o[:]=50000;z.p[:]=10000
            orders=[(rng.permutation(n)+1).tolist() for _ in range(4)]
            if k>=2:z.B=max(bench.score(z,[x-1 for x in order])['cost'] for order in orders)
            jobs=[(i,j,1) for i in range(4) for j in range(i+1,4)]
            p=BASE/'bracket-small.bin'
            x,r=strand.fast(z,orders,jobs,p);y,t=run2(z,orders,jobs,p)
            for a,b in zip(x,y):
                validate(b,z,orders)
                assert a['best']==b['best'] and a['pair']==b['pair'],(n,k,a,b)
            rows.append(dict(n=n,k=k,pairs=len(jobs),old=sum(v['count'] for v in x),new=sum(v['count'] for v in y)))
    write(HERE/'evidence'/'bracket-tests.csv',rows)
    print('test',sum(q['pairs'] for q in rows),sum(q['old'] for q in rows),sum(q['new'] for q in rows),flush=True)
def real(reps):
    db=archive();times=[]
    for k in range(reps):
        for c in [x for x in dev() if '-free' in x]:
            if memory()<2450:return
            z,h=run.readcase(c)
            order=[r[-1] for r in sorted([(-score(z,a),j,a) for j,(_,a) in enumerate(db[c])])]
            tasks=[(i,j,1) for i in range(len(order)) for j in range(i+1,len(order))]
            rows,t=run2(z,order,tasks,BASE/'bracket.bin',timeout=300)
            ref=json.loads((BASE/'free'/(c+'.json')).read_text())
            assert h==ref['input_sha']
            for a,b in zip(rows,ref['rows'],strict=True):
                validate(a,z,order)
                assert all(a[x]==b[x] for x in ['a','b','best','pair']), (c,a,b)
            row=dict(case=c,repeat=k,n=len(rows),visits=sum(y['count'] for y in rows),prune=sum(y['even'] for y in rows),**t)
            times.append(row);print(row,flush=True)
            write(HERE/'evidence'/'bracket-real.csv',times)
if __name__=='__main__':
    a=argparse.ArgumentParser()
    a.add_argument('--make',action='store_true');a.add_argument('--test',action='store_true');a.add_argument('--real',type=int,default=0)
    v=a.parse_args()
    if v.make:
        s=source2();compile_cpp('bracket',s,('T22d',build.sha(s.encode())),flags=['-O3','-std=gnu++23','-march=native'])
    if v.test:test_small()
    if v.real:real(v.real)
