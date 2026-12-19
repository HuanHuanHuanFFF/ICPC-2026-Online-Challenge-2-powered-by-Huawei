from pathlib import Path
import gzip,json,statistics as st,sys
from decimal import Decimal as D
frozen=list(map(json.loads,gzip.open(sys.argv[1],'rt')));result=list(map(json.loads,gzip.open(sys.argv[2],'rt')));assert len(frozen)==len(result)==24
look={(r['case'],r['seed']):r for r in frozen};rows=[]
for r in result:
 f=look[r['case'],r['seed']];arms=r['arms'];q={'case':r['case'],'seed':r['seed'],'C_adopted':arms['C']['adopted'],'S_adopted':arms['S']['adopted'],'C_arcs':arms['C']['added_arcs'],'C_alive':arms['C']['surviving_arcs'],'S_arcs':arms['S']['added_arcs'],'S_alive':arms['S']['surviving_arcs'],'C_cycle_geometry':f['cycle_counts']['geometry'],'extra_observed':f['native_extra_ticket_overtake_bracket']}
 for k,read in [('immediate',lambda a:D(a['start_score'])),('500k',lambda a:D(a['checkpoint']['score'])),('final',lambda a:D(a['end']['score']))]:
  for a,b in [('C','P'),('C','S'),('S','P')]:q[k+'_'+a+b]=float(read(arms[a])-read(arms[b]))
 q['restart_minus_uninterrupted']=float(D(arms['P']['end']['score'])-D(r['uninterrupted_3M']['score']))
 rows.append(q)
def summary(rs,k):
 cases=sorted({r['case']for r in rs});v=[st.mean(r[k]for r in rs if r['case']==c) for c in cases];obs=[r[k] for r in rs];
 return dict(n=len(rs),cases=len(v),mean=st.mean(v),median=st.median(v),WTL=[sum(y>1e-12 for y in v),sum(abs(y)<=1e-12 for y in v),sum(y< -1e-12 for y in v)],paired=[sum(y>1e-12 for y in obs),sum(abs(y)<=1e-12 for y in obs),sum(y< -1e-12 for y in obs)],leave_one_graph_out=[min((sum(v)-y)/(len(v)-1) for y in v),max((sum(v)-y)/(len(v)-1)for y in v)] if len(v)>1 else None)
report={'new_trajectory_seeds':sorted(set(r['seed']for r in rows)),'rows':rows,'all_final_legal':all(z['end']['legal']for r in result for z in r['arms'].values()),'all_final_checks_identical':all(z['both_runs_identical']for r in result for z in r['arms'].values()),'unique_routes_resumed':sum(r['unique_runs']for r in result)}
report['metrics']={k:summary(rows,k)for k in list(rows[0])if k in ['restart_minus_uninterrupted']or k.startswith(('final_','500k_','immediate_'))}
report['seeds']={str(s):{k:summary([r for r in rows if r['seed']==s],k) for k in ['final_CP','final_CS']}for s in report['new_trajectory_seeds']}
active=[r for r in rows if r['C_adopted']];report.update(adoptions={'C':len(active),'S':sum(r['S_adopted']for r in rows)},immediate_new_arc_survival=[sum(r['C_alive'] for r in rows),sum(r['C_arcs']for r in rows)],cycle_eligible_counts=[min(r['C_cycle_geometry'] for r in rows),int(st.median(r['C_cycle_geometry'] for r in rows)),max(r['C_cycle_geometry'] for r in rows)],first_sampled_native_overtake_upper_ticket_counts={str(k):sum(r['extra_observed'][1]==k for r in active)for k in [1000,5000,25000,50000,100000,400000,None]},triggered_only_secondary=summary(active,'final_CP') if active else None)
m=report['metrics'];report['passes_formal_triage']=m['final_CP']['WTL'][0]>=7 and min(x['final_CP']['mean'] for x in report['seeds'].values())>0 and m['final_CS']['mean']>0 and m['final_CP']['leave_one_graph_out'][0]>0
Path(sys.argv[3]).write_text(json.dumps(report,sort_keys=True,indent=2)+'\n')
print(report['adoptions'],report['immediate_new_arc_survival'],report['passes_formal_triage'],report['first_sampled_native_overtake_upper_ticket_counts']);print({k:(v['mean'],v['WTL'])for k,v in m.items()})
