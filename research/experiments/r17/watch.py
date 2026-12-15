import time,sys,json,csv
from prepare import r,a,d
end=time.time()+int(sys.argv[1])
seen={x['check'] for x in csv.DictReader((a/'versions.csv').open())}
def why():
    q=json.loads((r/'quota.json').read_bytes())
    if not q['run'] or (r/'STOP').exists() or q['used']>=53 or time.time()-q['at']>160:return 'guard'
    for k in r.glob('check*.log'):
        if k.stem[5:] not in seen and not k.with_suffix('.seen').exists():
            if (a/(k.stem+'.csv')).exists() or 'Traceback' in k.read_text(errors='ignore'):return k.stem
    for l in json.loads((r/'lanes.json').read_bytes()):
        f=d/('R17'+l+'.audit')
        if f.exists() and ('"exit": 0' in f.read_text(encoding='utf8')[-94:] or (r/('ack-'+l)).exists()):continue
        if f.exists() and any(x in f.read_text(encoding='utf8')[-350:] for x in ['"failed":','"exit":']):return 'EvoX exit'
    return ''
while time.time()<end:
    m=why()
    if m:print(m);break
    time.sleep(5)
exec(compile((a/'status.py').read_bytes(),'status.py','exec'))
