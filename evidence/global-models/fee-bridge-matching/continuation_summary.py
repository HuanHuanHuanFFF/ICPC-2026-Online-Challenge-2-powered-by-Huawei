from pathlib import Path
import json,gzip,sys,collections,statistics
from decimal import Decimal as D
def summarize(path):
 records=[json.loads(x) for x in gzip.open(path,'rt')];groups=collections.defaultdict(dict)
 for r in records:groups[r['tickets'],r['case'],r['seed']][r['arm']]=r
 assert len(records)==216 and len(groups)==72 and all(set(x)=={'facet','control','native'} for x in groups.values())
 val=lambda r,k:D(r['deployable_score'] if k=='deploy' else r['final']['score'])
 items=[]
 for (w,c,s),g in groups.items():
  x,y,z=g['facet'],g['control'],g['native']
  items.append(dict(case=c,seed=s,tickets=w,matched=x['matched_control'],
     **{k+'_'+m:float(val(x,k)-val(o,k)) for k in ('deploy','lane') for m,o in [('facet_vs_base',z),('facet_vs_control',y)]},
     deploy_control_vs_base=float(val(y,'deploy')-val(z,'deploy')),facet_fallback=x['fallback'],control_fallback=y['fallback'],native_fallback=z['fallback'],
     facet_arcs=x['added_arc_count'],control_arcs=y['added_arc_count'],facet_survive=x['added_arc_survival'],control_survive=y['added_arc_survival'],
     facet_survive_deployed=0 if x['fallback'] else x['added_arc_survival'],control_survive_deployed=0 if y['fallback'] else y['added_arc_survival']))
 def avg(l):return statistics.mean(l) if l else None
 def metric(g,key):
  vs=[avg([x[key] for x in g if x['case']==c]) for c in sorted({x['case']for x in g})]
  paired=[x[key] for x in g];return dict(n_graphs=len(vs),n_pairs=len(paired),mean=avg(vs),median=statistics.median(vs),WTL=[sum(v>1e-12 for v in vs),sum(abs(v)<=1e-12 for v in vs),sum(v< -1e-12 for v in vs)],range=[min(vs),max(vs)],paired_WTL=[sum(v>1e-12 for v in paired),sum(abs(v)<=1e-12 for v in paired),sum(v< -1e-12 for v in paired)],
   leave_one_graph_out=[min((sum(vs)-v)/(len(vs)-1) for v in vs),max((sum(vs)-v)/(len(vs)-1) for v in vs)])
 report={}
 for w in sorted(set(r['tickets'] for r in records)):
  g=[x for x in items if x['tickets']==w];matched=[x for x in g if x['matched']]
  report[str(w)]={k:metric(matched if 'control' in k else g,k) for k in ('deploy_facet_vs_base','lane_facet_vs_base','deploy_facet_vs_control','lane_facet_vs_control','deploy_control_vs_base')}
  report[str(w)]['all_including_unmatched_control_sensitivity']=metric(g,'deploy_facet_vs_control')
  report[str(w)]['fallback_counts']={a:sum(x[a+'_fallback']for x in g) for a in ['facet','control','native']}
  report[str(w)]['facet_arcs']={a:sum(x[a] for x in g) for a in ['facet_arcs','facet_survive','facet_survive_deployed']}
 return dict(total_records=len(records),independently_raw_scored=sum(r['final']['legal'] for r in records),work_totals_ok=all(int(r['fixed_work']['actual'])==r['tickets'] for r in records),summary=report,paired=items,graph_rows=[dict(case=c,tickets=w,matched=gg[0]['matched'],**{k:avg([x[k] for x in gg])for k in ['deploy_facet_vs_base','deploy_facet_vs_control','lane_facet_vs_base','lane_facet_vs_control']}) for w in sorted(set(r['tickets'] for r in records))for c in sorted(set(r['case'] for r in records))for gg in [[x for x in items if x['case']==c and x['tickets']==w]]])
if __name__=='__main__':
 s=summarize(sys.argv[1]);Path(sys.argv[2]).write_text(json.dumps(s,sort_keys=True,indent=2)+'\n')
 for w,r in s['summary'].items():print(w,{m:(v['mean'],v['WTL']) for m,v in r.items() if 'WTL'in v},'fallback',r['fallback_counts'],'survival',r['facet_arcs'])
