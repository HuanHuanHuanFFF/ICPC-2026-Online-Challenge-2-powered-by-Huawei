"""Join verified receipts, fresh versions, exact sources, and unreviewed work in one local view."""
from prepare import a,r,d,sha,cp
from metrics import read,clock
import csv,time
def table(f):
    with f.open(encoding='utf-8-sig') as src:return list(csv.DictReader(src))
def queue():
    labels={row['check']:row for row in table(a/'versions.csv')}
    previous={row['sha256']:row for row in table(a/'online.csv')}
    for row in labels.values():
        if row['sha256'] not in previous:
            print('queued',row['check'],row['lane'],row['source'].replace('CF2291A-','')[:-4])
    for file in a.glob('check*.csv'):
        tag=file.stem[5:]
        if not tag or tag[0].isdigit() or tag in labels:continue
        recs=table(file)
        print('ready',tag,recs[0]['sha256'][:10],sum(l['status']!='valid' for l in recs),'bad out of',len(recs))
    if (a/'coverage.csv').exists():
        best=[(x['test'],x['current_owners'],x['historical_gain']) for x in table(a/'coverage.csv') if float(x['historical_gain'])]
        print('new records',best)
    done=list(previous.values())
    if done:
        print('official',len(done),'last',done[-1]['version'],done[-1]['official'],'best',max((float(t['official'] or 0),t['version']) for t in done))
if __name__=='__main__':queue()
