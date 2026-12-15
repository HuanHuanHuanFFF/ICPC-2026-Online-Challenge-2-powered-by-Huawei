import numpy as np
import study,sys
def combine(labels,tags):
 blocks=[]
 for tag in tags:
  _,lab,row=study.load(tag)
  assert set(labels).issubset(lab)
  for k,v in row.items():
   a=[v[l] for l in labels];assert all(x['input_sha']==a[0]['input_sha'] and x['seed']==a[0]['seed'] for x in a)
   blocks.append((k[0].split('-')[0],a))
 for j,l in enumerate(labels[1:],1):
  vals=np.array([v[j]['score']-v[0]['score'] for k,v in blocks]);fam={}
  for (k,v),x in zip(blocks,vals):fam.setdefault(k,[]).append(x)
  y=np.array([np.mean(x) for x in fam.values()]); rng=np.random.default_rng(39121)
  bs=rng.choice(y,(30000,len(y)),replace=True).mean(axis=1)
  byf={k:float(sum(z)) for k,z in fam.items()};col=lambda k:max(r[j][k] for _,r in blocks)
  print(l,'vs',labels[0],len(vals),'sum %.7f'%sum(vals),'wins',(vals>1e-8).sum(),'ties',(abs(vals)<=1e-8).sum(),'median %.7f'%np.median(vals),'mean %.7f'%np.mean(vals),'trim1 %.7f'%np.sum(np.sort(vals)[1:-1]),'trim2 %.7f'%np.sum(np.sort(vals)[2:-2]),'positive families',sum(y>1e-8),'/',len(y),'family 95%',np.quantile(bs,[.025,.975]),'CPU %.5f'%col('cpu'),'RSS',col('rss'),'wall %.5f'%col('wall'))
  print(' '.join('%s:%+.5f'%(k,v) for k,v in sorted(byf.items())))
if __name__=='__main__':combine(sys.argv[1].split(','),sys.argv[2:])
