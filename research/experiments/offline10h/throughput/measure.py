"""Paired stage-effect diagnostics for development only."""
from labfast import *
import collections
def effect(labels,arm=4,base=0):
    records=[r for label in labels for r in read(HERE/(label+'.csv'))]
    left={(r['case'],r['seed']):r for r in records if int(r['arm'])==base}
    right={(r['case'],r['seed']):r for r in records if int(r['arm'])==arm}
    assert set(left)==set(right)
    panel=collections.defaultdict(list);a=[];b=[];time=[];spent=[];speed=[]
    for k,r in right.items():
        assert r['input_sha']==left[k]['input_sha']
        panel[k[0]].append(float(r['score'])-float(left[k]['score']))
        valid=r['status']=='ok' and left[k]['status']=='ok'
        if valid:
            a.append(sum(float(r['gain'+str(i)]) for i in range(4)))
            b.append(sum(int(r['adopt'+str(i)]) for i in range(3)))
            time.append(sum(float(r['spent'+str(i)]) for i in range(4)))
            spent.append(float(r['cpu']))
            speed.append(float(r['steps'])/float(left[k]['steps']))
    vals=[statistics.mean(q) for q in panel.values()]
    random0=random.Random(597381)
    samples=sorted(sum(random0.choices(vals,k=len(vals)))/len(vals) for _ in range(4000))
    return dict(labels='+'.join(labels),arm=arm,base=base,graphs=len(vals),pairs=len(left),both_valid=len(a),
        mean=statistics.mean(vals),median=statistics.median(vals),lo=samples[100],hi=samples[3899],
        wins=sum(x>0 for x in vals),ties=sum(x==0 for x in vals),losses=sum(x<0 for x in vals),
        immediate=statistics.mean(a),applied=statistics.mean(b),dp_seconds=statistics.mean(time),
        cpu=statistics.mean(spent),relative_steps=statistics.mean(speed))
if __name__=='__main__':
    out=[]
    for label,n in [('p22',6),('p25',7)]:
        for i in range(1,n):out.append(effect([label],i,0))
    out.append(effect(['p25'],4,6))
    if (HERE/'p26a.csv').exists():
        out.extend(effect(['p26a'],4,b) for b in [0,6])
    if (HERE/'p26b.csv').exists():
        out.extend([effect(['p26b']),effect(['p26a','p26b'])])
    for r in out:
        print(r['labels'],r['arm'],r['base'],r['graphs'],r['pairs'],*(round(r[k],5) for k in ['mean','lo','hi','median','relative_steps']),r['wins'])
    report(out,HERE/'effects.csv')
