"""Emit compact all-name original contact price certificates (i64 little endian);
-1 means the directed contact is geometrically impossible (including self).
"""
from native_bands import *
from struct import pack
V,T,bands,E,W,x,y,aa,bb=native();vals=[];geo=[]
for rev in (False,True):
 m,c,g,r,cl=tpaths(V,T,bands,rev);vals.append(c);geo.append(g)
meta={}
for name in ('before','after'):
 arr=[]
 for i in range(500):
  for j in range(500):
   k=(cl[i],cl[j]);a=vals[0].get(k,10**30);b=vals[1].get(k,10**30)
   v=min(a,b) if name=='before'else a
   arr.append(-1 if i==j or v==10**30 else v)
 raw=b''.join(pack('<q',x)for x in arr);p=Path('all-name-contact-fees-'+name+'-i64le.gz');p.write_bytes(gzip.compress(raw,mtime=0))
 meta[name]=dict(sha256_uncompressed=sha256(raw).hexdigest(),n=500,encoding='row-major signed int64 little endian: minimum native total C for contact i->j, -1 iff impossible including i=j',gzip_bytes=p.stat().st_size)
Path('contact-fee-index.json').write_text(json.dumps(meta,indent=1)+'\n');print(meta)
