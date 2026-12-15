"""Audit stored experiments. Usage: python report.py baseline:group ... .
Write summary.csv and transitions.csv in the build directory. Calls no solver.
"""
from pathlib import Path
import csv,sys,re
b=Path(__file__).resolve().parents[3]/'build/cf2291/assemble13'
def read(group):
    with (b/group/'result.csv').open() as f:
        d={x['case']:x for x in csv.DictReader(f)}
    for name,x in d.items():
        assert x['valid']=='yes',(group,name)
        raw=(b/group/(name+'.score')).read_text()
        assert 'points: '+x['score'] in raw
    return d
def cycles(old,new):
    # Every left port is identified by the task on its left (0=start).
    before=[0]+list(map(int,old.read_text().split()))
    after=[0]+list(map(int,new.read_text().split()))
    assert sorted(before)==sorted(after)==list(range(len(before)))
    pos={x:i for i,x in enumerate(before)}
    rewired={pos[x]:(pos[y]-1)%len(before) for x,y in zip(after,after[1:]+[0])}
    changed={i for i,j in rewired.items() if i!=j}
    count,span=len(changed),max(changed,default=0)-min(changed,default=0)
    parts=[]
    while changed:
        c=next(iter(changed));length=0
        while c in changed:
            changed.remove(c);length+=1;c=rewired[c]
        parts.append(length)
    assert (count-len(parts))%2==0
    return count,span,'+'.join(map(str,sorted(parts,reverse=True)))
default=['v7:'+s for s in ['pureFast','tile1','braid42','hotTile','plusPair','plusTriple','pairFull','release']]
default+= [s+'-ctrl:'+s for s in ['fork1','gated1','gated2']]
default+=['v7r:release2'] if (b/'release2/result.csv').exists() and (b/'v7r/result.csv').exists() else []
with (b/'summary.csv').open('w',newline='') as s,(b/'transitions.csv').open('w',newline='') as t:
    summary=csv.writer(s)
    transitions=csv.writer(t)
    summary.writerow('base group n control score delta W T L max_wall gate_calls hits pair_hits triple_hits'.split())
    transitions.writerow('base group case old new delta wall cuts span cycle_lengths regions hits double triple peak_span'.split())
    for expr in sys.argv[1:] or default:
        base,group=expr.split(':')
        A=read(base);B=read(group)
        assert B.keys()<=A.keys()
        old=new=secs=win=tie=loss=hits=pairs=triples=gate=0
        for case,y in sorted(B.items()):
            raw=(b/group/(case+'.log')).read_text()
            a,c=float(A[case]['score']),float(y['score'])
            old+=a;new+=c;secs=max(secs,float(y['secs']))
            win+=c>a;tie+=a==c;loss+=c<a
            metrics={k:int(v) for k,v in re.findall(r'\b(regions|wins|pw|tw|span)=(\d+)',raw)}
            if 'regions' in metrics:
                gate+=1;hits+=metrics['wins'];pairs+=metrics.get('pw',0);triples+=metrics.get('tw',0)
            else: metrics={}
            name=case+'.out'
            changed=cycles(b/base/name,b/group/name)
            transitions.writerow([base,group,case,a,c,f'{c-a:+.10f}',y['secs'],*changed,*[metrics.get(k,0) for k in ('regions','wins','pw','tw','span')]])
        row=[base,group,len(B),f'{old:.6f}',f'{new:.6f}',f'{new-old:+.6f}',win,tie,loss,secs,gate,hits,pairs,triples]
        summary.writerow(row)
        print(*row)
with (b/'transitions.csv').open() as f:
    rows=list(csv.DictReader(f))
for g in ('fork1','gated1','gated2'):
    active=[r for r in rows if r['group']==g and int(r['regions'])>0]
    if active:
        wide=sum(float(r['delta']) for r in active if r['case'].endswith('-wide'))
        other=sum(float(r['delta']) for r in active if not r['case'].endswith('-wide'))
        print(f'{g}: active={len(active)} wide={wide:+.6f} other={other:+.6f}')
