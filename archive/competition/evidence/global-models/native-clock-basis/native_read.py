import gzip,hashlib
from pathlib import Path
def parse():
 raw=gzip.decompress(Path('five-clock-native-500.in.gz').read_bytes());it=iter(raw.decode().splitlines());n,L,B=map(int,next(it).split());data=[list(map(int,next(it).split()))for i in range(n)];V=[(o,p)for q,o,p,z in data];c0=sum(L*p+o*z for q,o,p,z in data)
 for s in range(2*n):assert len(next(it).split())==n
 E=[tuple(int(x)-1 for x in next(it).split())for i in range(int(next(it)))];W=[tuple(int(x)-1 for x in next(it).split())for i in range(n)];assert next(it,None)is None
 return V,E,W,B,c0,hashlib.sha256(raw).hexdigest()
def C(pi,V,c0):
 o=0;c=c0
 for u in pi:c+=o*V[u][1];o+=V[u][0]
 return c
def legal(pi,E,W):
 if sorted(pi)!=list(range(len(W))):return False
 a={u:t for t,u in enumerate(pi)}
 return all(a[u]<a[v]for u,v in E)and all(x<=a[u]<=y for u,(x,y)in enumerate(W))
