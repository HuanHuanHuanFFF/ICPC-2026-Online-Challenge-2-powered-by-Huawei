"""Collect 64 feasible offline reference orders from declared tables, then judge independently."""
from check import *
EVIDENCE=HERE/'evidence'
def table(label):
    if label=='H5':
        yield from map(json.loads,(OLD/'findings/reference/frontier.jsonl').read_text().splitlines());return
    p=HERE/'corridor/data'/(label+'.csv') if label.startswith('c') and '-verified' in label else EVIDENCE/(label+'.csv')
    if label=='near':p=HERE/'throughput/advances.csv'
    yield from read(p)
def parse(label,x,z,h):
    assert x['input_sha']==h,(label,x['case'])
    order=x['order'];order=list(map(int,order.split())) if isinstance(order,str) else order
    t=bench.score(z,[q-1 for q in order])
    assert t['status']=='ok' and abs(float(x.get('score',x.get('best')))-t['score'])<1e-8,(label,x['case'],t)
    return dict(case=x['case'],input_sha=h,version=x.get('version',label),source=label,seed=x.get('seed',''),**t,order=order)
def collect(labels,tag,recheck=True):
    init={};best={};stats=[];rows=[]
    if recheck:exe=scorer()
    for lab in ['H5']+labels:
        old=best.copy();hi={};n=0
        for x in table(lab):
            name=x['case'];n+=1
            z,h=run.readcase(name);u=parse(lab,x,z,h)
            if name not in hi or u['score']>hi[name]['score']:hi[name]=u
            if name not in best or u['score']>best[name]['score']+1.e-10:best[name]=u
        if not init:init=best.copy();old=best.copy()
        assert set(best)==set(dev())
        gain=[v['score']-init[c]['score'] for c,v in hi.items()]
        diff=[v['score']-old[c]['score'] for c,v in best.items()]
        for c,v in hi.items():rows.append(dict(case=c,source=lab,score=v['score'],vs_H5=v['score']-init[c]['score'],added=best[c]['score']-old[c]['score']))
        m=dict(label=lab,orders=n,cases=len(hi),over_H5=sum(d>1.e-10 for d in gain),sum_positive=sum(max(0,d) for d in gain),added=sum(d>1.e-10 for d in diff),increment=sum(diff),total=sum(best[c]['score']-init[c]['score'] for c in dev()))
        stats.append(m);print(m,flush=True)
    write(EVIDENCE/(tag+'-steps.csv'),stats);write(EVIDENCE/(tag+'-cases.csv'),rows)
    results=[]
    for k in dev():
        r=best[k];r['delta_H5']=r['score']-init[k]['score']
        if recheck:r.update(check_record(r,exe));assert r['verdict']=='valid'
        results.append({**r,'order':' '.join(map(str,r['order']))})
    write(EVIDENCE/(tag+('-valid' if recheck else '-preliminary')+'.csv'),results)
    print('sources',collections.Counter(x['source'] for x in results),flush=True)
    print('wins',sum(x['delta_H5']>1.e-10 for x in results),np.mean([x['delta_H5'] for x in results]),flush=True)
    if recheck:print('max scorer difference',max(x['error'] for x in results),flush=True)
H3=['cp-valid','c37-verified','c38-verified','c39-verified','t22a-winners','t22f-winners','t22b-winners','t20','t20b']
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--preliminary',action='store_true')
    a.add_argument('--label',default='front1');a.add_argument('--extra',default='')
    v=a.parse_args();collect(H3+[x for x in v.extra.split(',') if x],v.label,not v.preliminary)
