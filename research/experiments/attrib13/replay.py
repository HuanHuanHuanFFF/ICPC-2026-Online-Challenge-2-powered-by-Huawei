"""Cross-seed transplantation: state-dependent vs pre-recorded temperature offsets."""
import csv
from statistics import mean
import subprocess as sp
from run import HERE, DATA, OUT, pin, checker
from analyze import read

pin()
dest = OUT/'replay32'
dest.mkdir(exist_ok=False)
ref = {(x['case'],int(x['rep']),int(x['arm'])):x for x in read('fixed32')}
src = (HERE/'audit.cpp').read_text(encoding='utf-8')


def sub(old,new):
    global src
    assert src.count(old)==1,old
    src=src.replace(old,new)


sub('bool useChain, newBase, feedback;', '''bool useChain, newBase, feedback;
double schedule[2][32];
int runId=-1;''')
sub('if (feedback) offset=clamp(offset*.965+step, -.60, .69);',
    '''assert(feedback && adjustments<31);
    if (runId<2) {
        offset=clamp(offset*.965+step, -.60, .69);
        schedule[newBase][adjustments]=offset;
    } else offset=schedule[newBase][adjustments];''')
sub('int arm=c-\'0\';','++runId; int arm=c-\'0\';')
sub('0x9e3779b97f4a7c15ULL*rep','0x9e3779b97f4a7c15ULL*(rep^(runId<2))')
sub('        path.emit();','''        path.emit();
        cout<<" schedule=";
        for (int z=0;z<31;z++) cout<<schedule[newBase][z]<<(z==30?' ':',');''')
(dest/'replay.cpp').write_text(src,encoding='utf-8')
sp.run(['g++','-std=c++23','-O3','-I',OUT,'replay.cpp','-o','replay.exe'],cwd=dest,check=True)
results={}
with (dest/'raw.csv').open('w',newline='') as f:
    writer=None
    for case in sorted(DATA.glob('bench[01]-*.in')):
        check=checker(case)
        for rep in (0,1):
            with case.open('rb') as inp:
                rows=sp.run([dest/'replay.exe','5757',str(rep),'32','4.2'],cwd=dest,
                            stdin=inp,stdout=sp.PIPE,check=True,text=True,timeout=60).stdout.splitlines()
            for i,line in enumerate(rows):
                x=dict(s.split('=',1) for s in line.split())
                a=int(x['arm'])
                if i<2:
                    # Teacher was the other closed-loop replicate; exact SHA-free stream check.
                    assert all(x[k]==ref[case.stem,1-rep,a][k] for k in
                               ('h','common','endSeed','moved','cur','offMean','lastOffset','bh'))
                    continue
                live=ref[case.stem,rep,a]
                off=ref[case.stem,rep,a-1]
                assert all(x[k]==live[k]==off[k] for k in ('bh','common','commonSeed','early','first'))
                assert x['offMean']==ref[case.stem,1-rep,a]['offMean']
                out=dest/f'{case.stem}_{rep}_{a}.out'
                out.write_text(x['perm'].replace(',',' ')+'\n')
                replay=check(out)
                assert abs(replay-float(x['points']))<1e-7
                result=dict(case=case.stem,rep=rep,arm=a,off=off['points'],live=live['points'],replay=replay,
                            diff=float(live['points'])-replay,schedule=x['schedule'],liveOff=live['offMean'],
                            replayOff=x['offMean'],h=x['h'],endSeed=x['endSeed'])
                results[case.stem,rep,a]=result
                if writer is None:
                    writer=csv.DictWriter(f,fieldnames=result)
                    writer.writeheader()
                writer.writerow(result)
                f.flush()
for a in (5,7):
    cases=sorted({k[0] for k in results})
    ds=[mean(results[c,q,a]['diff'] for q in (0,1)) for c in cases]
    print('arm',a,'cases',len(cases),'off/live/replay',
          *[round(sum(float(x[k]) for (c,q,b),x in results.items() if b==a)/2,4)
            for k in ('off','live','replay')])
    print('live-replay',round(sum(ds),4),'by seed',*[round(sum(results[c,q,a]['diff'] for c in cases),4)
          for q in (0,1)],'wins',sum(x>1e-8 for x in ds),'losses',sum(x<-1e-8 for x in ds))
    print('worst',min(zip(ds,cases)),'best',max(zip(ds,cases)))
