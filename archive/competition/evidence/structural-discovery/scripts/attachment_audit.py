from pathlib import Path
import collections,csv,hashlib,json,struct
r=Path(__file__).resolve().parents[1]
P=r/'artifact'
m=json.loads((r/'inputs/h10-independent/manifest.json').read_text())
for z in m['cases']:
 assert hashlib.sha256((r/z['path']).read_bytes()).hexdigest()==z['sha256']
def groups(a,b):
 p={x:y for x,y in zip([0]+a,a+[0])};q=dict(zip([0]+b,b+[0]));inv={y:x for x,y in p.items()};out=[]
 unseen=set(x for x in p if p[x]!=q[x])
 while unseen:
  v=min(unseen);cy=[]
  while v in unseen:cy.append(v);unseen.remove(v);v=inv[q[v]]
  out.append(cy)
 return out
rows=[];h=collections.Counter();sums=collections.Counter()
for j,z in enumerate(m['cases'][:10]):
 a=[list(map(int,x.split()[2:])) for x in (P/f'recdata/{j}.log').read_text().splitlines() if x.startswith('REC ')]
 b=list(map(int,(P/f'recdata/{j}.out').read_text().split()));a+=[] if a[-1]==b else [b]
 for k,(u,v) in enumerate(zip(a,a[1:]),1):
  gs=groups(u,v);lens=[len(cc) for cc in gs]
  h.update(lens);rows.append([z['family'],j,k,len(lens),sum(lens),sum(t==2 for t in lens),all(t==2 for t in lens),max(lens)])
sumcsv=list(csv.DictReader((P/'subsets.csv').open()))
M=lambda k:sum(int(x[k]) for x in sumcsv)
sums.update({k:M(k) for k in 'subsets paths legals wins'.split()})
sums.update(known_pairs=len(rows),at_least_two=sum(int(x['mincycles'])>=2 for x in sumcsv),at_least_three=sum(int(x['mincycles'])>=3 for x in sumcsv),full_representable_by_transposes=sum(x[6] for x in rows),has_any_transpose=sum(x[5]>0 for x in rows),transposition_groups=h[2],total_groups=sum(h.values()))
with (r/'raw/known-target-groups.csv').open('w') as f:
 w=csv.writer(f);w.writerow('family id k groups changed two_groups all_two max_length'.split());w.writerows(rows)
res={'sums':dict(sums),'group_lengths':dict(sorted(h.items())),'scope':'Layer 1: post-hoc endpoint pair evidence, not a blind discovery or score result.'}
(r/'raw/attachment_audit.json').write_text(json.dumps(res,indent=2)+'\n');print(res)
