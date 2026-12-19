from native_field import *
from bits import splitcodes
def run():
 G=Path(sys.argv[1]);O=H/'split-field';O.mkdir(exist_ok=True)
 for c in json.loads((V/'dev-manifest.json').read_text())['cases']:
  name=c['id'];out=O/(name+'.json.gz')
  if out.exists():continue
  g=Instance.read(G/(name+'.in'));s=V/'runs/native-gale-dev'/name;p=[s/('b0-'+z+'.out')for z in ('native','seedA','seedB')];oo={f.name:[int(x)-1 for x in f.read_bytes().split()]for f in p};rr=[]
  for src,dst in itertools.permutations(oo,2):
   base=codecert(oo[src],oo[dst],g.D)
   for mode in ['median','low','sparse']:
    states,trace=splitcodes(oo[src],oo[dst],g.D,mode);assert len(states)>=base['lower']
    phys=[raw(g,v)for v in states]
    rr.append(dict(source=src,target=dst,mode=mode,lower=base['lower'],old_greedy_steps=base['actual'],steps=len(states),max_new=len(states[0]),trace=trace,geometry_only=sum(b==0 for b,c in phys),all_geometry=all(b==0 for b,c in phys),all_phys=all(not b and c<=g.B for b,c in phys)))
  out.write_bytes(gzip.compress(json.dumps(rr,separators=(',',':')).encode(),mtime=0));print(name,flush=True)
if __name__=='__main__':run()
