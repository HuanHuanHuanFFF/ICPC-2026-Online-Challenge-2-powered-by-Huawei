"""Direct medians of C vs an additional change in an identical-clock replay."""
from labfast import *
import collections
def deltas(label):
    rows=collections.defaultdict(list)
    for p in sorted((WORK/label).glob('*.json')):
        r=json.loads(p.read_text());rows[r['case']].append(r)
    for case,data in rows.items():
        if data[0]['name'][0]=='Y':
            n=data[0]['name'];names='B'+n[1:]
            if len(data)!=len(names):continue
            tbl=[]
            for r in data:
                path=next((WORK/label).glob(case+'_*_'+n+'_'+str(r['rep'])+'.txt'))
                assert sha(path)==r['trace']
                tbl.append([tuple(map(int,line.split())) for line in path.read_text().splitlines()[1:]])
            assert len(set(map(len,tbl)))==1
            vals={k:[] for k in names}
            for block in zip(*tbl):
                assert len(set(i for t,w,i,m in block))==len(names)
                assert len(set((w,m) for t,w,i,m in block))==1
                for t,w,i,m in block:vals[names[i]].append(t)
            for x in names:
                if x=='C':continue
                direct=[a/b for a,b in zip(vals['C'],vals[x])]
                yield dict(case=case,version=x,n=len(direct),median=statistics.median(direct),total=sum(vals['C'])/sum(vals[x]),
                           geom=statistics.geometric_mean(direct),wins=sum(j>1 for j in direct))
        else:
            base={r['rep']:r for r in data if r['name']=='C'}
            for x in sorted({r['name'] for r in data if r['name']!='C'}):
                p=[(base[r['rep']],r) for r in data if r['name']==x and r['rep'] in base]
                if not p:continue
                yield dict(case=case,version=x,n=len(p),cpu=statistics.geometric_mean(a['cpu']/b['cpu'] for a,b in p),
                           wall=statistics.geometric_mean(a['wall']/b['wall'] for a,b in p))
def review(label,save):
    data=list(deltas(label))
    if save:report(data,HERE/(label+'-delta.csv'))
    if not data:return
    for v in sorted({r['version'] for r in data}):
        q=[r for r in data if r['version']==v]
        fields=['median','total','geom'] if 'median' in q[0] else ['cpu','wall']
        print(v,len(q),sum(x['n'] for x in q),*(round(statistics.geometric_mean(x[k] for x in q),5) for k in fields),sum(x[fields[0]]>1 for x in q))
        print(' '.join(x['case'][5:]+':'+str(round(x[fields[0]],4)) for x in q))
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('label');p.add_argument('--save',action='store_true')
    opt=p.parse_args();review(opt.label,opt.save)
