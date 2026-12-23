"""Independent scorer and optional future labels are post-hoc, not linked to generation."""
import argparse,csv,hashlib,importlib.util,statistics,json,collections
from pathlib import Path
base=Path(__file__).resolve().parents[1];spec=importlib.util.spec_from_file_location('trustedjudge',base.parent/'scripts/judge.py');judge=importlib.util.module_from_spec(spec);spec.loader.exec_module(judge)
def arcs(p):return set(zip(p,p[1:]))
def run(tag,post):
 wd=base/'runs'/tag;rows=[];byprop=[];idx=json.loads((base/'frozen/dev_index.json').read_text())
 for graph in idx:
  i=graph['i'];d=judge.Instance(base.parent/'inputs/h10-independent'/graph['graph'])
  p=tuple(map(int,(base/'frozen'/f'{i}.root').read_text().split()));r=d.judge(' '.join(map(str,p)));assert r['valid'];old=arcs(p)
  supply={(int(xs[0]),int(xs[1])) for l in (base/'frozen'/f'{i}.supply').read_text().splitlines()if(xs:=l.split())}
  for log in sorted(wd.glob(f'{i}-*.tsv')):
   lab=log.stem.split('-',1)[1];data=[l.split('\t')for l in log.read_text().splitlines()];assert data[0][0]=='BASE' and data[-1][0]=='END';assert abs(r['score']-float(data[0][1]))<1e-10
   cmds={int(cols[1]):cols for cols in data if cols[0]=='TRY'};rr=log.with_suffix('.routes');words={int(xs[0]):tuple(map(int,xs[1:]))for l in rr.read_text().splitlines()if(xs:=l.split())};assert all((int(v[10])==1)==(j in words)for j,v in cmds.items())
   trs=[];wins=0;wset=set();ext=0;allnew=set();positive=set();sw=0;hs=collections.Counter()
   for t,z in words.items():
    a=d.judge(' '.join(map(str,z)));assert a['valid'];v=cmds[t]
    assert tuple(map(int,v[12:15]))==(a['cost'],a['quality_milli'],a['risk_milli']) and abs(float(v[11])-a['score'])<1e-10
    delta=a['score']-r['score'];diff=arcs(z)-old;allnew|=diff;external=diff-supply
    wins+=delta>1e-10
    if delta>1e-10:positive|=diff;wset.add(z)
    ext+=bool(external);sec=v[3];sg=sec.split(':')[1].split(',') if sec!='-'else[];esh=(len(sg)==2 and tuple(map(int,sg))not in supply);sw+=bool(esh);hs[v[6]]+=1
    trs.append((delta,z,len(diff),len(external)));byprop.append(dict(graph=i,arm=lab,attempt=t,lead=v[2],companion=v[3],witness=v[4],kind=v[6],outside_comp=esh,delta=delta,newarcs=len(diff),outside=len(external),sha=hashlib.sha256(' '.join(map(str,z)).encode()).hexdigest()))
   real=(arcs(tuple(map(int,(base.parent/'artifact'/'lossdata'/f'{i}.out').read_text().split())))-old) if post else set()
   sm=sorted(trs,key=lambda x:x[0],reverse=True);ate=sm[0] if sm else(None,None,None,None)
   rows.append(dict(graph=i,arm=lab,n=graph['n'],orig=r['score'],tries=len(cmds),valid=len(words),distinct=len({r[1] for r in trs}),wins=wins,unique_wins=len(wset),best_delta=ate[0],median_delta=statistics.median([r[0]for r in trs])if trs else None,best_changed=ate[2],best_outside=ate[3],any_external=ext,outside_comp=sw,external_edges=len(allnew-supply),all_new_edges=len(allnew),future_recall=len(allnew&real)if post else None,future_n=len(real)if post else None,hist=str(dict(hs)),sec=any(v[3]!='-'for v in cmds.values()),source_sec=float(data[-1][-1]),planner_sec=float(data[0][-1])))
 for f2,z in ((wd/'summary.csv',rows),(wd/'proposals.csv',byprop)):
  if z:
   with f2.open('w')as o:w=csv.DictWriter(o,z[0]);w.writeheader();w.writerows(z)
 for a in sorted({v['arm']for v in rows}):
  z=[v for v in rows if v['arm']==a];vals=[v['best_delta']for v in z if v['best_delta']is not None]
  print(a,len(z),'nvalid',sum(v['valid']for v in z), 'winning_graphs',sum(x>1.e-10 for x in vals),'winwords',sum(v['unique_wins']for v in z),'meanBest',statistics.mean(vals)if vals else None,'externalComp',sum(v['outside_comp']for v in z),'cpu',statistics.mean(v['source_sec']for v in z))
if __name__=='__main__':
 ap=argparse.ArgumentParser();ap.add_argument('tag');ap.add_argument('--post',action='store_true');a=ap.parse_args();run(a.tag,a.post)
