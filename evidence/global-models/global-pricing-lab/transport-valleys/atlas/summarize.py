from pathlib import Path
import json,gzip,math,statistics as st
from collections import Counter
here=Path(__file__).resolve().parent
for p in ('F24','early','late'):
 f=here/(p+'-results.json.gz')
 if not f.is_file():continue
 xs=[r for r in json.load(gzip.open(f))['rows']if r['N']];rs=[r for r in xs if r['all_fee_trusted']];print(p,'nonzero',len(xs),'all hard',len(rs))
 for j in range(5):
  a=[x['layers'][j]for x in rs];val=[q['guaranteed_drop']for q in a];single=[q['single_inversion_pair_guaranteed_drop']for q in a];sizes=[q['most_uncuttable']['least_steps']for q in a];pairnum=[q['strongest_barrier']['physical_pairs']for q in a];width=[q['widths'][2]['necessary_low_states']for q in a];gap=[r['layers'][0]['weak']-q['source_route_achievable_worst']for r,q in zip(rs,a)];print(j+2,'barrier',sum(x>1e-9 for x in val),*[round(v,7)for v in(st.median(val),min(val),max(val))],'single',sum(x>1e-9 for x in single),round(st.median(single),6),'group relative',round(st.median(n/r['N']for n,r in zip(sizes,rs)),5),'sole size',st.median(sizes),'weak badstep count',st.median(width),'achieved median gap',st.median(gap),'critical inversions median',st.median(pairnum))
 for i,j in [(0,2),(0,3),(1,4),(1,5),(2,4)]:
  st0=[next(t for t in r['interfaces']if(t['a'],t['b'])==(i,j))for r in rs];print('interface',i,j,'all shared events',sum(z['components']==r['N']for z,r in zip(st0,rs)),'median physical common',st.median(int(z['common_words'])for z in st0))
 for r in sorted(rs,key=lambda r:r['layers'][-1]['guaranteed_drop'],reverse=True)[:2]:
  q=r['layers'][-1];print('example',r['ref']['id'],r['ref'].get('pair'),r['N'],[round(x['guaranteed_drop'],5)for x in r['layers']],q['single_best_job_pair'],q['strongest_barrier']['physical_pairs'],q['most_uncuttable']['least_steps'])
