import csv,sys
from run import root
from statistics import median,mean
def summary(tag,detail=True):
    data=list(csv.DictReader((root/tag/'results.csv').open()))
    d={(r['name'],int(r['rep']),r['arm']):r for r in data}
    arms=sorted(set(r['arm'] for r in data))
    print(tag,arms)
    for arm in arms:
        rows=[r for r in data if r['arm']==arm]
        def tot(key):return sum(float(r[key]) for r in rows)
        def avg(a,b):return tot(a)/max(1,tot(b))
        print(arm,len(rows), 'patch/warm/final vs beam',*[round(tot(x)-tot('base'),6) for x in ('patch','warm','final')])
        print(' avg wall',*[round(tot(x)/len(rows),5) for x in ('patchTime','warmTime','finalTime')])
        print(' max wall',max(float(r['finalTime']) for r in rows))
        if arm=='0':continue
        print('  gen/offers/sets/matched/paid/win/init/term',*[int(tot(x)) for x in 'rounds offers selected matched paid improved initial terminal'.split()])
        print('  slots/runs/choices/changes per round/net per win/loss in sigmas',*[round(x,3) for x in
                [avg('slots','selected'),avg('runs','selected'),avg('options','steps'),avg('changes','paid'),avg('net','improved'),avg('loss','paid')]])
    def delta(name,arm,phase,rep):
        return float(d[(name,rep,arm)][phase])-float(d[(name,rep,arms[0])][phase])
    names=sorted(set(x[0]for x in d))
    reps=sorted(set(x[1]for x in d))
    for arm in arms[1:]:
        diffs={}
        for phase in ['warm','final']:
            v=diffs[phase]=[mean(delta(n,arm,phase,i) for i in reps) for n in names]
            print(arm,phase,'sum/median/worst/best/wo-best/wins/losses',*[round(x,6) for x in [sum(v),median(v),min(v),max(v),sum(v)-max(v),sum(x>0 for x in v),sum(x<0 for x in v)]])
            print('  by rep',*[round(sum(delta(n,arm,phase,i) for n in names),5) for i in reps])
            print('  ridge/bench',*[round(sum(x for x,n in zip(v,names) if n.startswith('bench0-')==bench),6)
                                        for bench in [False,True]])
        if len(arms)<=4 and detail:
            for name,w,f in zip(names,diffs['warm'],diffs['final']):
                print('%-20s  %+.5f  %+.5f'%(name,w,f))
if __name__=='__main__':
    for x in sys.argv[1:]:
        if x!='--brief':summary(x,'--brief' not in sys.argv)
