"""Validate local duel archives before publishing the compact paired data.
Use --rescore to check all saved permutations against the official scorer.
This does not replace fresh runs, and never feeds a stored answer into a duel."""
import argparse,csv,hashlib,json,math,statistics,time
from collections import defaultdict
from probe import build,root,score
from assemble import auto

def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()

def inspect(tag,rescore):
    d=root/tag
    meta,hashes,summary=[json.loads((d/f'{file}.json').read_text()) for file in ('run','hashes','summary')]
    assert hashes['scorer']==sha(build/'score.exe')
    assert meta['jobs']==1 and meta['timeout_s']==5 and not meta['cache']
    assert not summary['base_failures'] and not summary['trial_failures']
    for k,a in [('base','baseline'),('trial','candidate')]:
        assert sha(d/(k+'.cpp'))==hashes[k]==sha(auto/meta[a])
    with (d/'pairs.csv').open()as f:pairs=list(csv.DictReader(f))
    with (d/'by_case.csv').open()as f:cases=list(csv.DictReader(f))
    reps=meta['repeats']
    assert len(cases)==summary['cases'] and reps in (2,4)
    assert len(pairs)==len(cases)*reps
    assert hashes['cases'] and len(hashes['cases'])==len(cases)
    basefiles=[build,build/'rescue13',build/'slot13',root/'pin123',root/'checkLimit21']
    for name in ('hold*','ridgeHold*','forestHold*','pin*','open*'):
        basefiles.extend(p for p in root.glob(name)if p.is_dir())
    for i,b in enumerate(cases):
        name=meta['cases'][i]
        assert b['case']==name
        files=[p/name for p in basefiles if (p/name).is_file()]
        path=next((f for f in files if sha(f)==hashes['cases'][i]),None)
        if path is None:raise ValueError('Cannot locate verified input '+name)
        block=pairs[i::len(cases)]
        result=[tag,meta['candidate'],meta['baseline'],name,hashes['cases'][i],reps]
        for j,p in enumerate(block):
            assert p['case']==name and int(p['id'])==i and int(p['repeat'])==j
            assert p['first']==('base' if (j in (0,3))==(i%2==0) else 'trial')
            for k in ('base','trial'):
                assert p[k+'_status']=='valid' and float(p[k+'_sec'])<5.05
                if rescore:assert score(path,d/f'{i}-{j}.{k}.out')==float(p[k])
            assert float(p['trial'])-float(p['base'])==float(p['delta'])
        nums=[float(p['delta'])for p in block]
        assert statistics.mean(nums)==float(b['delta_mean'])
        for k in ('base','trial'):
            assert statistics.mean(float(p[k])for p in block)==float(b[k+'_mean'])
        result+=[b['base_mean'],b['trial_mean'],b['delta_mean'],block[0]['first']]
        result+=nums+['']*(4-len(nums))
        result+=[max(float(p[k+'_sec'])for p in block)for k in ('base','trial')]
        yield result
    assert math.isclose(math.fsum(float(x['delta_mean'])for x in cases),summary['total_delta'],abs_tol=1e-12)

def main():
    p=argparse.ArgumentParser()
    p.add_argument('reports',nargs='+')
    p.add_argument('--rescore',action='store_true')
    p.add_argument('--out')
    a=p.parse_args()
    rows=[];n=0
    for name in a.reports:
        part=list(inspect(name,a.rescore))
        print(name,len(part),round(math.fsum(float(z[8])for z in part),5),flush=True)
        rows+=part;n+=sum(z[5]for z in part)
    print(len(rows),'case rows,',n,'pairs, rescore',a.rescore)
    if a.out:
        with (auto/a.out).open('x',encoding='utf8',newline='')as f:
            w=csv.writer(f,lineterminator='\n')
            w.writerow('report trial base case case_sha256 rounds base_mean trial_mean delta first d1 d2 d3 d4 max_base_s max_trial_s'.split())
            w.writerows(rows)
if __name__=='__main__':main()
