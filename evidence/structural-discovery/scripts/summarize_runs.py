import sys,json,statistics,random,math
from pathlib import Path
r=Path(__file__).resolve().parents[1];d=r/'runs'/sys.argv[1];rows=[json.loads(x) for x in (d/'runs.jsonl').read_text().splitlines()];rows.sort(key=lambda x:(x['id'],x['seed'],x['arm']))
by={(x['id'],x['seed'],x['arm']):x for x in rows};arms=sorted({x['arm']for x in rows});pairs=sorted({(x['id'],x['seed'])for x in rows});out={'runs':len(rows),'valid':sum(x['valid']for x in rows),'complete_blocks':sum(all((i,j,a)in by for a in arms) for i,j in pairs),'maxCPU':max(x['cpu']for x in rows),'maxWall':max(x['wall']for x in rows),'maxRssKiB':max(x['rss_kib']for x in rows),'comparisons':{}}
for a in arms:
 for b in ('base','shadow','repeat','single','noadapt','nohist'):
  if a==b or b not in arms:continue
  xs=[(i,by[i,j,a]['score']-by[i,j,b]['score'])for i,j in pairs if (i,j,a)in by and(i,j,b)in by]
  if not xs:continue
  fam=sorted(set(i for i,h in xs));v=[statistics.mean(h for j,h in xs if j==i)for i in fam]
  R=random.Random(12909);boots=sorted(sum(R.choices(v,k=len(v)))/len(v) for _ in range(4000))
  out['comparisons'][a+'-'+b]={'blocks':len(xs),'graph_means':v,'mean':statistics.mean(v),'median':statistics.median(v),'cluster95':[boots[100],boots[3899]],'W/T/L':[sum(z>1e-8 for z in v),sum(abs(z)<=1e-8 for z in v),sum(z< -1e-8 for z in v)]}
(d/'summary.json').write_text(json.dumps(out,indent=2)+'\n');print(json.dumps(out,indent=1))
