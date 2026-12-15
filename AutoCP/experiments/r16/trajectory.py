"""Summaries of visible contest.status fields only. No model identification."""
import csv,sys,datetime,statistics as st,itertools
from pathlib import Path
root=Path('build/cf2291/r16')
folder=root/sys.argv[1]
where=Path(__file__).parent
assert folder.name.isalnum()
def save(path,rows):
    with path.open('w',encoding='utf8',newline='') as file:
        w=csv.DictWriter(file,fieldnames=list(rows[0]),lineterminator='\n')
        w.writeheader()
        w.writerows(rows)
rows=list(csv.DictReader((folder/'submissions.csv').open()))
out=[];public=[];jumps=[]
for who,group in itertools.groupby(rows,key=lambda x:x['handle']):
    allrows=list(group)
    assert allrows==sorted(allrows,key=lambda x:int(x['id']))
    seq=[]
    base=int(allrows[0]['time'])
    idx=int(allrows[0]['rank'])
    for j,x in enumerate(allrows):
        pts=float(x['score'] or 0)
        y=dict(rank=idx,entry=j+1,seconds_from_first=int(x['time'])-base,score=pts,
               verdict=x['verdict'],ms=int(x['ms']),memory_bytes=int(x['bytes']),toolchain=x['compiler'])
        public.append(y)
        if pts<=0:continue
        previous=max(seq,key=lambda a:a['score'],default=None)
        if previous and previous['score']>=909 and pts-previous['score']>=.20-1e-8:
            jumps.append(dict(rank=idx,entry=j+1,submission=x['id'],old_id=previous['submission'],
                    old=previous['score'],new=pts,delta=round(pts-previous['score'],3),
                    old_ms=previous['ms'],new_ms=y['ms'],old_mem=previous['memory_bytes'],
                    new_mem=y['memory_bytes'],same_compiler=y['toolchain']==previous['toolchain']))
        seq.append({**y,'submission':x['id']})
    best=max(seq,key=lambda x:x['score'])
    strong=[x for x in seq if x['score']>=914]
    fast=[x for x in seq if x['ms']<=2500]
    highfast=max(fast,key=lambda x:x['score'],default=None)
    start=next((i for i,x in enumerate(seq) if x['score']>=910),None)
    out.append(dict(rank=idx,handle=who,submissions=len(allrows),positive=len(seq),peak=best['score'],
              peak_id=best['submission'],ms=best['ms'],mib=round(best['memory_bytes']/2**20,2),
              n914=len(strong),n914_le2500=sum(x['ms']<=2500 for x in strong),
              best_le2500=highfast['score'] if highfast else '',fast_id=highfast['submission'] if highfast else '',
              first910=seq[start]['score'] if start is not None else '',
              after910=len(seq)-start-1 if start is not None else '',
              gain=round(best['score']-seq[start]['score'],3) if start is not None else '',
              last=seq[-1]['score']))
assert len(out)==21 and out[-1]['handle']=='HuanF'
save(where/(folder.name+'-leaders.csv'),out)
save(where/(folder.name+'-jumps.csv'),jumps)
save(where/(folder.name+'-anonymous.csv'),public)
print(len(rows),len(jumps),out[-1])
print('leaders with a score >=914 at <=2500ms',[(x['rank'],x['best_le2500'],x['fast_id']) for x in out[:-1] if x['n914_le2500']])
print('median top20 peak ms',st.median(x['ms'] for x in out[:-1]),'median submissions',st.median(x['submissions'] for x in out[:-1]))
