from pathlib import Path
from collections import defaultdict
import json,gzip,sys,statistics,random
H=Path(__file__).resolve().parent

def acc(rows):
 units=defaultdict(list);summary={'scope':'Graph-balanced raw original-score differences; multiple seeds are not independent graphs. Fixed declared aC proposals, not a 5s gain.','failed_roots':[r for r in rows if 'arm'not in r],'rows':len(rows)};rows=[r for r in rows if 'arm'in r];by=defaultdict(dict)
 for r in rows:by[r['case'],r['seed'],r['work']][r['arm']]=r
 extract=lambda r,k:float(r['check'][k]['score'])
 rng=random.Random(162591)
 for (case,seed,budget),d in by.items():
  data={};f=lambda r,k:r['check'][k]['order_sha256'];
  if 1 in d and 0 in d:assert f(d[0],'final')==f(d[1],'final'),'paid discard diverged at equal tickets';data['identical_paid_noop']=1
  if 1 in d and 3 in d:
   assert d[1]['shoulder']['legal6']==d[3]['shoulder']['legal6'] and d[1]['shoulder']['requests']==d[3]['shoulder']['requests'] and d[1]['check'].get('child')==d[3]['check'].get('child');data['same_gen']=1
  for a in d:
   row=d[a];root=extract(row,'root');w=row['words'];sc=row['shoulder'];
   if a in(2,3):
    data[f'adopt{a}']=sc['adopt'];data[f'actual_candidate{a}']=sc['has'+('4' if a==2 else '6')];data[f'entry{a}']=extract(row,'start')-root;data[f'fallback{a}']=sc['oldfallback'];data[f'true_survivor{a}']=sc['alive'];
    old=w['root'].split();child=w['start'].split();final=w['final'].split();edge=lambda p:set(zip(p,p[1:]));new=edge(child)-edge(old);data[f'new_edges{a}']=len(new);data[f'new_edges_alive{a}']=len(new&edge(final))
  for left,right in [(3,1),(2,1),(3,2),(3,0)]:
   if left in d and right in d:data[f'delta_{left}_{right}']=extract(d[left],'final')-extract(d[right],'final')
  units[budget].append([case,seed,data]);
 for budget,records in units.items():
  graph=defaultdict(lambda:defaultdict(list));totals=defaultdict(list)
  for case,seed,q in sorted(records):
   for k,v in q.items():graph[case][k].append(v);totals[k].append(v)
  means={k:statistics.mean([statistics.mean(u[k])for u in graph.values()if k in u])for k in totals};details={k:{case:statistics.mean(d[k])for case,d in graph.items()if k in d}for k in ('delta_3_1','delta_2_1','delta_3_2','entry3','entry2')if k in totals};res={}
  for k,per in details.items():
   v=list(per.values());n=len(v);eps=1e-10;t=sum(abs(x)<=eps for x in v);w=sum(x>eps for x in v);boot=sorted(sum(rng.choice(v)for _ in v)/n for _ in range(6000));res[k]=dict(graph_WTL=[w,t,n-t-w],graph_mean=statistics.mean(v),median=statistics.median(v),descriptive_graph_bootstrap=[boot[150],boot[-151]],per_graph=per)
  summary[str(budget)]=dict(graphs=len(graph),paired_seed_groups=len(records),graph_balanced=means,contrasts=res,sum_counts={k:sum(v)for k,v in totals.items()if k.startswith(('identical','same_gen','adopt','fallback','true_survivor','new_edges','actual_candidate'))})
 return summary
if __name__=='__main__':
 p=Path(sys.argv[1]);rows=[json.loads(l)for l in gzip.open(p,'rt')];s=acc(rows);Path(sys.argv[2]).write_text(json.dumps(s,indent=2)+'\n');print({k:v.get('graph_balanced')for k,v in s.items()if isinstance(v,dict)})
