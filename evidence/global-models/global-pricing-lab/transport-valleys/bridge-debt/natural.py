from debt import *
import hashlib,struct
sys.path[:0]=[str(MP),str(MP.parent),str(MP/'branch-payoff')];from fixed_orders import panels;from driver import sources
def num(d):
 h=hashlib.sha256();h.update(struct.pack('<iiqq',d.n,d.L,d.Q,d.B))
 for a in d.items:h.update(struct.pack('<4i',*a))
 for a in d.windows:h.update(struct.pack('<2i',*a))
 h.update(b';')
 for a in sorted(d.edges):h.update(struct.pack('<2i',*a))
 from array import array
 h.update(array('i',d.S).tobytes());h.update(array('i',d.R).tobytes());return h.hexdigest()
def repos():
 from fixed_orders import Instance
 banks={};cache={}
 for c,name,p,ar in panels():
  if p not in cache:cache[p]=num(Instance(p))
  key=cache[p];bs=banks.setdefault(key,[{},{}]);idx=c=='carry'
  for k,u,v in ar:
   for a in((v,)if idx else(u,v)):
    w=tuple(map(int,a.split()));bs[idx].setdefault(w,[]).append([c,name,k])
 return banks
def main(phase):
 bank=repos();lines=[];ref0=json.load(gzip.open(here.parent/'shared-bonds'/(phase+'-results.json.gz')))['rows'];src={p:sha((here/p).read_bytes())for p in('README.md','natural.py','debt.py','../interfaces/multi.py','../valley.cpp')}
 for d,U,T,ep,z,ref in sources(phase):
  i=len(lines);h=num(d);old=ref0[i];assert old['U']==sha(word(U))and old['T']==sha(word(T));a,b=bank.get(h,[{},{}]);A=[w for w in a if w!=tuple(U)and w!=tuple(T)];B=[w for w in b if w not in a and w!=tuple(U)and w!=tuple(T)];assert all(d.judge(word(w))['valid']for w in A+B)
  r=measure(d,U,T,A,B);r['ref']=ref;r['source_matrix_sha']=h;r['extra_word_sources']=[[a[w][:2]for w in A],[b[w][:2]for w in B]];lines.append(r)
  if ep.N:
   p=r['layers']['6'];oc=old['layers']['6']['known'];assert p['lo'][0][0]<=oc['lower'] and p['up'][0][0]==oc['achieved_route_upper']
   print(phase,ref['id'],ep.N,r['known_counts'],[(p['lo'][g][:8],p['up'][g][:8])for g in(0,3)],flush=True)
 (here/(phase+'-results.json.gz')).write_bytes(gzip.compress((json.dumps(dict(source=src,rows=lines),separators=(',',':'))+'\n').encode(),mtime=0))
if __name__=='__main__':
 for q in sys.argv[1:]:main(q)
