"""Bind a verified exact candidate to the human-readable CF version ledger."""
from pathlib import Path
import csv,json,sys,re,hashlib,shutil
from prepare import a,r,d,sha,cp
sys.path.insert(0,str(a.parent))
from cf_versions import filename,inventory,key_of
def freeze(lane,job,check,v,scene=''):
    p=lane[0]
    if p in 'AD':
        f=r/'work'/p/job
        assert (r/'work'/p/'READY.txt').read_text(encoding='utf-8-sig').find(job)>=0
        evidence=[json.loads(x) for x in (f.parent/'evidence.jsonl').read_text().splitlines() if x and json.loads(x)['source']==job and json.loads(x)['sha']==sha(f)]
        if len(evidence)<2:raise ValueError('missing matching trial evidence')
        frame='KDA'
        author='Astra'+p
        scene='RLAR'+scene
    elif re.fullmatch(r'[BCEF]\d+',lane):
        root=d/('R16'+lane)/'run'
        f=root/job/'candidate.cpp'
        data=json.loads((root/job/'report.json').read_bytes())
        assert data['sha256']==sha(f) and data['validity']
        frame='EvoX'
        author='Astra'+p
        scene=scene or dict(B='Construct',C='Global',E='Mature',F='Free')[p]
    elif lane in ('RecoveredB2','RecoveredF3','RecoveredE5'):
        from edits import decode
        from prepare import source
        f=r/'main'/job
        assert job in (lane+'.cpp',lane+'retry.cpp','RecoveredE5nine.cpp','RecoveredE5nineretry.cpp')
        parent=source({'RecoveredB2':112,'RecoveredF3':134,'RecoveredE5':131}[lane])
        request=(9 if 'nine' in job else 8) if lane=='RecoveredE5' else 3
        root='R16'+lane[-2:]
        audit=[json.loads(line) for line in (d/(root+'.audit')).read_text().splitlines()]
        assert any(row.get('wait')==request and row['parent']==sha(parent) for row in audit)
        k=1 if 'retry' in job else 0
        raw=(d/(root+'-raw')/f'{request:04d}-{k}.txt').read_text(encoding='utf8')
        text,mode=decode(raw,parent.read_text(encoding='utf8'))
        assert mode.endswith('-tabs') and f.read_bytes()==text.encode()
        frame='EvoX'
        scene='Recovered'+scene
        author='Astra'+lane[-2]
    else:
        assert lane in ('Main','Pro','Fusion','WebPro')
        f=r/'main'/job
        frame={'Main':'Direct','WebPro':'Pro'}.get(lane,lane)
        author='GPT6Pro' if lane=='WebPro' else 'Codex'
    h=sha(f)
    assert 0<len(f.read_bytes())<=65535
    t=a/('check'+check+'.csv')
    with t.open() as inp: rows=list(csv.DictReader(inp))
    assert len(rows)>=9 and all(x['sha256']==h for x in rows)
    assert all(x['status']=='valid' for x in rows[:5])
    assert not any(sha(cp/'solvers'/name)==h for name in inventory().values())
    assert key_of(v) not in inventory()
    out=cp/'solvers'/filename(v,'-'.join([frame,scene,author]))
    with out.open('xb') as dest:dest.write(f.read_bytes())
    assert sha(out)==h
    shutil.copyfile(t,a/('check'+key_of(v)+'.csv'))
    if frame=='KDA':
        with (a/'trials.csv').open('a',newline='') as dest:
            w=csv.writer(dest,lineterminator='\n')
            for x in evidence:w.writerow([v,lane,job,h,x['case'],x['points'],x['seconds']])
        if f.with_suffix('.md').exists():shutil.copyfile(f.with_suffix('.md'),a/('V'+v+'.md'))
    with (a/'versions.csv').open('a',newline='') as dest:
        csv.writer(dest,lineterminator='\n').writerow([v,lane,job,check,out.name,h])
    print(out.name,h)
if __name__=='__main__':freeze(*sys.argv[1:])
