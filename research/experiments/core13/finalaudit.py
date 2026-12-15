"""Cross-check the seven V21 reports and the split official rescoring runs.
No saved answer is used for solver initialization. Consolidate only after all
independent reports match and there are no repeated inputs in the holdouts."""
from assemble import auto,raw
from evidence import inspect
import statistics,csv,math,sys

reports={
    'general':['hold21vsv17_1','forestDuel21'],
    'fixed':['pinDuel21'],
    'overlap':['junction21'],
    'timed':['quiet21'],
    'legacy':['hold21vsv5'],
    'pressure':['press21'],
}

def summarize(title,rows):
    n=rows[0][5]
    xs=[float(x[8])for x in rows]
    def sign(y):return int(y>1.e-8)-int(y< -1.e-8)
    rep=[math.fsum(x[10+i]for x in rows) for i in range(n)]
    print(title,len(rows),'x',n,'sum %.6f'%math.fsum(xs),
          'w/t/l',*[sum(sign(x)==i for x in xs)for i in (1,0,-1)],
          'ex-best %.6f worst %.6f median %.6f max_s %.6f'%(
          math.fsum(xs)-max(xs),min(xs),statistics.median(xs),max(x[-1] for x in rows)),
          'by repeat',*[round(i,6) for i in rep])

def run():
    group={}
    allrows=[]
    for label,flags in reports.items():
        group[label]=[]
        for key in flags:
            part=list(inspect(key,False))
            assert all(x[1]=='CF2291A-Fusion-Slots-Astra-V21.1.cpp' and
                       x[2]==('CF2291A-Legacy-Start-Unknown-V5.cpp' if label=='legacy' else 'CF2291A-Relay-Search-Astra-V17.1.cpp')for x in part)
            group[label]+=part
        summarize(label,group[label])
        allrows+=group[label]
    summarize('direct-with-strata',sum((group[k]for k in ['general','fixed','overlap','timed']),[]))
    assert len(set(x[4] for x in allrows))==len(allrows)
    print('all pairs',sum(x[5]for x in allrows))
    with (raw/'holdQuiet21/load.csv').open()as f:load=list(csv.DictReader(f))
    assert len(load)==48
    for k in ['base','trial']:
        times=[float(r['wall_solver_s'])for r in load if r['role']==k]
        busy=[float(r['system_busy']) for r in load if r['role']==k]
        print(k,'wall med/max %.5f %.5f; system busy min/med/max %.4f %.4f %.4f'%(
            statistics.median(times),max(times),min(busy),statistics.median(busy),max(busy)))
    if '--merge' not in sys.argv:return
    dest=auto/'CF2291A_pairs21.csv'
    expected=sorted([list(map(str,row))for row in allrows])
    def read(path):
        with path.open(encoding='utf8')as f:
            q=csv.reader(f)
            return next(q),list(q)
    if dest.exists():
        assert sorted(read(dest)[1])==expected
    else:
        parts=[auto/f'CF2291A_21{tag}.csv'for tag in ('first','second','press','more')]
        recorded=[]
        header=None
        for path in parts:
            h,x=read(path)
            assert header is None or h==header
            header=h
            recorded+=x
        assert sorted(recorded)==expected
        with dest.open('x',encoding='utf8',newline='')as f:
            out=csv.writer(f,lineterminator='\n')
            out.writerow(header);out.writerows(allrows)
        assert sorted(read(dest)[1])==expected
        for path in parts:
            assert not (raw/path.name).exists()
            path.rename(raw/path.name)
    print('merged/bottom-map verification OK')

if __name__=='__main__':run()
