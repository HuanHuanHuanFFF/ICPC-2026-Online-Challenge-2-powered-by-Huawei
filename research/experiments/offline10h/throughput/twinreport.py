from labfast import *
def ratios(rows):
    for r in rows:
        for t in ['direct','filter','all']:
            def get(k):
                return sum(r[j+'_'+k] for j in (['direct','filter'] if t=='all' else [t]))
            if get('nclean')<=0:continue
            for v in r['name'][1:]:
                yield dict(case=r['case'],version=v,scope=t,group=r['name'],rep=r['rep'],
                      scans=get('count'),kept=get('nclean'),moves=get('work'),
                      clean=get('B_clean')/max(1,get(v+'_clean')),
                      raw=get('B_raw')/max(1,get(v+'_raw')),
                      wins=get(v+'_wins')/get('count'))
def load(label):
    return [json.loads(p.read_text()) for p in sorted((WORK/label).glob('*.json'))]
def tabulate(rows):
    q=list(ratios(rows))
    for group in sorted({x['group'] for x in q}):
        for v in group[1:]:
            for t in ['direct','filter','all']:
                b=[r for r in q if r['group']==group and r['version']==v and r['scope']==t]
                if b:
                    print(group,v,t,len(b),sum(r['scans'] for r in b),*(round(statistics.geometric_mean(r[k] for r in b),4) for k in ['clean','raw']),round(statistics.mean(r['wins'] for r in b),3),sum(r['clean']>1 for r in b))
if __name__=='__main__':
    q=argparse.ArgumentParser();q.add_argument('labels',nargs='+');opt=q.parse_args()
    tabulate([r for x in opt.labels for r in load(x)])
