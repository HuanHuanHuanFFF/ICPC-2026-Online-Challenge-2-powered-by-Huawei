import sys,hashlib,json,itertools,gzip
from pathlib import Path
from ideal import codecert
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
def raw(g,q):
 idx={x:i+1 for i,x in enumerate(q)};assert all(idx[x]<idx[y]for x,y in g.D);date=sum(not(l<=idx[i]<=h)for i,(l,h)in enumerate(g.W));t=g.L;c=0
 for x in q:
  _,o,p,z=g.jobs[x];c+=t*p+o*z;t+=o
 return date,c
def main():
 G=Path(sys.argv[1]);O=H/'native-field';O.mkdir(exist_ok=True)
 for c in json.loads((V/'dev-manifest.json').read_text())['cases']:
  n=c['id'];ip=G/(n+'.in');out=O/(n+'.json.gz')
  if out.exists():continue
  g=Instance.read(ip);s=V/'runs/native-gale-dev'/n;files=[s/('b0-'+z+'.out')for z in ('native','seedA','seedB')];ed=H.parents[1]/'global-models/diverse-parent-corridors/early-roots'/n
  if ed.exists():files+=sorted(ed.glob('seed?.[01].perm'))
  ords={x.name:[int(t)-1 for t in x.read_bytes().split()]for x in files};pairs=[(p.name,q.name)for p,q in itertools.permutations(files[:3],2)];pairs+=[(p.name,q.name)for p in files[3:]for q in files[:3]]
  ans=[];tokens={}
  for l,q in pairs:
   old,tar=ords[l],ords[q];cc=codecert(old,tar,g.D);cnt=[]
   for name,seq in zip(['greedy','unary'],cc.pop('paths')):
    ev=[raw(g,v)for v in seq];assert ev[-1][0]==0 and ev[-1][1]<=g.B
    cnt.append(dict(method=name,native_steps=len(seq),valid_intermediate=sum(not bad and C<=g.B for bad,C in ev[:-1]),all_W=all(not bad for bad,_ in ev),all_C=all(C<=g.B for _,C in ev),all_legal=all(not bad and C<=g.B for bad,C in ev),max_window_misses=max(x for x,_ in ev),max_budget_violation=max(0,max(C-g.B for _,C in ev))))
   code=cc.pop('codes');cc['chain']=[x+1 for x in cc['chain']];ans.append(dict(source=l,target=q,**cc,checks=cnt))
  for p in files:tokens[p.name]=g.judge(p)['order_sha256']
  out.write_bytes(gzip.compress(json.dumps(dict(input_sha=c['sha256'],files=tokens,rows=ans),separators=(',',':')).encode(),mtime=0));print(n,len(ans),flush=True)
if __name__=='__main__':main()
