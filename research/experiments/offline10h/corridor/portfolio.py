from scan import *
import json
def measure(name='portfolio.csv'):
    rows=read(out/name)
    assert len(rows)==16720
    extra={r['case']:r for r in read(here.parent/'evidence/cp-valid.csv')}
    refs={r['case']:r for r in map(json.loads,(field/'frontier.jsonl').read_text().splitlines())}
    arm=[]
    for m in list(range(10))+[-1]:
        sub=[r for r in rows if m<0 or int(r['mode'])==m]
        best=collections.defaultdict(float)
        for r in sub:
            c=r['case'];best[c]=max(best[c],float(r['delta']))
        info=dict(mode=m,n=len(sub),done=sum(int(r['completed']) for r in sub),valid=sum(int(r['valid']) for r in sub),uncertain=sum(int(r['uncertain']) for r in sub),pairs=sum(float(r['delta'])>1.e-8 for r in sub),champions=sum(x>1e-8 for x in best.values()),total=sum(best.values()),usec=np.mean([float(r['ns']) for r in sub])/1000.)
        arm.append(info)
        print(*(round(x,8) if isinstance(x,float) else x for x in info.values()))
    save(out/'portfolio-summary.csv',arm)
    wins={}
    for row in rows:
        c=row['case']
        if float(row['delta'])<=1.e-9:continue
        if c not in wins or float(row['delta'])>float(wins[c]['delta']):wins[c]=row
    values=[]
    sol={}
    for l in (out/(name+'.hits')).read_text().splitlines():
        c,j,m,*a=l.split();sol[c,j,m]=a
    above=0.
    for c,r in sorted(wins.items()):
        baseline=refs[c]['score'];v=float(r['score']);q=float(extra[c]['score']) if c in extra else baseline
        above+=max(0.,v-q)
        values.append(dict(**r,original=baseline,cp=q,over=v-q,input_sha=refs[c]['input_sha'],order=' '.join(sol[c,r['j'],r['mode']])))
        print(c,r['j'],r['mode'],r['delta'],r['novel'],r['changed'],round(v-q,8))
    if values:save(out/'portfolio-wins.csv',values)
    print('extra',above)
if __name__=='__main__':measure()
