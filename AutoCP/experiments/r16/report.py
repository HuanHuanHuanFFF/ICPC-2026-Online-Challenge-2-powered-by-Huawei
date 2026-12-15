import csv, time,json,sys
from metrics import a,r,d,clock,read,usage
from gate16 import END
now=time.time()
active=[p.read_text().split('-')[0] for p in r.glob('slot[0-9]')]
q=json.loads((r/'quota.json').read_bytes())
print(clock(now),'research',round((END-now)/60,1),'min left, weekly remainder',q['remaining'],'meter age',round(now-q['at']),'active',active,'queue',[p.name.split('-')[1] for p in sorted((r/'wait').iterdir())])
for l in json.loads((r/'lanes.json').read_bytes()):
    root=d/('R16'+l)
    events=list(read(root.with_suffix('.audit')))
    target=root/'run'
    logs=list(read(target/'scores.jsonl'))
    status='exit' if 'exit' in events[-1] else 'active' if l in active else 'waiting'
    ready=list(read(target/'awaiting.json'))
    if ready:status='review '+ready[-1]['job']
    print(l,status,'age',round(now-events[-1]['at']),'calls',sum('done' in x for x in events),'eval',len(logs),'CF',len(list(read(target/'official.jsonl'))),'meta',len(list(read(root/'meta.jsonl'))),'fail',sum(('rejected'in x or 'failed'in x)for x in events))
for l,label in [('A','A1'),('D','D2')]:
    w=r/'work'/l
    logs=list(read(r/(label+'.ndjson')))
    print(l,logs[-1]['agent'],logs[-1]['kind'],'age',round(now-logs[-1]['at']),'turns',sum(x['kind']=='begins' for x in logs),'ready',len((w/'READY.txt').read_text(encoding='utf-8-sig').splitlines()) if (w/'READY.txt').exists() else 0)
for k in sorted(r.glob('check*.log')):
    if (a/(k.stem+'.csv')).exists():continue
    root=d/('R16Audit'+k.stem[5:])
    print(k.stem,len(list(read(root/'records.jsonl'))),k.read_text(encoding='utf8',errors='replace').splitlines()[-1][:90])
if '--metrics' in sys.argv:usage()
