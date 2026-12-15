"""Rebuild the run audit, keeping public source identifiers but excluding local paths and session IDs."""
import csv,json,hashlib,re,collections,sys
from pathlib import Path
from metrics import read,clock,usage
from prepare import d,a,r
from status import table
def write(name,rows,fields=None):
    with (a/name).open('w',encoding='utf8',newline='') as f:
        writer=csv.DictWriter(f,fieldnames=fields or list(rows[0]),lineterminator='\n')
        writer.writeheader(); writer.writerows(rows)
def redact(text):
    text=re.sub(r'(?i)(?:[A-Z]:[\\/]|/mnt/[a-z]/|/home/)[^\s\]\x60"<>]+','[local]',text)
    text=re.sub(r'(?i)[0-9a-f]{8}-(?:[0-9a-f]{4}-){3}[0-9a-f]{12}','[session]',text)
    text=re.sub(r'(?i)https?://chatgpt.com/c/[\w-]+','[private]',text)
    return text
def rlar():
    audit=[];reviews=['# RLAR 独立审查与实验小结','']
    for lane,log,actor,reviewer in [('A','A1','persistent','high'),('D','D2','max','xhigh')]:
        folder=r/'work'/lane
        turns=[]
        for e in read(folder/(lane+'.transport.jsonl')):
            if e.get('request')=='turn/start':
                assert e['keys']['effort'] in (actor,reviewer)
                rec=dict(lane=lane,num=len(turns)+1,role='Actor' if e['keys']['effort']==actor else 'Reviewer',thread=e['thread'],model=e['keys']['model'],effort=e['keys']['effort'],queued=clock(e['time']),accepted='',completed='',elapsed='',status='queued',tools=0,reported_tokens='')
                turns.append(rec)
                stamp=e['time']
            if e.get('response')=='turn/start':
                stamp=e['time']
                rec.update(accepted=clock(stamp),status='running' if e['ok'] else 'error')
            if 'completed'in e:
                rec.update(completed=clock(e['time']),elapsed=round(e['time']-stamp,2),status=e['completed'])
        if (folder/'STOP').exists():
            for t in turns:
                if t['status']=='queued' and not t['accepted']:t['status']='closed-before-admission'
        audit.extend(turns)
        i=-1
        for ev in read(r/(log+'.ndjson')):
            if ev['kind']=='begins':i+=1
            if not 0<=i<len(turns):continue
            if ev['kind']=='tool':turns[i]['tools']+=1
            if ev['kind']=='result':
                rec=turns[i]
                rec['reported_tokens']=ev.get('tokens',{}).get('gpt-6.3-astra','')
                body=ev['text']
                if rec['role']=='Reviewer':
                    try:
                        review=json.loads(body)
                        body='done = '+str(review['done'])+'\n\n'+review['notes']
                    except Exception:pass
                reviews.extend([f"## {lane} · {(i//2)+1} · {rec['role']} · {rec['effort']}",'',redact(body),''])
        groups=collections.defaultdict(list)
        for t in turns:
            if t['status']=='completed':groups[t['role']].append(t['thread'])
        assert len(set(groups['Actor']))==1 and len(set(groups['Reviewer']))==len(groups['Reviewer'])
        print(lane,'actors',len(set(groups['Actor'])),'reviewers',len(set(groups['Reviewer'])),'completed',sum(map(len,groups.values())))
    write('rlar.csv',audit)
    (a/'reviews.md').write_text('\n'.join(reviews),encoding='utf8',newline='\n')
def evo():
    sources={row['sha256']:row['version'] for row in table(a.parent.parent/'CF2291A_versions.csv')}
    rows=[];api=[];events=[];strategies=[]
    for rootlog in sorted(d.glob('R16*.audit')):
        root=rootlog.with_suffix('')
        tag=root.name.removeprefix('R16')
        jobs=list(read(root/'run'/'scores.jsonl'))
        official={row['job']:row for row in read(root/'run'/'official.jsonl')}
        samples=list(read(root/'parents.jsonl'))
        requests={}; generated={}; effort=''
        cutoff=float('inf')
        for e in read(rootlog):
            if 'start'in e:effort=e['effort']
            if 'failed'in e or 'guard'in e:cutoff=min(cutoff,e['at'])
            if 'wait'in e:
                label='solution' if e['cpp'] else 'probe' if e['wait']==0 else 'variation' if e['kind'].startswith('You must generate TWO') else 'other'
                if e['kind'].startswith('Summarize '):label='summary'
                if 'evolving a search algorithm' in e['kind']:label='meta'
                requests[e['wait']]=(label,e.get('parent',''))
            if 'source' in e:generated[e['sha']]=(e['mode'],e['source'],requests[e['source']][1])
            if 'done'in e:
                v=e['usage'] or {}
                api.append(dict(lane=tag,request=e['done'],attempt=e['attempt'],kind=requests[e['done']][0],effort=effort,end=clock(e['at']),seconds=round(e['seconds'],1),chars=e['chars'],input=v.get('input_tokens'),cached=v.get('cached_input_tokens'),output=v.get('output_tokens'),reasoning=v.get('reasoning_output_tokens')))
            for k in ['exit','failed','rejected','guard']:
                if k in e:events.append(dict(lane=tag,time=clock(e['at']),event=k,detail=redact(str(e.get('reason',e[k])))[:170]))
        for row in read(root/'meta.jsonl'):
            name=('after-stop-' if row['at']>=cutoff else '')+row['event']
            events.append(dict(lane=tag,time=clock(row['at']),event=name,detail=redact(json.dumps({k:v for k,v in row.items() if k not in ('at','event')}))[:260]))
        for job in jobs:
            h=job['sha256'];fb=official.get(job['job'],{})
            mode,idx,parent=generated.get(h,('seed' if fb.get('submitted_sha256') else 'recheck','', ''))
            limit=next((x['at'] for x in read(rootlog) if x.get('wait')==idx),float('inf'))
            z=next((s for s in reversed(samples) if s['sha256']==parent and s['at']<=limit),{})
            if h not in sources and fb.get('submitted_sha256'):sources[h]=sources[fb['submitted_sha256']]
            rows.append(dict(lane=tag,effort=effort,job=job['job'],method=mode,request=idx,version=sources.get(h,''),parent=sources.get(parent,''),parent_sha=parent,population=z.get('count',''),strategy=z.get('strategy',''),sha256=h,validity=job['validity'],dev=job.get('full'),failures=job.get('failures'),official=fb.get('official',''),submission=fb.get('submission','')))
        if samples:
            write('sampling'+tag+'.csv',[dict(lane=tag,iteration=m['iteration'],population=m['count'],strategy=m['strategy'],parent_iteration=m['parent_iteration'],sha256=m['sha256'],time=clock(m['at'])) for m in samples])
        for f in sorted((root/'run/sky/search').glob('iteration_*/code.py')):
            code=f.read_bytes()
            if f.is_symlink() or len(code)>400000:continue
            name='strategy-'+tag+'-'+f.parent.name+'.txt'
            (a/name).write_bytes(code)
            strategies.append(dict(lane=tag,file=name,sha256=hashlib.sha256(code).hexdigest(),bytes=len(code)))
    if strategies:write('strategies.csv',strategies)
    write('lineage.csv',rows);write('requests.csv',api);write('evox-events.csv',events)
    print('evaluations',len(rows),'requests',len(api),'strategy triggers',sum(x['event']=='attempt' for x in events))
if __name__=='__main__':rlar();evo();usage()

