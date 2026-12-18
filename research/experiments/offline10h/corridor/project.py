from scan import *
def writepairs():
    # Official local-score receipts, re-parsed by project.cpp. No checkpoint split outside dev.
    import json
    manifest=json.loads((field/'manifest.json').read_text())
    assert sha((field/'orders.txt').read_bytes())==manifest['order_sha']
    values={}
    for line in (field/'orders.txt').read_text().splitlines():
        name,*order=line.split()
        values[tuple(name.split('__'))]=' '.join(order)
    by={}
    for r in read(field/'runs.csv'):
        case=r['case']
        if r['seconds'] in ('5','100') and r['seed'] in ('7189214737','3824050781','6067990547'):
            key=case,r['version'],r['seconds'],r['seed']
            by[case,r['version'],r['seed']]=(r['score']+' '+values[key],r['input_sha'])
    data=[]
    def add(case,mode,a,b):
        path=old/'cases'/(case+'.in')
        if not path.exists() and case=='n48':
            path=old/'src/n48.in'
            if not path.exists():path=here.parents[1]/'dot-48h/B/H00-handoff/research/experiments/dot-b48/evidence/area-pair-witness-n48.in'
        assert sha(path.read_bytes())==a[1]==b[1]
        rel=path.relative_to(root)
        data.append(f'{case} {mode} 0 ../../../../{rel.as_posix()} {a[0]} {b[0]}')
    for case in sorted(set(k[0] for k in by)):
        p=by[case,'AL262','7189214737']
        add(case,51,p,by[case,'AL262','3824050781'])
        add(case,52,p,by[case,'AL262','6067990547'])
        add(case,53,p,by[case,'A299','7189214737'])
    f=field.parent/'release'
    pressure={}
    for line in (f/'pressure-orders.txt').read_text().splitlines():
        label,case,v,*order=line.split()
        pressure[case,v]=' '.join(order)
    q={}
    for r in read(f/'pressure.csv'):
        assert r['status']=='ok'
        key=r['case'],r['version']
        q[key]=(r['score']+' '+pressure[key],r['input_sha'])
    for c in sorted(set(k[0] for k in q)):
        add(c,100,q[c,'V203-raw'],q[c,'V203.1-raw'])
    assert len(data)==64*3+116
    (out/'donors.txt').write_text('\n'.join(data)+'\n',encoding='ascii')
def report():
    rows=read(out/'project.csv')
    by=collections.defaultdict(list)
    for r in rows:
        by[int(r['mode']),r['case'],int(r['j'])].append(r)
    groups=collections.defaultdict(list);picked=[]
    for (m,case,t),x in sorted(by.items()):
        assert len(x)==2
        a,b=x
        assert a['a']==b['b'] and a['b']==b['a']
        simple=max(float(r['simple']) for r in x);gain=max(float(r['dp']) for r in x)
        row=dict(mode=m,case=case,j=t,root=float(a['a']),donor=float(a['b']),width=int(a['width']),volume=int(a['volume']),worse=sum(int(r['over']) for r in x),dp_bad=sum(r['valid']=='0' for r in x),simple=simple,dp=gain,delta=max(gain,simple),plus=max(0,gain-simple),us=sum(float(r['ns']) for r in x)/1000,radial_us=sum(float(r['radial_ns']) for r in x)/1000)
        groups[m].append(row)
        if m>16:picked.append(row)
    summary=[]
    for m,seq in sorted(groups.items()):
        total=lambda k:sum(r[k] for r in seq)
        good=lambda k:sum(r[k]>1e-8 for r in seq)
        n=len(seq)
        s=dict(mode=m,n=n,different=good('width'),width=total('width')/n,bad=total('worse'),dp_bad=total('dp_bad'),simple_wins=good('simple'),dp_wins=good('dp'),strict=good('plus'),merged_wins=good('delta'),simple_gain=total('simple'),dp_gain=total('dp'),total=total('delta'),us=total('us')/n,radial_us=total('radial_us')/n)
        print(s);summary.append(s)
    save(out/'project-summary.csv',summary);save(out/'project-pairs.csv',picked)
if __name__=='__main__':
    if '--write' in sys.argv:writepairs()
    else:report()
