from pathlib import Path
import json,gzip,statistics as st
p=Path(__file__).resolve().parent
for la in ('early','late','F24'):
 rs=[r for r in json.load(gzip.open(p/(la+'-results.json.gz')))['rows']if r['N']];ss=[w for r in rs for w in r['strips']];print(la,len(rs),len(ss),'closed',sum(w['whole_face_closed_nonlinear']for w in ss));print('wide short count median max,ratio')
 for j in range(4):
  l=[r['widths'][j]['length']for r in rs];print(rs[0]['widths'][j]['log'],sum(x>0 for x in l),st.median(l),max(l),st.median([a/(r['N']+1)for a,r in zip(l,rs)]))
 print('macro k n med max:')
 for j in range(9):
  l=[r['macro'][j][1]for r in rs];print(rs[0]['macro'][j][0],sum(x>1e-8 for x in l),st.median(l),max(l))
 best=max(rs,key=lambda r:r['widths'][2]['length']);w=best['widths'][2];s=next((v for v in best['strips']if [v['a'],v['b']]==w['ab']),None);print('example',best['ref']['id'],best['ref'].get('pair'),best['N'],best['weak'], {k:v for k,v in s.items()if k!='support'}if s else None)
