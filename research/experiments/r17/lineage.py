import json,csv,re,hashlib
from ledger import lines,write,clock
from prepare import a,r,d,sha,cp
def rows(f):return list(csv.DictReader(f.open(encoding='utf-8-sig')))
names={sha(f):f.stem.split('-V')[-1] for f in (cp/'solvers').glob('CF2291A-*') if f.suffix in ['.cpp','.rs']}
for f in (cp/'solvers').glob('CF2291A-*'):
    names.setdefault(hashlib.sha256(f.read_bytes().replace(b'\r\n',b'\n')).hexdigest(),f.stem.split('-V')[-1])
cf={x['sha256']:x for x in rows(a/'online.csv')}
registered={x['sha256']:x for x in rows(a/'versions.csv')}
raw=[];links={};roll=[]
for l in ['E','G','E2','G2','G4','E3','G3','E4','G5']:
    base=d/('R17'+l);run=base/'run'
    control=lines(base.with_suffix('.audit'))
    if not control:continue
    parents=lines(base/'parents.jsonl')
    inputs={z['wait']:z for z in control if 'wait' in z and z.get('cpp')}
    generated={z['sha']:z for z in control if 'source' in z}
    for z in lines(run/'official.jsonl'):
        if 'submitted_sha256' in z:names[z['sha256']]=names[z['submitted_sha256']]
    verified={p['sha256'] for p in lines(run/'official.jsonl')}
    # A program is only counted as retained when explicitly present in a native checkpoint.
    programs=set()
    for folder in (run/'sky/checkpoints').glob('checkpoint_*'):
        for file in (folder/'programs').glob('*.json'):
            try:data=json.loads(file.read_bytes())
            except ValueError:continue
            programs.add(hashlib.sha256(data['solution'].encode()).hexdigest())
    roots=0;offspring=0;admitted=0;seen=set();repeats=0
    for z in lines(run/'scores.jsonl'):
        h=z['sha256'];f=run/z['job']/'candidate.cpp';assert sha(f)==h
        if h in seen:
            repeats+=1;continue
        seen.add(h)
        s=generated.get(h)
        if not s:
            # The native fence parser strips whitespace from both ends.
            for info in generated.values():
                req=info['source']
                if not inputs[req]['parent']:continue
                parent=names.get(inputs[req]['parent'])
                if not parent:continue
                from edits import decode
                from prepare import source
                for reply in (d/('R17'+l+'-raw')).glob(f'{req:04d}-*.txt'):
                    try:code,_=decode(reply.read_text(encoding='utf8'),source(parent).read_text(encoding='utf8'))
                    except (ValueError,StopIteration):continue
                    if hashlib.sha256(code.rstrip().encode()).hexdigest()==info['sha'] and code.strip().encode()==f.read_bytes():
                        s=dict(info,mode=info['mode']+'-native-trim')
                        break
                if s:break
        if not s:
            roots+=1
            continue
        offspring+=1
        admitted+=int(h in programs)
        i=inputs[s['source']];parent=i['parent']
        sample=next((x for x in reversed(parents) if x['at']<=i['at']+.01 and x['sha256']==parent),{})
        res=cf.get(h,{})
        x=dict(lane=l,iteration=sample.get('iteration'),job=z['job'],request=s['source'],method=s['mode'],version=names.get(h,''),parent=names.get(parent,''),parent_sha256=parent,population=sample.get('count',''),strategy=sample.get('strategy',''),measured_by='local Pareto' if l in ('E3','G3','E4','G5') else 'CF',sha256=h,local_valid=z['validity'],dev=z.get('full'),short=z.get('short'),failures=z.get('failures'),feedback=h in verified,checkpoint=h in programs,official=res.get('official',''),submission=res.get('submission',''))
        raw.append(x);links[h]=x
    ms=lines(base/'meta.jsonl')
    until=min((t['at'] for t in control if 'failed' in t or 'guard' in t),default=float('inf'))
    skipped=sum(x['at']>=until and x.get('event')=='attempt' for x in ms)
    ms=[x for x in ms if x['at']<until]
    roll.append(dict(lane=l,initial_evaluations=roots,repeats=repeats,guard_loops_excluded=skipped,observed_code_requests=len(inputs),completed_sources=len(generated),evaluated_children=offspring,retained=admitted,attempts=sum(x.get('event')=='attempt' for x in ms),changes=sum(x.get('event')=='returned' and x.get('before')!=x.get('after') for x in ms),restores=sum(x.get('event')=='restore' for x in ms),budget_stops=sum('failed' in x and x.get('reason','').startswith(('lane ','quota or supervisor stop')) for x in control),transport_failures=sum('failed' in x and not x.get('reason','').startswith(('lane ','quota or supervisor stop')) for x in control)))
write('evox.csv',raw);write('evox-totals.csv',roll)
lookup={'A01':'131.2','A02':'159','B01':'135','B02':'158','B03':'161','C01':'131.2','C02':'131.2','C03':'131.2','C04':'131.2','D01':'131.2','Safe166':'166','Shared166':'166.1 + A/hoist6','FanIn166':'166.2 + Q7'}
recs=[]
for h,row in registered.items():
    k=row['check'];v=row['version'];hist=links.get(h,{})
    parent=hist.get('parent') or lookup.get(k,'166' if k.startswith('C') else '')
    res=cf.get(h,{})
    assert sha(cp/'solvers'/row['source'])==h
    checks=rows(a/('check'+v.replace('.','_')+'.csv'))
    assert all(x['sha256']==h for x in checks)
    recs.append(dict(**row,parent=parent,mode=hist.get('method','manual'),checked=len(checks),invalid=sum(x['status']!='valid' for x in checks),max_sec=max(float(x['seconds']) for x in checks),points=res.get('official',''),submission=res.get('submission','')))
write('lineage.csv',recs)
print('Registered',len(recs),'CF',len(cf),'native',len(raw),'retained',sum(x['checkpoint'] for x in raw))
print('Missing parents',[z['version'] for z in recs if not z['parent']])

