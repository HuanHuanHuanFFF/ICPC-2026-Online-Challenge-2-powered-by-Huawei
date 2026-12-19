"""Raw-only budget and bit-versus-scalar boundary, no clock basis or native-data generator."""
import gzip,hashlib,json
from pathlib import Path
from collections import Counter
s=json.loads(Path('one-bit-book.json').read_text())['native_500'];raw=gzip.decompress(Path('joint-one-bit-native-500.in.gz').read_bytes());assert hashlib.sha256(raw).hexdigest()==s['uncompressed_input_sha256'];it=iter(raw.decode().splitlines());n,L,B=map(int,next(it).split());V=[tuple(map(int,next(it).split()))for u in range(n)]
for u in range(2*n):assert set(next(it).split())=={'0'}
m=int(next(it));E=[tuple(int(z)-1 for z in next(it).split())for _ in range(m)];W=[list(map(int,next(it).split()))for _ in range(n)];assert next(it,None)is None and all(z==[1,n]for z in W)
k=n-2;H=list(range(k));assert E==list(zip(H,H[1:]));a,b=k,k+1
def fee(pi):
 l=L;c=0
 for x in pi:_,o,p,q=V[x];c+=l*p+q*o;l+=o
 return c
ref=fee(H+[a,b]);assert ref==fee(H+[b,a]);base=[ref,ref]
def diff(u,v):return V[u][1]*V[v][2]-V[v][1]*V[u][2]
assert diff(a,b)==0
def suffix(x):
 v=[0]*(k+1)
 for i in reversed(range(k)):v[i]=v[i+1]+diff(x,i)
 return v
ca,cb=suffix(a),suffix(b);count=Counter()
for i in range(k+1):
 for j in range(i,k+1):
  lhs=ref+ca[i]+cb[j];rhs=ref+ca[j]+cb[i];count[int(lhs<=B)+int(rhs<=B)]+=1
for i in H:
 wa=H[:i]+[a,i,b]+H[i+1:];wb=H[:i]+[b,i,a]+H[i+1:];p,q=fee(wa),fee(wb)
 assert (p,q)==(ref+ca[i]+cb[i+1],ref+ca[i+1]+cb[i])and p!=q and max(p,q)<=B
assert [count[i]for i in (0,1,2)]==[s['neither_order_affordable_observed_clock_vectors'],s['exactly_one_affordable_observed_clock_vectors'],s['both_orders_affordable_observed_clock_vectors']]
print(json.dumps({'literal_native_double_witnesses':2*k+2,'all_hidden_seat_pairs':sum(count.values()),'zero_one_two_affordable':{str(i):count[i]for i in range(3)},'full_fees':dict(B=B,baseline=ref)},indent=1))
