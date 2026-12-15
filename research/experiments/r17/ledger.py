import json, csv, time, datetime, hashlib, re
from gate import lanes, ledger
from prepare import a,r,d,sha
def write(f,out):
    if not out:return
    keys=list(dict.fromkeys(k for row in out for k in row))
    with (a/f).open('w',newline='',encoding='utf8') as h:
        w=csv.DictWriter(h,fieldnames=keys,lineterminator='\n');w.writeheader();w.writerows(out)
def lines(f):
    if not f.exists():return []
    ret=[]
    for line in f.read_bytes().splitlines():
        try:ret.append(json.loads(line))
        except ValueError:pass
    return ret
def clock(x):return datetime.datetime.fromtimestamp(x).strftime('%H:%M:%S')
def totals():
    end=time.time()
    q=lines(r/'usage.jsonl')
    start=q[0]['start']
    if not q[-1]['run']:end=q[-1]['at']
    events=[];intervals=[]
    for f in sorted((r/'events').glob('*'),key=lambda p:p.stat().st_ctime):
        z={name:float(t) for line in f.read_text().splitlines() if len(line.split())==3 for t,l,name in [line.split()]}
        if 'active' in z:intervals.append((f.name[0],z['active'],z.get('end',end)))
        events.append(dict(lane=f.name[0],event=f.name,**z,queued_seconds=round(z['active']-z['queued'],2) if 'active' in z else '',active_seconds=round(z.get('end',end)-z['active'],2) if 'active' in z else 0))
    write('events.csv',events)
    out=[];old=0
    for k in range(int((end-start)//1800)+1):
        lo=start+1800*k;hi=min(end,lo+1800)
        last=min(q,key=lambda x:abs(x['at']-hi))
        spans={l:round(sum(max(0,min(y,hi)-max(x,lo)) for h,x,y in intervals if h==l),2) for l in lanes}
        total=sum(spans.values())
        acc=sum(max(0,min(y,hi)-x) for h,x,y in intervals)
        out.append(dict(start=clock(lo),end=clock(hi),window=last['window'],used=last['used'],cost=last['cost'],delta=last['cost']-old,average=round(total/(hi-lo),3),**spans,forecast_cost=round(last['cost']*54000/acc,2) if acc and hi==lo+1800 and k%2 else ''))
        old=last['cost']
    write('usage.csv',out)
    print(out[-1])
    totals,live=ledger()
    write('lanes.csv',[dict(lane=k,active_s=round(t,2),deficit_s=round(max(0,9000-t),2),requests=len([x for x in intervals if x[0]==k]),live=any(x.startswith(k) for x in live)) for k,t in totals.items()])
    audit=[]
    for k in 'ABCD':
        w=r/'work'/k
        requests={}
        for row in lines(w/(k+'.transport.jsonl')):
            pid=row['pid']
            if row.get('request')=='turn/start':
                obj=dict(lane=k,at=clock(row['time']),thread=row['thread'],**row['keys'])
                requests[pid]=obj;audit.append(obj)
            if row.get('response')=='turn/start' and pid in requests:requests[pid]['confirmed']=row.get('ok')
            if row.get('completed') and pid in requests:requests[pid]['completed']=row['completed']
    write('hmz.csv',audit)
    for f in ['parents','meta']:
        observations=[]
        for l in ['E','G','E2','G2','E3','G3','G4','E4','G5']:
            trace=lines(d/('R17'+l+'.audit'))
            until=min((x['at'] for x in trace if 'failed' in x or 'guard' in x),default=float('inf'))
            observations.extend(dict(lane=l,before_failure=j['at']<until,**j) for j in lines(d/('R17'+l)/(f+'.jsonl')))
        write(f+'.csv',observations)
    for l in ['E','G','E2','G2','E3','G3','G4','E4','G5']:
        data=lines(d/('R17'+l+'.audit'))
        write(l+'-requests.csv',[{k:v for k,v in t.items() if k not in ('start','pid','kind','reason')} for t in data])
if __name__=='__main__':totals()
