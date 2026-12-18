"""Auxiliary native kernels and independent judgements for H3-H6, outside the timed runs."""
from audit_time import *
E=HERE/'evidence'
OTHER=('law-tests t36front0-process t36front-process t36late-process t36short-process t39late-time t39end-time '
       'factored-check t46 t45front-time t45late-time t45short-time t47front2-time t47late-time t47short5-time t47-no-window '
       'woven-time t48pilot-time t48front-time t48late-time t48short-time t50-data t52-dev0 t52-dev1 t57small-speed t57large-speed '
       't57verify-speed t59-usage t59late-usage t60short-usage t60late-usage t62-usage t62late-usage t62full-usage t64-usage '
       't64late-usage t64-deeper t65-usage t65late-usage').split()
JUDGE=('e1-judge-0 e1-judge-1 e1-judge-2 pressure211-judged edge211-judged smoke211-judged t42guard-judged g213-judged '
       'pressure213-judged t48-fork front3-valid front4-valid').split()
def report0():
    rows=[];seen=set()
    for f in OTHER+JUDGE:
        a=read(E/(f+'.csv'));judge=f in JUDGE
        key='judge_' if judge else ''
        cpu=sum(float(x[key+'cpu']) for x in a);wall=sum(float(x[key+'wall']) for x in a)
        if not judge:
            for x in a:
                b=x['start'],x['pid'];assert b not in seen,b
                seen.add(b)
        rows.append(dict(group=f,kind='judge' if judge else 'offline',n=len(a),cpu=round(cpu,6),wall=round(wall,6),
               start='' if judge else min(x['start'] for x in a),end='' if judge else max(x['stop'] for x in a),
               peak='' if judge else max(int(x['peak_ws']) for x in a)))
    for key in ['offline','judge']:
        a=[r for r in rows if r['kind']==key];print(key,len(a),sum(r['n'] for r in a),sum(r['cpu'] for r in a),sum(r['wall'] for r in a))
    write(E/'h6-aux.csv',rows)
if __name__=='__main__':report0()
