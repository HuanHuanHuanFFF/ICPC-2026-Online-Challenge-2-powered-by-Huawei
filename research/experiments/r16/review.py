"""Isolated external candidate re-evaluation. No access to research directories from the solver."""
from pathlib import Path
import sys,time,shutil,json,hashlib,csv,os
if __name__=='__main__' and len(sys.argv)>1 and sys.argv[1]=='child':
    import ctypes
    assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),12 if Path.cwd().name.endswith(("FiveSafe","Final")) else 3)
    import native_score
    import round14.check as validator
    w=Path.cwd()
    validator.BUILD=w/'inputs'
    src=w/'code.cpp'
    validator.check(src,w/'tiny',[])
    cases=sorted((w/'audit').glob('*.in'))
    ns=native_score.NativeScore(w,cases,'full',scorer=w/'inputs/score.exe')
    rows=[]
    for case in cases:
        if (w/'STOP').exists():sys.exit(3)
        out=w/(case.stem+'.out')
        item=ns._run(w/'tiny/solve.exe',case,out,5.0)
        if item['status']=='valid':
            score,cost,opt=validator.oracle(case.read_text(),out.read_text())
            assert abs(score-item['points'])<1e-7
        rows.append(item)
        with (w/'records.jsonl').open('a') as f:print(json.dumps(item),file=f)
    print('done',len(rows))
    sys.exit()
from prepare import a,r,d,sha,cp
sys.path[:0]=[str(r.parent/'r15'),str(a.parent)]
from box import launch,wait
from cf_versions import filename,source_name
def check(src,label,mode):
    source=src.read_bytes()
    assert 1<len(source)<=65535
    sig=sha(src)
    assert not src.is_symlink()
    inputs=[r.parent/'score.exe',r.parent/'sample1.in',r.parent/'sample2.in']
    cases=[]
    if mode in ['risk','all']:
        cases=sorted((r.parent/'rescue13').glob('*.in'))
        assert len(cases)==24
    if mode in ['all','recheck','holdout','few','risk']:
        role='holdout' if mode=='holdout' else 'recheck'
        extra=[]
        for rec in json.loads((a/(role+'.json')).read_bytes()):
            case=r/role/rec['name']
            assert sha(case)==rec['sha256']
            if mode not in ['few','risk'] or case.name.split('-')[0] in ('riskgrid','chainmix','wide','gates'): extra.append(case)
        cases+=extra
    assert cases
    def prep(w):
        (w/'inputs').mkdir()
        (w/'audit').mkdir()
        for f in inputs:shutil.copyfile(f,w/'inputs'/f.name)
        for f in cases:shutil.copyfile(f,w/'audit'/f.name)
        (w/'code.cpp').write_bytes(source)
        shutil.copyfile(Path(__file__),w/'review.py')
    lab='R16Audit'+label.replace('.','_')
    assert lab.replace('_','').isalnum()
    i,o,p=launch(lab,['review.py','child'],prep)
    print(o.read().decode('utf8','replace')[-400:])
    ret=wait(p)
    w=d/lab
    if ret:print((d/(lab+'.err')).read_text(encoding='utf8',errors='replace')[-1000:]);raise ValueError(ret)
    assert sha(src)==sha(w/'code.cpp')==sig
    for f in inputs:assert sha(f)==sha(w/'inputs'/f.name)
    for f in cases:assert sha(f)==sha(w/'audit'/f.name)
    small=list(map(json.loads,(w/'tiny/checks.jsonl').read_text().splitlines()))
    assert len(small)==5 and all(x['sha256']==sig for x in small)
    other=list(map(json.loads,(w/'records.jsonl').read_text().splitlines()))
    assert {x['case'] for x in other}=={x.name for x in cases}
    rows=small+other
    print(label,sig,'tiny gaps',[round(x['gap'],6) for x in small],'cases',len(rows),'bad',[x['case'] for x in other if x['status']!='valid'],'max seconds',max(x['seconds'] for x in rows),'peak MiB',max(x['peak_mib']for x in rows))
    with (a/('check'+label+'.csv')).open('x',newline='') as f:
        writer=csv.writer(f,lineterminator='\n')
        writer.writerow(['sha256','case','status','gap','points','seconds','peak_mib'])
        for x in rows:writer.writerow([sig,x['case'],x.get('status','valid'),x.get('gap',''),x['points'],round(x['seconds'],4),x['peak_mib']])
if __name__=='__main__':check(Path(sys.argv[1]),sys.argv[2],sys.argv[3])

