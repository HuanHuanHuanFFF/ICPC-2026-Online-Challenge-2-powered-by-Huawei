"""Publish paired evidence from completed local trials, enforcing immutable source and input identities."""
from release import *
from judge import JUDGED
FOLD=HERE/'findings'/'release'
FIELDS='label case version input_sha source_sha exe_sha status B cost score quality E wall cpu peak_ws start stop judge_points exit os_lifetime'.split()
def audit(label,require=True):
    rows=load(label);assert rows
    out=[];points=[]
    for r in rows:
        p=JUDGED/label/r['path'].name
        if not p.exists():
            if require:raise ValueError('not judged: '+str(p))
            continue
        q=json.loads(p.read_text())
        assert q['row']==sha(r['path']) and q['input']==r['input_sha']==sha(inputfile(r['case']))
        assert q['judge_source']=='b667d71cbbe894311f16f688139922a632a0dd3aace1f9dc83758a8df46cd22e'
        assert (q['valid']=='yes')==(r['status']=='ok')
        assert abs(float(q['points'])-r['score'])<1e-9
        out.append(q);points.append(abs(float(q['points'])-r['score']))
    if not out:raise ValueError(label)
    return dict(label=label,n=len(rows),rated=len(out),valid=sum(v['valid']=='yes' for v in out),
        maxerr=format(max(points),'.12g'),cpu_seconds=sum(x['cpu'] or 0 for x in out),
        wall_seconds=sum(x['wall'] for x in out),peak_ws=max(x['peak_ws'] or 0 for x in out),
        final_time=max(x['stop'] for x in out),scorer=out[-1]['judge_source'])
def source(version):
    if not version.endswith('-raw'):return None
    key=version[:-4]
    if key in RELEASES:return filename(key)
    if key in ('A299','AL262'):return build.original(key)
    return None
def export(name,labels,scored=False):
    rows=[]
    for label in labels:
        if scored:audit(label)
        items=load(label)
        for r in items:
            assert r['input_sha']==sha(inputfile(r['case']))
            f=source(r['version'])
            if f is not None:assert r['source_sha']==sha(f)
            q=JUDGED/label/r['path'].name
            v=json.loads(q.read_text())['points'] if scored else ''
            rows.append(dict(r,label=label,judge_points=v))
    assert len(set((x['label'],x['case'],x['version']) for x in rows))==len(rows)
    rows.sort(key=lambda x:(x['label'],x['case'],x['version']))
    FOLD.mkdir(exist_ok=True)
    table(FOLD/(name+'.csv'),rows,FIELDS)
    with (FOLD/(name+'-orders.txt')).open('w',encoding='ascii',newline='\n') as f:
        for r in rows:print(r['label'],r['case'],r['version'],*r.get('order',[]),file=f)
def verify(name):
    data=list(csv.DictReader((FOLD/(name+'.csv')).open()))
    orders=(FOLD/(name+'-orders.txt')).read_text().splitlines()
    assert len(data)==len(orders)
    summary=collections.Counter()
    for i,(r,line) in enumerate(zip(data,orders)):
        lab,k,v,*tail=line.split(' ',3)
        text=tail[0] if tail else ''
        assert (lab,k,v)==(r['label'],r['case'],r['version'])
        f=source(v)
        if f:assert sha(f)==r['source_sha']
        z,h=readcase(k);assert h==r['input_sha']
        if r['status'] in ('timeout','exit'):
            assert not text.strip() and float(r['score'])==0
            if r['judge_points']:assert float(r['judge_points'])==0
            summary[v,r['status']]+=1
            continue
        q=bench.inspect(z,text)
        assert q['status']==r['status'] and q['cost']==int(r['cost']) and int(r['B'])==z.B
        assert abs(q['score']-float(r['score']))<1e-8
        if r['judge_points']:assert abs(q['score']-float(r['judge_points']))<1e-8
        summary[v,r['status']]+=1
    print(name,len(data),dict(summary),flush=True)
def ordinary(name):
    data=list(csv.DictReader((FOLD/(name+'.csv')).open()))
    groups=collections.defaultdict(dict)
    for r in data:
        assert r['status']=='ok' and float(r['wall'])<5
        groups[r['case']][r['version'][:-4]]=float(r['score'])
    rows=[]
    for v,b in [('V204','V203'),('V204','AL262'),('V204','V203.1'),('V203','AL262'),('V203.1','A299'),('V203','V202'),('V203.1','V202.1'),('V203.1','V203'),('A299','AL262')]:
        if any(v not in row or b not in row for row in groups.values()):continue
        parts=collections.defaultdict(list)
        for case,row in groups.items():parts[case.split('-')[0][:-1]].append(row[v]-row[b])
        for part,d in parts.items():
            x=np.array(d);lo,hi=bootstrap(x)
            item=dict(split=part,version=v,parent=b,n=len(x),total=x.sum(),mean=x.mean(),median=np.median(x),
                      win=sum(x>1e-9),tie=sum(abs(x)<=1e-9),lose=sum(x< -1e-9),lower=lo,upper=hi)
            print(part,v,b,len(x),round(x.sum(),5),round(x.mean(),5),round(lo,5),round(hi,5),item['win'],item['tie'],item['lose'])
            rows.append(item)
    if rows:table(FOLD/(name+'-effects.csv'),rows)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--name');p.add_argument('--export');p.add_argument('--scored',action='store_true')
    p.add_argument('--audit');p.add_argument('--save',type=Path);p.add_argument('--ordinary',action='store_true')
    o=p.parse_args()
    if o.export:export(o.name,o.export.split(','),o.scored)
    if o.name:verify(o.name)
    if o.ordinary:ordinary(o.name)
    if o.audit:
        rows=[]
        for lab in o.audit.split(','):
            q=audit(lab);rows.append(q);print(lab,q['rated'],q['valid'],q['maxerr'],flush=True)
        if o.save:table(o.save,rows)
