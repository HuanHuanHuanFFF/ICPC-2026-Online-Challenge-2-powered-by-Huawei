"""Reproduce the bridge review. Run from the repo root, no solver invocation."""
import os
from pathlib import Path
from fractions import Fraction as F
from hashlib import sha256
import subprocess
import sys
import json

D=Path(__file__).resolve().parent
BUILD=D.parents[2]/'build'/'intersection-check'


def word(row):
    return tuple(map(int,row))


def compare(A,B,X,Y):
    n=len(A)
    names=set(A)
    def successor(seq):
        return dict(zip((0,)+seq,seq+(n+1,)))
    maps=list(map(successor,(A,B,X,Y)))
    assert names==set(range(1,n+1))
    for seq in A,B,X,Y:
        assert set(seq)==names
    for i in range(n+1):
        assert sorted(d[i] for d in maps[:2])==sorted(d[i] for d in maps[2:])
    def before(w,i,j): return int(w.index(i)<w.index(j))
    def consensus(w):
        return [[i,j] for i in A for j in A if before(A,i,j) and before(B,i,j) and not before(w,i,j)]
    def out(w):
        return [i for i in A if not min(A.index(i),B.index(i))<=w.index(i)<=max(A.index(i),B.index(i))]
    rect=[[sum(before(w,i,j) for w in (X,Y))-sum(before(w,i,j) for w in (A,B))
           for j in A] for i in A]
    return dict(consensus_violations=[consensus(w) for w in (X,Y)],
                window_violations=[out(w) for w in (X,Y)], R=rect, R1=list(map(sum,rect)))


def bills(four,p,o,q):
    rows=[]
    for seq in four:
        tokens=1
        pay=0
        prefix=0
        t=[0]*len(seq)
        for x in seq:
            j=x-1
            pay+=tokens*p[j]+o[j]*q[j]
            tokens+=o[j]
            prefix+=p[j]
            t[j]=prefix
        rows.append((pay,t))
    return rows


def native(p,o,q,cost):
    n=len(p)
    assert 1<=cost<=10**15
    assert all(1<=v<=10000 for v in list(p)+list(q))
    assert all(type(v) is int and 0<=v<=50000 for v in o)
    lines=[f"{n} 1 {cost}"]+[f"1 {a} {b} {c}" for a,b,c in zip(o,p,q)]
    lines+=[' '.join(['0']*n)]*(2*n)+['0']+[f'1 {n}']*n
    return ('\n'.join(lines)+'\n').encode()


def cases():
    data={}
    results={}
    w7=tuple(map(word,['1234567','5274163','5234167','1274563']))
    v=compare(*w7)
    assert v['R1']==[0]*7
    assert v['consensus_violations']==[[[1,3]],[[5,7]]]
    assert v['window_violations']==[[],[]]
    p=[1]*7
    o=[3,1,4,1,5,9,2]
    cost=[c for c,_ in bills(w7,p,o,p)]
    assert sum(cost[:2])==sum(cost[2:])
    data['balanced.in']=native(p,o,p,max(cost))
    results['balanced']=dict(words=w7,costs=cost,**v)
    w6=tuple(map(word,['123456','264153','234156','126453']))
    v=compare(*w6)
    assert v['R1']==[0,0,1,0,0,-1]
    assert v['consensus_violations']==[[[1,3]],[]]
    unit=[1]*6
    for i in range(6):
        o=[int(i==j) for j in range(6)]
        ca,cb,cx,cy=[c for c,_ in bills(w6,unit,o,unit)]
        assert 3*cb+4*ca==3*cx+4*cy
    results['parallel']=dict(words=w6,**v)
    for h in (3,4):
        p=[1,10000,1,10000,h,2]
        q=[1,2,1,1,1,1]
        o=[3,50004-h,0,10000+h,0,1]
        r=bills(w6,p,o,q)
        ca,cb,cx,cy=[c for c,_ in r]
        ta,tb,tx,ty=[t for _,t in r]
        assert ca==cb and ca+1==cx==cy
        assert [x-a for x,a in zip(tx,ta)]==[20001,-1,-1,-1,0,0]
        assert [y-a for y,a in zip(ty,ta)]==[0,0,10002+h,1,1,-(10001+h)]
        assert [a+b-x-y for a,b,x,y in zip(ta,tb,tx,ty)]==[1,0,1,0,0,-1]
        results['integer_'+str(h)]=dict(p=p,q=q,O=o,costs=[ca,cb,cx,cy],prefix=[ta,tb,tx,ty])
        if h==4:
            assert max(o)==50000 and ca==500600061
            data['integer.in']=native(p,o,q,ca)
        else:
            assert max(o)==50001
            costs=[c for c,_ in bills(w6,p,[F(x,2) for x in o],q)]
            assert costs[0]==costs[1]==250285031 and costs[2]==costs[3]==F(500570063,2)
            results['integer_3']['relaxed_half_costs']=[str(c) for c in costs]
    data['witnesses.json']=(json.dumps(results,indent=2)+'\n').encode()
    return data


def run():
    BUILD.mkdir(parents=True,exist_ok=True)
    exe=BUILD/('verify.exe' if os.name=='nt' else 'verify')
    subprocess.run([os.environ.get('CXX','g++'),'-std=c++20','-O2','-Wall','-Wextra',
                    D/'check.cpp','-o',exe],check=True)
    values=cases()
    values['exhaustive.txt']=subprocess.check_output([exe],text=True).encode()
    print(values['exhaustive.txt'].decode())
    for name,body in values.items():
        if sys.argv[1:]==['--record']: (D/name).write_bytes(body)
        else: assert (D/name).read_bytes()==body
        print(name,sha256(body).hexdigest())


if __name__=='__main__':
    run()
