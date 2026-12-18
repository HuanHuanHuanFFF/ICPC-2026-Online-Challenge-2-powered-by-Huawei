import gzip,json,math,statistics as st
from pathlib import Path
p=Path(__file__).resolve().parent
for g in ('early','late','F24'):
 rs=[r for r in json.load(gzip.open(p/(g+'-results.json.gz')))['rows']if r['N']];ll=[math.log10(int(r['common_words']))for r in rs];fa=[math.log10(int(r['A_words'])+int(r['B_words'])-int(r['common_words']))for r in rs];sw=[r['indiscriminate_switch_drop']for r in rs];lo=[r['A_B_separate_drop'][0]for r in rs];rv=[r['A_B_separate_drop'][1]for r in rs];ss=[r['biggest_no_switch_steps']for r in rs];frac=[v/r['N']for v,r in zip(ss,rs)];print(g,len(rs),'common_log',min(ll),st.median(ll),max(ll),'common frac logmedian',st.median([a-b for a,b in zip(ll,fa)]),'indiv',sum(a>1e-8 for a in lo),sum(a>1e-8 for a in rv),'joint',sum(a>1e-8 for a in sw),st.median(sw),max(sw),'indiv median',st.median(lo),st.median(rv),'comp count median',st.median(r['components']for r in rs),'no_switch',st.median(ss),max(ss),st.median(frac),max(frac))
 for t in (0,1,2,3,4):
  w=[r['widths'][t]['at_least']for r in rs];print(rs[0]['widths'][t]['log'],sum(x>0 for x in w),st.median(w),max(w),st.median(x/(1+r['N'])for x,r in zip(w,rs)))
 for r in [max(rs,key=lambda r:r['indiscriminate_switch_drop']),max(rs,key=lambda r:r['biggest_no_switch_steps']/r['N'])]:print('example',r['ref']['id'],r['ref'].get('pair'),r['N'],r['common_words'],r['biggest_no_switch_steps'],r['indiscriminate_switch_drop'],r['critical_component'])
