"""T98 verify that the partial packets suffice and that extra improvements are legal."""
from angles import *
import check
def run0():
    cases=read(E/'t98-events.csv')
    ref={(x['case'],x['key']):x for x in cases}
    checks=[]
    for d in map(json.loads,(E/'t98-inputs.jsonl').read_text().splitlines()):
        z,h=run.readcase(d['case']);assert h==d['sha']
        y,v,t=decode(z,d['root'],d['order'],d['mask'])
        # No target labels or target order were passed to decode.
        truth=ref[d['case'],str(d['key'])]
        assert t['valid']==int(truth['valid']) and t['delta']==int(truth['delta']) and v[2]<=z.B
        assert abs(float(truth['proposed'])-v[-1])<1.e-9 and float(truth['target'])<=v[-1]+1.e-9
        checks.append(dict(case=d['case'],key=d['key'],score=v[-1],allowed=t['valid'],sha=build.sha(np.array(y,'i4').tobytes())))
    assert len(checks)==13;write(E/'t98-independent.csv',checks)
    exe=check.scorer();rows=[]
    for d in read(E/'t98-ahead.csv'):
        z,h=run.readcase(d['case']);assert h==d['input_sha']
        p=list(map(int,d['order'].split()))
        b=dict(case=d['case'],key=d['key'],input_sha=h,order=p,version='T98',**bench.score(z,np.array(p)-1))
        q=check.check_record(b,exe);assert q['verdict']=='valid' and abs(float(d['score'])-b['score'])<1.e-9
        rows.append(dict(case=d['case'],key=d['key'],score=b['score'],**q))
        if not len(rows)%8:print(len(rows),flush=True)
    write(E/'t98-judged.csv',rows)
    print(len(checks),len(rows),max(x['error'] for x in rows),sum(x['judge_cpu'] for x in rows))
if __name__=='__main__':run0()
