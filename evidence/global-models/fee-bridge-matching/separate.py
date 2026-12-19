"""Reachable stronger endpoint as strict separating-hyperplane witness."""
from pathlib import Path
from decimal import Decimal,localcontext
from fractions import Fraction
import sys,json,gzip,hashlib,statistics
here=Path(__file__).resolve().parent;arch=here.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(arch));from checker import Instance
def run(src,out):
 base={q['case']:q for q in map(json.loads,gzip.open(here/'all-phases-width4-dev.jsonl.gz','rt'))}
 rs={(x['case'],x['arm']):x for x in (json.loads(l) for l in (arch/'runs/native-gale-dev/records.jsonl').read_text().splitlines())};rows=[]
 for name,a in sorted(base.items()):
  assert a['positive_tangent']==a['single_positive_tangent']==a['geometry_positive_tangent_ignoring_B']==a['geometry_single_positive_tangent_ignoring_B']==0
  raw=Path(src)/(name+'.in');assert hashlib.sha256(raw.read_bytes()).hexdigest()==a['input_sha256'];f=Instance.read(raw)
  parents=arch/'runs/native-gale-dev'/name
  def read(arm):
   buf=(parents/('b0-'+arm+'.out')).read_bytes();assert hashlib.sha256(buf).hexdigest()==rs[name,arm]['output_sha256'];r=f.judge(buf,True);assert r['legal'];return [int(x) for x in buf.split()],r
  old,ref=read('native');X=ref['Q_milli']+ref['G_milli'];B=ref['B'];edges=set(zip(old,old[1:]))
  for arm in ('repeat','seedA','seedB'):
   new,r=read(arm);dg=r['G_milli']-ref['G_milli'];dr=r['R_milli']-ref['R_milli'];dc=r['C']-ref['C'];T=B*500000*dg-X*(B*dr+500000*dc);logu=Decimal(T)/Decimal(500000*X*B);d=Decimal(r['score'])-Decimal(ref['score'])
   if d>0:assert T>0
   er=set(zip(new,new[1:]));rows.append(dict(case=name,arm=arm,input_sha256=a['input_sha256'],start_sha256=ref['order_sha256'],target_sha256=r['order_sha256'],
    direct_gain=str(d),T=T,normal_denominator=500000*X*B,tangent_log_upper=str(logu),separated_from_whole_two_move_hull=bool(T>0),
    new_edges=len(er-edges),moved_labels=sum(x!=y for x,y in zip(old,new)),C_delta=dc,G_milli_delta=dg,R_milli_delta=dr))
 Path(out).write_text(json.dumps(rows,indent=2,sort_keys=True)+'\n');hi=[r for r in rows if Decimal(r['direct_gain'])>0]
 summary={'comparisons':len(rows),'stronger':len(hi),'separated':sum(r['separated_from_whole_two_move_hull'] for r in rows),'graphs_with_stronger':len({r['case'] for r in hi}),
 'gain_range':[str(min(Decimal(r['direct_gain']) for r in hi)),str(max(Decimal(r['direct_gain']) for r in hi))] if hi else [],'new_edges_range':[min(r['new_edges'] for r in hi),max(r['new_edges'] for r in hi)] if hi else []}
 print(summary)
if __name__=='__main__':run(sys.argv[1],sys.argv[2])
