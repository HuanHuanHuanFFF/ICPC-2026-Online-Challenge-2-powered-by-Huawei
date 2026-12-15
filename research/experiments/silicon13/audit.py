"""Independent exact-integer replay plus official submission accounting."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from lab import *
from decimal import Decimal,ROUND_HALF_UP
import math
def readrows(f):
    with f.open(encoding='utf-8-sig')as src:return list(csv.DictReader(src))
def milli(x):
    i,sep,f=x.partition(b'.')
    assert len(f)<=3
    return int(i)*1000+int((f+b'000')[:3])
def replay(buf,out,r):
    n,initial,b=map(int,buf[:3])
    a=[int(x)-1 for x in out.split()]
    assert sorted(a)==list(range(n))
    assert all(x.isdigit() and len(x)<=10 for x in out.split())
    pos=[0]*n
    q=0;g=0;risk=0;c=0
    z=3+4*n
    diff=n*n
    for k,i in enumerate(a,1):
        pos[i]=k
        j=3+4*i
        q+=milli(buf[j])
        o,p,t=map(int,buf[j+1:j+4])
        c+=initial*p+o*t;initial+=o
        if k<n:
            u=z+i*n+a[k]
            g+=milli(buf[u]);risk+=milli(buf[u+diff])
    j=z+2*diff
    m=int(buf[j]);j+=1
    for k in range(m):
        x,y=map(int,buf[j:j+2]);j+=2
        assert pos[x-1]<pos[y-1]
    for k in range(n):
        l,h=map(int,buf[j:j+2]);j+=2
        assert l<=pos[k]<=h
    assert j==len(buf) and c<=b
    score=100*((q+g)/(q+100000*(n-1)) if n>1 or q else 1)*math.exp(-c/b-0.000002*risk)
    assert (c,b)==tuple(map(int,r['cost'].split(' / ')))
    assert g==round(float(r['gain'])*1000) and risk==round(float(r['risk'])*1000)
    assert r['valid']=='1' and float(r['wall_s'])<=5 and r['exit']=='0'
    assert abs(score-float(r['score']))<5.1e-11
    return c
def local():
    bycase=defaultdict(list)
    for lab,kind in [('params','screen'),('timing1','screen'),('timing2','holdA'),('pintune','pin'),('tuneactual','holdA'),
                     ('coreactual','screen'),('cpuactual','holdA'),('tunecc','screen'),('compactscore','holdA'),('portable','screen'),('rustcheck','screen'),('rustfull','holdA')]:
        rows=readrows(here/(lab+'.csv'))
        case={g.stem:g for g in bank(kind)}
        counts=defaultdict(set)
        for r in rows:
            k=r['case'];name=r['build'];seed=r['seed']
            path=d/lab/f'{k}-{seed}-{name}.ans'
            if lab=='params':path=d/'test'/f'{lab}-{k}-{seed}-{name}.ans'
            bycase[case[k]].append((lab,path,r))
            assert name not in counts[k,seed]
            counts[k,seed].add(name)
        assert {r['case'] for r in rows}==set(case)
        assert len(set(map(frozenset,counts.values())))==1
        print(lab,len(rows),max(float(r['wall_s'])for r in rows))
    details=[]
    for g,tests in bycase.items():
        data=g.read_bytes();buf=data.split()
        for lab,path,r in tests:
            out=path.read_bytes()
            assert hashlib.sha256(out).hexdigest()==r['sha256']
            c=replay(buf,out,r)
        details.append((g.name,hashlib.sha256(data).hexdigest(),len(tests)))
    with (here/'instances.csv').open('w',newline='')as f:
        w=csv.writer(f);w.writerow(['name','sha256','passed']);w.writerows(sorted(details))
    print('verified cases',len(details),'outputs',sum(x[2]for x in details))
def official():
    ref=[Decimal(r['points'])for r in readrows(auto/'CF2291A_online.csv')if r['submission']=='401938423']
    assert len(ref)==25 and sum(ref)==Decimal('910.175')
    groups=defaultdict(list)
    for r in readrows(here/'online.csv'):groups[r['build']].append(r)
    for name,rs in groups.items():
        f=auto/'solvers'/source_name('21_'+name)
        blob=f.read_bytes()
        assert len(blob)+blob.count(b'\n')<=65535
        assert [int(r['test'])for r in rs]==list(range(1,26))
        assert all(r['sha256']==hashlib.sha256(blob).hexdigest() for r in rs)
        pts=[Decimal(r['raw']).quantize(Decimal('.001'),rounding=ROUND_HALF_UP) for r in rs]
        assert all(Decimal(r['total'])==sum(pts) for r in rs)
        diff=[(a-b,i+1)for i,(a,b)in enumerate(zip(pts,ref))]
        print(name,rs[0]['submission'],sum(pts),sum(pts)-sum(ref),[sum((v>0)-(v<0)==z for v,_ in diff) for z in (1,0,-1)],max(int(r['ms'])for r in rs),max(diff),min(diff))
if __name__=='__main__':
    official()
    if len(sys.argv)==1:local()

