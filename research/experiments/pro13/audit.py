"""Validate saved paired runs against the raw problem, independently of C++ and the scorer."""
import csv, hashlib, json, math, statistics, sys
from pathlib import Path
from collections import defaultdict
from apply import BUILD, AUTO

def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

def parse(path):
    t=path.read_bytes().split()
    n,L,B=map(int,t[:3])
    Q=sum(float(t[3+4*i]) for i in range(n))
    jobs=[None]+[tuple(map(int,t[4+4*i:7+4*i])) for i in range(n)]
    start=3+4*n
    j=start+2*n*n
    m=int(t[j]); j+=1
    edges=[tuple(map(int,t[h:h+2])) for h in range(j,j+2*m,2)]
    j+=2*m
    assert j+2*n==len(t)
    windows=[None]+[tuple(map(int,t[h:h+2])) for h in range(j,len(t),2)]
    def evaluate(out):
        p=list(map(int,out.read_bytes().split()))
        assert sorted(p)==list(range(1,n+1)),out
        pos={x:i for i,x in enumerate(p,1)}
        assert all(pos[x]<pos[y] for x,y in edges),out
        total=0;tokens=L
        for x in p:
            lo,hi=windows[x]
            assert lo<=pos[x]<=hi,out
            o,pin,pout=jobs[x]
            total+=tokens*pin+o*pout
            tokens+=o
        if total>B:return 'invalid',0.,total-B
        a=[start+(x-1)*n+y-1 for x,y in zip(p,p[1:])]
        gain=math.fsum(float(t[i]) for i in a)
        risk=math.fsum(float(t[i+n*n]) for i in a)
        top=Q+100*(n-1)
        return 'valid',100*((Q+gain)/top if top else 1)*math.exp(-total/B-.002*risk),total-B
    return evaluate

def folder(name,tag):
    if tag=='freshStress':return 'pressure-new',BUILD/'holdClean'
    if tag=='freshPlain':return 'general-new',BUILD.parent/'core13/pro13blindPlain'
    if name.startswith('tight-bench'):return 'stress',BUILD.parent/'rescue13'
    if name.startswith('k') and '-w' in name:return 'hall',BUILD/'hallDev'
    if '-6431093.' in name:return 'general',BUILD.parent/'core13/pro13general'
    return 'transfer',BUILD/'holdBudget'

def audit(tag):
    report=BUILD/tag
    cfg=json.loads((report/'run.json').read_text())
    hashes=json.loads((report/'hashes.json').read_text())
    assert sha(report/'base.cpp')==hashes['base']==sha(AUTO/'solvers'/'CF2291A-Fusion-Slots-Astra-V20.3.cpp')
    assert sha(report/'trial.cpp')==hashes['trial']==sha(BUILD/cfg['candidate'])
    assert hashes['scorer']==sha(BUILD.parent/'score.exe')
    with (report/'pairs.csv').open() as f:data=list(csv.DictReader(f))
    repeat=cfg['repeats']
    assert len(data)==len(cfg['cases'])*repeat
    rows=[]
    for i,name in enumerate(cfg['cases']):
        bank,root=folder(name,tag);path=root/name
        assert sha(path)==hashes['cases'][i]
        read=parse(path)
        group=[r for r in data if int(r['id'])==i]
        assert sorted(int(r['repeat']) for r in group)==list(range(repeat))
        for r in group:
            assert name==r['case']
            j=int(r['repeat'])
            assert (r['first']=='base')==((j%4 in (0,3))==(i%2==0))
            for arm in ['trial','base']:
                status,p,gap=read(report/f'{i}-{j}.{arm}.out')
                assert status==r[arm+'_status'] and abs(p-float(r[arm]))<1e-8,(tag,i,j,arm,p)
                assert float(r[arm+'_sec'])<=5
                r[arm+'_gap']=gap
            assert abs(float(r['trial'])-float(r['base'])-float(r['delta']))<1e-9
            rows.append(dict(report=tag,bank=bank,source=cfg['candidate'],sha256=hashes['trial'],
                             input_sha=hashes['cases'][i],**r))
    for bank in sorted({r['bank'] for r in rows}):
        subset=[r for r in rows if r['bank']==bank]
        means=defaultdict(list)
        for r in subset:means[r['case']].append(float(r['delta']))
        deltas=[statistics.mean(q) for q in means.values()]
        print(tag,bank,'N',len(subset),'valid base/trial',
              *[sum(r[a+'_status']=='valid' for r in subset) for a in ('base','trial')],
              'delta %.6f'%sum(deltas),'omit best %.6f'%(sum(deltas)-max(deltas)),
              'wins/losses',sum(d>1e-8 for d in deltas),sum(d< -1e-8 for d in deltas),
              'max %.4f'%max(float(r['trial_sec']) for r in subset), flush=True)
    return rows

if __name__=='__main__':
    tags=[s for s in sys.argv[1:] if s!='--save']
    rows=[r for t in tags for r in audit(t)]
    print('Fully rescored outputs:',len(rows)*2)
    if '--save' in sys.argv:
        with (Path(__file__).resolve().parent/'pairs.csv').open('x',newline='') as f:
            writer=csv.DictWriter(f,fieldnames=list(rows[0]));writer.writeheader();writer.writerows(rows)
