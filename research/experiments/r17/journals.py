"""Export role-level receipts and final reviews, omitting private session identifiers and scratch output."""
from prepare import r,a,sha
from ledger import lines,write,clock
import re,json,hashlib
def clean(x):
    x=re.sub(r'(?i)(?:\b[A-Z]:[\\/]|/mnt/[a-z]/|/home/)[^\s\]\x60"<>]+','[local]',x)
    x=re.sub(r'(?i)[0-9a-f]{8}-(?:[0-9a-f]{4}-){3}[0-9a-f]{12}','[session]',x)
    return x.rstrip()
records=[]
turns=[]
for lane in 'ABCD':
    w=r/'work'/lane
    out=a/('Flame-C' if lane=='C' else 'RLAR-'+lane)
    out.mkdir(exist_ok=True)
    report=[]
    def archive(f):
        if f.is_symlink() or not f.is_file():return
        text=clean(f.read_text(encoding='utf-8-sig',errors='replace'))
        if chr(0) in text:return
        dest=out/(f.name+'.txt' if f.suffix=='.log' else f.name)
        dest.write_text(text+'\n',encoding='utf8',newline='\n')
        records.append(dict(lane=lane,name=f.name,original=sha(f),file=dest.relative_to(a).as_posix(),archived=sha(dest)))
    for f in w.iterdir():
        if f.name=='NOTES.md' or (f.suffix in ('.csv','.tsv') and f.stat().st_size<=110000 and f.stem not in ('points','online','lineage','jump_summary','jump_runs','distance_summary')) or f.name in ('ep.txt','witness.txt','witness.log','credit.log','confirm4.txt','pay4.txt','fee06.log','audit10.log','static.csv'):archive(f)
    counter=0
    for e in lines(r/(lane+'1.ndjson')):
        if e['kind']=='begins':
            counter+=1
            role=('chaser1' if counter%2 else 'chaser2') if lane=='C' else ('actor' if counter%2 else 'reviewer')
            entry=dict(lane=lane,turn=counter,role=role,model=e['model'],thread='',start=clock(e['at']),result=False)
            turns.append(entry)
        if e['kind']=='result':
            text=clean(e['text'])
            entry.update(thread=hashlib.sha256(str(e['session']).encode()).hexdigest()[:12],result=True,end=clock(e['at']))
            if role=='reviewer':
                try:
                    obj=json.loads(text)
                    entry['done']=obj['done'];text=obj['notes']
                except Exception:pass
            report.append(f'## {counter} · {role}\n\n'+text)
    (out/'reviews.md').write_text('# '+lane+' · 完成的回合与审查\n\n'+'\n\n'.join(report)+'\n',encoding='utf8')
write('flow-evidence.csv',records)
write('flow-turns.csv',turns)
for lane in 'ABCD':
    for role in sorted({x['role'] for x in turns if x['lane']==lane}):
        rows=[x for x in turns if x['lane']==lane and x['role']==role and x['result']]
        print(lane,role,len(rows),len({x['thread'] for x in rows}))

