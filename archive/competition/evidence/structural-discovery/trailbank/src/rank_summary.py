from pathlib import Path
import csv,collections,statistics,math,json
D=Path(__file__).resolve().parents[1];s=list(csv.DictReader((D/'raw/rank_scores.csv').open()));small=[]
for label in ['same','other_rng']:
 for k in [500,12]:
  rows=[r for r in s if r['label']==label and r['K']==str(k) and r['cap']=='4'];tab={}
  for z in rows:tab[(z['method'],int(z['id']))]=z
  for b in ['edge','distance','latest','count','price','countprice','episode','hybrid']:
   counts=collections.Counter();v=[]
   for i in range(10):
    r=tab[b,i]
    for x in ['pool','pool_seen','Y','Y_old','Y_lowonly','Y_new','hit','hit_old','hit_lowonly','hit_new']:counts[x]+=int(r[x])
    v.append(int(r['hit'])-int(tab['distance',i]['hit']))
   # Independent unit is graph/family; count paired families (2 cases) as sensitivity rather than edge-wise CI.
   fam=[sum(v[a:a+2]) for a in range(0,10,2)]
   small.append(dict(label=label,K=k,method=b,**counts,recall=counts['hit']/counts['Y'],precision=counts['hit']/counts['pool'],d_vs_distance=sum(v),pair_wtl=[sum(x>0 for x in v),sum(x==0 for x in v),sum(x<0 for x in v)],fam_delta=fam,macro_recall=sum(int(tab[b,i]['hit'])/max(1,int(tab[b,i]['Y'])) for i in range(10))/10))
(D/'raw/rank_summary.json').write_text(json.dumps(small,indent=2)+'\n')
for r in small:
 if r['K']==12:print(r['label'],r['method'],r['hit'],'/',r['Y'],'splits',r['hit_old'],r['hit_lowonly'],r['hit_new'],'vsdist',r['d_vs_distance'],r['pair_wtl'])
