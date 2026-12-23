import csv,gzip,json,statistics,collections
from pathlib import Path
D=Path(__file__).resolve().parent/'raw'; op=lambda f: gzip.open(f,'rt') if f.suffix=='.gz' else open(f)
s=list(csv.DictReader(op(D/'segments.tsv.gz'),delimiter='\t'));p=list(csv.DictReader(op(D/'predictions.tsv'),delimiter='\t'))
def tab(rows):
    z={'n':len(rows)}
    for field in ['mindebt','clockdebt','edge_max']:
        a=sorted(int(x[field]) for x in rows);z[field]={'median':statistics.median(a),'at_most':{str(t):sum(v<=t for v in a) for t in (0,1,2,4,8,16,32)}}
    z['joint_gt2_individual_le2']=sum(int(r['mindebt'])>2>=int(r['edge_max']) for r in rows)
    return z
a={}
for subset,ok in [('all',lambda r:True),('better',lambda r:r['heldbetter']=='1'),('worse_or_equal',lambda r:r['heldbetter']=='0'),('repeat_control',lambda r:True)]:
    rr=[r for r in s if r['repeat']==('1' if subset=='repeat_control' else '0') and ok(r) and r['novel']=='1']
    a[subset]={str(k):tab([r for r in rr if r['k']==str(k)]) for k in [2,3,5]}
a['per_graph']={}
for case in sorted(set(r['graph'] for r in s)):
    rr=[x for x in s if x['graph']==case and x['repeat']=='0' and x['novel']=='1']
    a['per_graph'][case]={str(k):tab([r for r in rr if r['k']==str(k)]) for k in [2,3,5]}
a['predictors']={}
for budget,fn in [('n',lambda r:r['n']==r['budget']),('n4',lambda r:r['n']!=r['budget'])]:
    a['predictors'][budget]={}
    for m in sorted(set(r['method'] for r in p)):
        rr=[r for r in p if r['repeat']=='0' and r['method']==m and fn(r)]
        a['predictors'][budget][m]={c:statistics.mean(int(r[c])/int(r['budget' if c!='pool_flip' else 'pool']) for r in rr) for c in ['hits','cover_thirdarc','pool_flip']}
(D/'summary.json').write_text(json.dumps(a,indent=1)+'\n')
