import gzip,json,statistics as st
from pathlib import Path
d=Path(__file__).resolve().parent
rows=lambda p:[json.loads(x) for x in gzip.open(d/p,'rt')]
S={}
for coh in ['native','mid','blind']:
 h=rows('hinge-'+coh+'.jsonl.gz');c=rows('cycle-'+coh+'.jsonl.gz');s=rows('same-'+coh+'.jsonl.gz');assert len(h)==len(c)==len(s)==12 and not any(x['truncated']for x in h+s)
 cc={x['case']:x for x in c};z={}
 for k in ['eligible_unary_pivots','positive_conditional_wings','pivots_both_sides','pivots_with_compatible_double_rebate','pivots_with_positive_top_sum','affordable_positive_tangent','true_positive','32x32_no_witness_but_tail_unchecked']:z['hinge_'+k]=sum(v[k]for v in h)
 z.update(hinge_positive_graphs=sum(v['gain']>0 for v in h),hinge_gain_mean=st.mean(v['gain']for v in h),hinge_debt_fraction_range=[min(x['max_independent_rebate_fraction_of_pivot_debt']for x in h),max(x['max_independent_rebate_fraction_of_pivot_debt']for x in h)],same_end_positives=sum(x['positive']for x in s),same_end_positive_graphs=sum(x['positive']>0 for x in s),four_port_cert_max=max(x['max_four_port_optimistic_fraction']for x in s),four_port_upper_positive_pivots=sum(x['four_port_bound_positive_pivots']for x in s))
 for k in ['geometry','paid','geometry_positive_tangent','paid_positive_tangent','positive']:z['cycle_'+k]=sum(x['all'][k]for x in c)
 z['cycle_gain_mean']=st.mean(x['all']['gain']for x in c);z['cycle_positive_graphs']=sum(x['all']['gain']>0 for x in c)
 S[coh]=z
A=rows('stage-profiles.jsonl.gz');W={}
for w in sorted(set(x['work']for x in A)):
 z=[x for x in A if x['work']==w];assert len(z)==12
 W[w]={}
 for k,v in [('hinge',[x['hinge']['gain']for x in z]),('cycle',[x['cycles']['all']['gain']for x in z]),('pair_exact_2',[x['independent_pairs']['gain']for x in z]),('strong_control_0_1_2',[max(x['independent_pairs']['gain'],x['independent_pairs']['single_gain'])for x in z])]:
  W[w][k]=dict(mean=st.mean(v),positive_graphs=sum(a>1e-12 for a in v),max=max(v))
 W[w]['cycle_strictly_beats_strong_control']=sum(x['cycles']['all']['gain']>max(x['independent_pairs']['gain'],x['independent_pairs']['single_gain'])+1e-12 for x in z)
Path(d/'triple-summary.json').write_text(json.dumps(dict(cohorts=S,trajectory=W),sort_keys=True,indent=2)+'\n')
