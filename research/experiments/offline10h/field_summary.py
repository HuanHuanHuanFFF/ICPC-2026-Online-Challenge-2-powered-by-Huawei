"""Per-input costs and effects. Every contrast is candidate minus named control."""
from review_stats import compare
from lab import *
import argparse
E=HERE/'evidence'
BASE={'t71':(0,17),'t72':(0,17),'t74':(0,17),'t76':(0,7,10),'t77':(0,19,6),'t79':(0,7,14),'t83':(0,11,7),'t85':(0,2,3)}
def collect(labels):
    results=[];effects=[]
    for label in labels:
        key=label.rstrip('bc');rows=read(E/(label+'.csv'));versions=sorted({r['version'] for r in rows})
        groups=collections.defaultdict(list)
        for x in rows:groups[x['version']].append(x)
        assert len(set(map(len,groups.values())))==1
        def take(a):
            return np.array([list(map(float,x['diagnostics'].splitlines()[0].split()[1:])) for x in a],float)
        for v in versions:
            a=groups[v];matrix=take(a);b=matrix.mean(axis=0).tolist()
            results.append(dict(label=label,version=v,n=len(a),cases=len(set(x['case'] for x in a)),
                                valid=sum(x['status']=='ok' and float(x['os_lifetime'])<5 and int(x['peak_ws'])<256*2**20 for x in a),
                                steps=np.mean([int(x['steps']) for x in a]),work=np.mean([int(x['work']) for x in a]),
                                wall=sum(float(x['wall']) for x in a),cpu=sum(float(x['cpu']) for x in a),
                                max_time=max(float(x['os_lifetime']) for x in a),max_ws=max(int(x['peak_ws']) for x in a),
                                **{'v'+str(k):x for k,x in enumerate((b+[0]*9)[:9])}))
            for c in BASE.get(key,[0]):
                src=key.upper()+'_'+str(c)
                if v==src or src not in versions:continue
                effects.append(compare(label,src,v))
        for c in BASE.get(key,[0]):
            lines=[x for x in effects if x['batch']==label and x['base']==key.upper()+'_'+str(c)]
            best=sorted(lines,key=lambda x:-x['avg'])[:4]
            print(label,c,*(f"{x['arm']} {x['avg']:.5f} [{x['lo']:.5f},{x['hi']:.5f}] {x['wins']}W" for x in best))
    write(E/'paid-credits.csv',results);write(E/'paid-diffs.csv',effects)
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--labels',nargs='*')
    q=a.parse_args();collect(q.labels or list(BASE))
