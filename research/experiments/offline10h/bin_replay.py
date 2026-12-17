"""Replay the twelve strong four-bin hints using no future positions in the incoming packet."""
from angle_proof import *
import check
E=HERE/'evidence'
def main():
    packet=E/'t105-blind.jsonl'
    packets=[json.loads(x) for x in packet.read_text().splitlines()]
    assert all(set(t)=={'case','key','sha','width','root','order','bins'} for t in packets)
    assert len(packets)==12
    assert exe_info('tightShape')['source_sha']=='c0467f65e9bca8fa883ae47f277257b64189e072da85eb27fe66fff51ec6a820'
    samples=[];jobs={};verified=[];seen=set()
    for x in packets:
        y={k:x[k]for k in ['case','key','sha','width','root','order','bins']}
        samples.append(y)
        jobs.setdefault(y['case'],[]).append(y)
    judge=check.scorer()
    baseline={}
    for c,a in jobs.items():
        z,h=run.readcase(c);assert all(t['sha']==h and t['width']==4 for t in a)
        t0,process=ask101(z,[(t['root'],t['order'],t['bins'])for t in a],4,128,11,6000,'replay')
        for q,v in zip(a,t0,strict=True):
            assert v['proved']==1
            baseline[c,str(q['key'])]=v['score']
            order=angles.spell(q['root'],q['order'],v['cuts'])
            seen.add((c,tuple(order)))
            rec=dict(case=c,input_sha=h,key=q['key'],version='T105',order=order,**bench.score(z,np.array(order)-1))
            mark=check.check_record(rec,judge);assert mark['verdict']=='valid'
            verified.append(dict(case=c,key=q['key'],arm='replay',input=process['input_sha'],score=rec['score'],proposed=build.sha(np.array(order,'i4').tobytes()),**mark))
    if '--blind-only' in sys.argv:
        print('blind',len(baseline),'optimal in the supplied cell and legal',max(r['error'] for r in verified));return
    table={(r['case'],str(r['key'])):r for r in read(E/'t105-events.csv')}
    for key,v in baseline.items():assert abs(v-float(table[key]['score']))<1.e-10
    for label in ['t100','t100b']:
        p=E/(label+'-wins.csv')
        if not p.exists():continue
        for x in read(p):
            y=list(map(int,x['order'].split()));c=x['case']
            if (c,tuple(y)) in seen:continue
            seen.add((c,tuple(y)));z,h=run.readcase(c);assert h==x['input_sha']
            rec=dict(case=c,input_sha=h,key=x['key'],version=label,order=y,**bench.score(z,np.array(y)-1))
            mark=check.check_record(rec,judge)
            assert mark['verdict']=='valid' and abs(rec['score']-float(x['score']))<1.e-9
            verified.append(dict(case=c,key=x['key'],arm=label,input=h,score=rec['score'],proposed=build.sha(np.array(y,'i4').tobytes()),**mark))
    write(E/'t105-judged.csv',verified)
    print(len(packets),len(verified),max(x['error']for x in verified))
if __name__=='__main__':
    import angle_proof
    angle_proof.CODE101='tightShape'
    main()
