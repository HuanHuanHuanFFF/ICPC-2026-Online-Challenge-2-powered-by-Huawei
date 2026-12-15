"""Paired factorial contrasts. Repetitions are averaged before summing inputs."""
from collections import defaultdict
import csv
from pathlib import Path
from statistics import mean, median
import sys

ROOT = Path(__file__).resolve().parents[3]/'build'/'cf2291'/'attrib13'


def read(tag):
    with (ROOT/tag/'raw.csv').open() as f:
        data = list(csv.DictReader(f))
    return data


def num(v):
    return int(v) if v.isdigit() else float(v) if v else None


def report(tag, rows):
    d = {(r['case'], int(r['rep']), int(r['arm'])): {k:num(v) for k,v in r.items() if k!='case'}
         for r in rows}
    assert len(d) == len(rows)
    cases, reps, arms = (sorted({k[i] for k in d}) for i in range(3))
    assert arms == list(range(8))
    assert len(rows) == len(cases)*len(arms)*len(reps)
    wall = all(x['newBeam'] for x in d.values())
    print(tag,'wall' if wall else 'fixed',len(d),'local valid;',
          sum(x['official'] is not None for x in d.values()),'official valid')
    for case in cases:
        for q in reps:
            if not wall:
                for a in (0,2,4,6):
                    for k in ('bh','common','commonSeed','early','first'):
                        assert d[case,q,a][k] == d[case,q,a+1][k]
                for a in (0,4):
                    for k in ('bh','beamHash','beam','fbound','rbound','f','r'):
                        assert all(d[case,q,a][k] == d[case,0,a+i][k] for i in range(4))
            for a in arms:
                x = d[case,q,a]
                assert x['cost'] <= x['B'] and x['points']+1e-10>=x['sa']>=x['beam']-1e-10
                if not wall:
                    assert x['props'] == sum(x[k+'N'] for k in ('pivot','reloc','single'))
                    assert x['moved'] == sum(x[k+'Mov'] for k in ('pivot','reloc','single'))
    names = [(4,'chain'),(2,'base'),(1,'fb')]
    def take(c,k='points',aa=arms,qset=reps):
        return mean(d[c,q,a][k] for q in qset for a in aa)
    def effect(c,b,k='points',allowed=arms,qset=reps):
        lo = [a for a in allowed if not (a&b)]
        return take(c,k,[a|b for a in lo],qset)-take(c,k,lo,qset)
    def summarize(label, ds):
        vs = list(ds.values())
        p = min(ds,key=ds.get)
        h = max(ds,key=ds.get)
        w,l = sum(x>1e-8 for x in vs),sum(x<-1e-8 for x in vs)
        print(f'{label:12} {sum(vs):+8.4f} {w}/{len(vs)-w-l}/{l} med={median(vs):+.4f} '
              f'min={p}:{ds[p]:+.4f} max={h}:{ds[h]:+.4f}')
    print('arm totals: init beam first mid ph0 ph1 sa circ points | proposals(M), move%, DP gain')
    for a in arms:
        print(a,*[f'{sum(take(c,k,[a]) for c in cases):.4f}' for k in
                  ('init','beam','first','mid','p0','p1','sa','circ','points')],
              round(sum(take(c,'props',[a]) for c in cases)/1e6,3),
              round(100*sum(take(c,'moved',[a]) for c in cases)/sum(take(c,'props',[a]) for c in cases),3),
              round(sum(take(c,'dpGain',[a]) for c in cases),3))
    summarize('beam', {c:effect(c,4,'beam') for c in cases})
    for b,label in names:
        summarize(label, {c:effect(c,b) for c in cases})
        print(label,'by seed',*(round(sum(effect(c,b,qset=[q]) for c in cases),4) for q in reps))
        print(label,'stage',*(round(sum(effect(c,b,k) for c in cases),4) for k in
                               ('beam','first','mid','p0','p1','sa','circ','points')))
        for a in arms:
            if not a&b:
                summarize(f'{label} {a|b}-{a}',{c:effect(c,b,allowed=[a]) for c in cases})
    summarize('7-0', {c:take(c,'points',[7])-take(c,'points',[0]) for c in cases})
    print('repeats: final swing abs avg, max',*(round(fn(abs(d[c,0,a]['points']-d[c,reps[-1],a]['points'])
                                        for c in cases for a in arms),5) for fn in (mean,max)))
    print('case beam chain base fb 7-0 fb(7-6) base(6-4) chain(4-0) fb by rep')
    per = {}
    for c in cases:
        vals = [effect(c,4,'beam'),*[effect(c,b) for b,_ in names],take(c,'points',[7])-take(c,'points',[0]),
                effect(c,1,allowed=[6]),effect(c,2,allowed=[4]),effect(c,4,allowed=[0]),
                *[effect(c,1,qset=[q]) for q in reps]]
        per[c] = vals
        print(f'{c:15}',*(f'{x:+.4f}' for x in vals))
    print('by input group')
    for i in (0,1):
        cs=[c for c in cases if c.startswith(f'bench{i}')]
        print(i,*(round(sum(per[c][j] for c in cs),4) for j in range(8)))
    print('by family')
    for fam in sorted({c.split('-')[1] for c in cases}):
        cs=[c for c in cases if c.endswith('-'+fam)]
        print(f'{fam:9}',*(round(sum(per[c][j] for c in cs),4) for j in range(8)))
    print('V5 diagnostics: density open chains cutFit endFit anyFit% pivotFit/prop, Mprop/s (SA excl DP), '
          'Mprop, move%, first/last move%, offset, sa_s')
    for c in cases:
        aa = [d[c,q,7] for q in reps]
        def m(k): return mean(x[k] for x in aa)
        print(f'{c:15} ',*(round(v,4) for v in [m('density'),m('open'),m('chainCount'),m('cutFit'),
              m('endFit'),100*m('cutAny'),m('pivotFit')/max(1,m('pivotN')),m('props')/(m('sa_s')-m('dp'))/1e6,
              m('props')/1e6,100*m('moved')/m('props'),100*m('early')/12288,100*m('late')/12288,
              m('offMean'),m('sa_s')]))
    if not wall:
        print('rejections: type N, none / blocked / hard / thermal or stay / moved (%), legal, fit')
        for c in [None,*cases]:
            aa = [v for (i,q,a),v in d.items() if a==7 and (c is None or c==i)]
            for kind in ('pivot','reloc','single'):
                def s(k): return sum(x[kind+k] for x in aa)
                print(f'{str(c):15} {kind:6}',s('N'),*(round(100*s(k)/s('N'),3) for k in
                      ('Skip','Block','Hard','Stay','Mov')),s('Legal'),s('Fit'))
    print('all hardOver, overSteps, beamOver',*[sum(v[k] for v in d.values()) for k in
                                                ('hardOver','overSteps','beamOver')])
    for a in (0,4):
        xs=[x for (c,q,z),x in d.items() if z//4==a//4 and x['newBeam']]
        print('pair' if not a else 'chain',len(xs),'fresh beam',
              'complete',sum(x['f']>0 and x['r']>0 for x in xs),
              'same lower',sum(x['fbound']==x['rbound'] for x in xs))
        for k in ('beam_s','price_s','sa_s','cpu_s','elapsed_s','solver_call_s'):
            vs=[x[k] for x in xs]
            print(k,*(round(f(vs),5) for f in (min,median,mean,max)))
    if wall:
        print('V5 throughput detail')
        for (c,q,a),x in sorted(d.items()):
            if a==7 or x['f']<=0 or x['r']<=0:
                print(c,q,a,*(round(x[k],5) for k in ('props','moved','updates','beam','sa','circ','points',
                      'price_s','beam_s','sa_s','dp','circuit_s','relink_s','cpu_s','elapsed_s','solver_call_s','f','r')))


if __name__=='__main__':
    for t in sys.argv[1:]:
        report(t,read(t))
