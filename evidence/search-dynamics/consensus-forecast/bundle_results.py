import gzip,json,csv,collections,statistics,hashlib
from pathlib import Path
H=Path(__file__).resolve().parent
R={}
for m in sorted((H/'raw-bundle').iterdir()):
 mm=[json.loads(p.read_bytes())for p in sorted(m.glob('*.json'))];rs=[r for p in sorted(m.glob('*.tsv.gz'))for r in csv.DictReader(gzip.open(p,'rt'),delimiter='\t')];G=[r for r in rs if float(r['score'])>float(r['root'])+1e-12]
 R[m.name]=dict(parents=len(mm),queries=len(rs),DAG_and_windows=sum(int(r['geom'])for r in rs),hard_and_geo=sum(int(r['aff'])for r in rs),true_positive=len(G),positive_parents=sum(x['best'] is not None for x in mm),positive_even_both_individual_tangents_nonpositive=sum(int(r['solo_u_tangent'])<=0 and int(r['solo_x_tangent'])<=0 for r in G),best_of_graph_mean=sum((x['best']or[0])[0]for x in mm)/len(mm),best=max([(x['best'][0],x['graph'])for x in mm if x['best']],default=None),generator_median_cpu=statistics.median(y['cpu']for y in mm))
rates=collections.defaultdict(list)
for p in (H/'raw-bundle-replay').glob('*.json.gz'):
 a=json.loads(gzip.decompress(p.read_bytes()));e=collections.defaultdict(dict)
 for r in a['runs']:e[r['quota'],r['seed']][r['arm']]=float(r['checked']['score'])
 for (b,s),d in e.items():rates[a['stage'].split('.')[1],b].append((a['source'],d['adopt']-d['discard']))
rr={}
for (stage,quota),vv in rates.items():
 z=collections.defaultdict(list)
 for nm,v in vv:z[nm].append(v)
 gf={k:statistics.mean(x)for k,x in sorted(z.items())};v=[x for _,x in vv]
 rr[f'{stage}-{quota}']=dict(paired=len(v),mean=statistics.mean(v),positive=sum(t>0 for t in v),negative=sum(t<0 for t in v),per_graph=gf,win_tie_loss_graphmeans=[sum(x>1e-12 for x in gf.values()),sum(abs(x)<=1e-12 for x in gf.values()),sum(x<-1e-12 for x in gf.values())])
(H/'bundle-results.json').write_text(json.dumps({'source_only':R,'actual_continuation':rr},indent=2)+'\n')
