from gate import ledger,root as r
from prepare import d,a
import time,datetime,json,csv
def last(f):
    return f.read_text(encoding='utf-8-sig',errors='replace').strip().splitlines()[-1][:150] if f.exists() and f.stat().st_size else ''
q=json.loads((r/'quota.json').read_bytes())
z,live=ledger()
print(datetime.datetime.now().strftime('%H:%M:%S'),'used',q['used'],'delta',q['cost'],'age',round(time.time()-q['at']),'run',q['run'],'lane-min',*[k+str(round(v/60,1)) for k,v in z.items()],'live',live,'wait',''.join(x.name.split('-')[1] for x in sorted((r/'wait').glob('*'))))
for l in 'ABCD':
    w=r/'work'/l
    f=w/'READY.txt'
    if f.exists() and (w/'STOP').exists():print(l,'released',last(f))
    if (w/'STOP').exists():print(l,'STOP')
for l in list(json.loads((r/'lanes.json').read_bytes()))+['E3','G3']:
    work=d/('R17'+l)
    f=work.with_suffix('.audit')
    if not f.exists():continue
    row=json.loads(f.read_bytes().splitlines()[-1])
    key=next(key for key in row if key!='at')
    print(l,key,str(row[key])[:12],(json.loads((work/'run/awaiting.json').read_bytes())['job'] if (work/'run/awaiting.json').exists() else ''),end=' | ')
print()
frozen=[x['check'] for x in csv.DictReader((a/'versions.csv').open())]
for t in sorted(r.glob('check*.log')):
    id=t.stem[5:]
    if id in frozen:continue
    f=a/(t.stem+'.csv')
    if f.exists():
        x=list(csv.DictReader(f.open()))
        print(id,len(x),[z['case'] for z in x if z['status']!='valid'][:3],max(float(z['seconds']) for z in x))
    else:print(id,last(t))
if (a/'online.csv').exists(): print('CF',last(a/'online.csv')[:30])

