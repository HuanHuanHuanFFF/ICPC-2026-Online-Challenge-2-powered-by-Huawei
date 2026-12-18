"""Recorded worker-level usage only. Do not infer model time from process idle intervals."""
from audit_time import *
E=HERE/'evidence'
groups='e2 e3 e4 e5 g213plus g214 g215 pressure213plus pressure214 pressure215 t71 t72 t72b t74 t74b t76 t76b t77 t79 t83 t85'.split()
def auxiliary():
    judge=[f'e{x}-judge-{k}' for x in (2,3,4,5) for k in range(2 if x>=4 else 3)]
    judge+=[q+'-judged' for q in groups if q.startswith(('g','pressure'))]
    judge+='e2-tail214-wins e4-post-wins wait-view t81-judged t98-judged t105-judged front5-valid'.split()
    rows=[];seen=set()
    for p in sorted(E.glob('*.csv')):
        is_j=p.stem in judge
        if not is_j and not p.name.startswith(('e2-','e4-post-','t67-','t7','t8','t9','t100','t101','t102','t105','m21-')):continue
        with p.open(encoding='utf8') as f:header=f.readline().strip().split(',')
        if is_j:
            assert 'judge_cpu' in header
            a=read(p);rows.append(dict(label=p.stem,kind='judge',n=len(a),cpu=sum(float(x['judge_cpu'])for x in a),
                wall=sum(float(x['judge_wall']) for x in a),span='',start='',stop='',peak=''))
            continue
        if not {'start','stop','cpu','wall','pid','peak_ws'}<=set(header):continue
        a=[x for x in read(p) if seconds(x['start'])>=seconds('2026-12-17T01:08:18+00:00')]
        if not a:continue
        assert not any((x['pid'],x['start']) in seen for x in a)
        seen.update((x['pid'],x['start']) for x in a)
        begin=min(x['start'] for x in a);end=max(x['stop'] for x in a)
        rows.append(dict(label=p.stem,kind='offline',n=len(a),cpu=sum(float(x['cpu'])for x in a),wall=sum(float(x['wall']) for x in a),
            span=seconds(end)-seconds(begin),start=begin,stop=end,peak=max(int(x['peak_ws']) for x in a)))
    assert {x['label'] for x in rows if x['kind']=='judge'}==set(judge)
    write(E/'h10-aux.csv',rows)
    for key in ('judge','offline'):
        a=[x for x in rows if x['kind']==key]
        print(key,len(a),sum(x['n']for x in a),sum(x['cpu']for x in a),sum(x['wall']for x in a))
def total():
    a=[x for p in ('h3','h6','h10') for x in read(E/(p+'-process-usage.csv'))]
    assert len(set(x['group'] for x in a))==len(a)
    print('all primary',len(a),*[sum(float(x[t]) for x in a) for t in ['n','valid','cpu','wall_sum']],min(int(x['min_avail_mib']) for x in a))
if __name__=='__main__':
    make('h10',groups);auxiliary();total()
