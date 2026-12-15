"""Audit an entire set of terminal receipts against local bytes, timing and held-out validation."""
from prepare import r,a,cp,sha
from ledger import write
import csv,datetime,json,hashlib,collections,sys
def table(f):
    with f.open(encoding='utf-8-sig') as fh:return list(csv.DictReader(fh))
def inspect():
    online=sorted(table(a/'online.csv'),key=lambda x:int(x['submission']))
    pts=table(a/'points.csv')
    assert len(pts)==25*len(online) and len(set(x['submission'] for x in online))==len(online)
    attempts=[l.split() for l in (r/'attempts.txt').read_text().splitlines() if l.strip()]
    stamp={k:float(t) for t,v,k in attempts}
    actual=[]
    assert len(set(x['sha256'] for x in online))==len(online)
    for row in online:
        sid=row['submission'];p=cp/'solvers'/row['source']
        assert sha(p)==row['sha256']
        text=p.read_text(encoding='utf-8-sig').removesuffix('\n')
        shown=hashlib.sha256('\n'.join(t or '\u00a0' for t in text.split('\n')).encode()).hexdigest()
        assert shown==row['display_sha256']
        block=[x for x in pts if x['submission']==sid]
        assert sorted(int(x['test']) for x in block)==list(range(1,26)) and all(x['version']==row['version'] for x in block)
        assert max(int(x['ms']) for x in block)==int(row['ms']) and abs(sum(float(x['points']) for x in block)-float(row['official']))<.0126
        actual.append(datetime.datetime.fromisoformat(row['date']).timestamp())
    timing=[]
    for i,(x,t) in enumerate(zip(online,actual)):
        sid=x['submission'];interval=t-actual[i-2] if i>1 else None
        assert interval is None or interval>=600
        timing.append(dict(version=x['version'],sid=sid,official_time=x['date'],interval_2=interval,request_to_stamp=round(t-stamp[sid],3)))
    write('timing.csv',timing)
    print('verified',len(online),len(pts),'min spacing',min(x['interval_2'] for x in timing[2:]),'positive',sum(float(x['points'])>0 for x in pts))
    print('peak',max((float(x['official']),x['version']) for x in online),'last',online[-1]['version'],online[-1]['official'])
    if 'final' in sys.argv:
        assert len(online)==len(attempts) and set(stamp)==set(x['submission'] for x in online)
        assert all(float(x['active_s'])>=9000 and x['live']=='False' for x in table(a/'lanes.csv'))
        assert not list(r.glob('slot*')) and not list((r/'wait').glob('*'))
        assert len(table(a/'holdout_summary.csv'))==len(json.loads((a/'shortlist.json').read_bytes())['solvers'])
        assert len(table(a/'lanes.csv'))==6
        assert all(v==next(x['version'] for x in online if x['submission']==sid) for t,v,sid in attempts)
        assert all(x['verdict']=='PARTIAL' and int(x['passed'])==25 for x in online)
        for x in table(a/'allocation.csv'):
            t=next(z for z in table(a/'lanes.csv') if z['lane']==x['lane'])
            assert t['active_s']==x['active_s'] and t['requests']==x['completed_intervals']
        assert all(row['parent'] for row in table(a/'lineage.csv'))
        assert {x['version'] for x in table(a/'lineage.csv') if not x['submission']}=={'166.1','166.2'}
        assert len(set(x['sha256'] for x in table(a/'evox.csv')))==len(table(a/'evox.csv'))
        frozen=json.loads((a/'shortlist.json').read_bytes())
        raw=(a/'receipts.txt').read_bytes().splitlines(keepends=True)
        assert any(hashlib.sha256(b''.join(raw[:j])).hexdigest()==frozen['receipts'] for j in range(1,len(raw)+1))
        for x in table(a/'strategy.csv'):
            assert sha(a/x['artifact'])==x['sha256']
        assert not any(x['pending']=='True' and x['strategy_score'] for x in table(a/'strategy.csv'))
        assert (r/'STOP').exists()
    return online
if __name__=='__main__':inspect()
