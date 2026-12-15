"""Compute active model wall time using host admission and release, including every RLAR review and EvoX meta."""
import csv, time, json, datetime, collections
from prepare import a,r,d
from gate16 import END
START=END-21600
def read(path):
    if path.exists():
        for line in path.read_text(encoding='utf-8-sig').splitlines():
            try:yield json.loads(line)
            except ValueError:continue
def clock(ts):
    return datetime.datetime.fromtimestamp(ts).strftime('%H:%M:%S')
def usage():
    last=min(END,time.time())
    spans=[]
    detail=[]
    for p in (r/'events').iterdir():
        parts=[x.split() for x in p.read_text().splitlines()]
        start=None
        for stamp,lane,verb in parts:
            if verb=='active':start=float(stamp)
            elif verb=='end' and start is not None:spans.append((lane,start,float(stamp))); start=None
        if start:spans.append((lane,start,last))
    q=sorted([(START,16)]+[(t['at'],t['used']) for t in read(r/'usage.jsonl')])
    def used(x):return min(q,key=lambda pair:abs(x-pair[0]))[1]
    for lo in range(START,int(last),1800):
        hi=min(lo+1800,last)
        seconds=collections.Counter()
        for l,s,e in spans:
            label=l[0] if l[0] in 'ABCDEF' else 'test'
            seconds[label]+=max(0,min(e,hi)-max(s,lo))
        spent=used(hi)-used(lo)
        y=dict(start=clock(lo),end=clock(hi),used=used(hi),delta=spent,remaining=100-used(hi),mean=round(sum(seconds.values())/(hi-lo),3),**{k:round(seconds[k]) for k in ['A','B','C','D','E','F','test']})
        if hi%3600==END%3600:y['projected_remaining']=round(84-(used(hi)-16)*21600/(hi-START),1)
        detail.append(y)
    with (a/'usage.csv').open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(detail[0])+['projected_remaining'],lineterminator='\n')
        w.writeheader();w.writerows(detail)
    print(detail[-2:])
if __name__=='__main__':usage()
