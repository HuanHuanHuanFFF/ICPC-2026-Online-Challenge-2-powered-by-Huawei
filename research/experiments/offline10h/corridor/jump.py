from scan import *
import json
def report(label):
    r=read(out/(label+'.csv'))
    table={}
    for x in (out/(label+'.orders')).read_text().splitlines():
        c,j,k,*seq=x.split();table[c,j,k]=' '.join(seq)
    front={x['case']:x for x in map(json.loads,(field/'frontier.jsonl').read_text().splitlines())}
    prior=collections.defaultdict(float)
    for tag in ['c39','c37','c38']:
        for item in read(out/(tag+'-verified.csv')):prior[item['case']]=max(prior[item['case']],float(item['delta']))
    previous={(x['case'],x['run']):float(x['delta']) for x in read(out/'c43.csv')}
    groups=collections.defaultdict(list);peaks={}
    for row in r:
        c,j,k=row['case'],row['j'],row['k']
        if j=='-1':
            assert abs(float(row['base'])-front[c]['score'])<1.e-8
            if float(row['gain'])>1.e-9 and (c not in peaks or float(peaks[c]['gain'])+1.e-10<float(row['gain'])):peaks[c]=row
        elif k=='1':assert abs(previous[c,j]-float(row['gain']))<1.e-8
        groups[int(j=='-1'),int(k)].append(row)
    summary=[]
    for (kind,k),g in sorted(groups.items()):
        v=lambda y:np.array([float(x[y]) for x in g])
        info=dict(archive=kind,k=k,n=len(g),valid=v('valid').sum(),wins=(v('gain')>1.e-8).sum(),mean=v('gain').mean(),total=v('gain').sum(),us=v('ns').mean()/1000,tail=np.quantile(v('ns'),.95)/1000)
        summary.append(info);print(info)
    save(out/(label+'-summary.csv'),summary)
    wins=[]
    for c,row in sorted(peaks.items()):
        base=front[c]['score'];gain=float(row['gain']);extra=gain-prior[c]
        wins.append(dict(**row,score=base+gain,original=base,prior=prior[c],extra=extra,input_sha=front[c]['input_sha'],order=table[c,row['j'],row['k']]))
        if extra>1.e-8:print(c,row['k'],round(gain,7),round(extra,7))
    if wins:save(out/(label+'-wins.csv'),wins)
    print('best',len(wins),sum(float(r['gain']) for r in wins),'extra',sum(max(0,r['extra']) for r in wins))
if __name__=='__main__':report(sys.argv[1])
