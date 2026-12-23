"""Private generated specimen: real hard B forces exterior order not determined by phase roles."""
import json,random
from paths import BUILD
from bench import sha
from judge import Instance
n=500;k=40;length=3;m=n-k*length;r=random.Random(81186803)
ids=list(range(1,n+1));r.shuffle(ids)
W=[ids[j*length:(j+1)*length] for j in range(k)];ext=ids[k*length:]
P={};O={};X=[];A=[];D=set();S=set();bounds={};consumed=0
for j in range(k+1):
 c=m//(k+1)+(j<m%(k+1));T=ext[consumed:consumed+c];consumed+=c
 # Various fees in every real exterior gap; arbitrary IDs scramble EDF.
 R=20+8*j
 for u,x in enumerate(T):
  t=R+u%6
  if u+2>=c and j<k:t=R+7 # same ratio as following hard word
  P[x]=1+r.randrange(4);O[x]=t*P[x]
 T=sorted(T,key=lambda a:(O[a]//P[a],a))
 X.extend(T);A.extend(T)
 if j<k:
  block=W[j];start=len(X)+1
  for i,x in enumerate(block):
   P[x]=1+r.randrange(4);O[x]=(R+7)*P[x];bounds[x]=(max(1,start+i-4),min(n,start+i+4))
  X.extend(block)
  a,b=block[:2];extra=A.pop();A.extend([a,extra]+block[1:])
  D.update(zip(block,block[1:]));S.update(zip(block,block[1:]))
  if j:D.add((W[j-1][-1],block[0]))
assert consumed==m and len(X)==len(A)==n and len(S)==k*(length-1)
assert all(O[a]*P[b]<=O[b]*P[a]for a,b in zip(X,X[1:]))
assert all(O[a]*P[b]<=O[b]*P[a]for a,b in zip(A,A[1:]))
L0=1
def fee(W):
 c=0;L=L0
 for x in W:c+=L*P[x]+O[x];L+=O[x]
 return c
B=fee(X);assert B==fee(A)
F=BUILD/'inputs'/'word-gap-fee-recruit-500';F.parent.mkdir(exist_ok=True,parents=True)
def line(T):return ' '.join(map(str,T))+'\n'
with F.with_suffix('.in').open('w')as f:
 f.write(line((n,L0,B)))
 for x in range(1,n+1):f.write(line((1,O[x],P[x],1)))
 for x in range(1,n+1):f.write(line(100 if(x,y)in S else 0 for y in range(1,n+1)))
 for x in range(n):f.write(line([0]*n))
 f.write(line([len(D)]))
 for a,b in sorted(D):f.write(line((a,b)))
 for x in range(1,n+1):f.write(line(bounds.get(x,(1,n))))
J=Instance(F.with_suffix('.in'));v=J.judge(line(X).encode());old=J.judge(line(A).encode())
assert v['valid'] and old['valid'] and v['cost']==old['cost']==B and v['score']>old['score']
F.with_suffix('.prior').write_text(line(A))
F.with_suffix('.json').write_text(json.dumps(dict(n=n,words=k,exterior=m,true_budget=B,
 original_seed_score=old,target_fixture_ceiling=v,disclosed_target_given_to_binary=False,inputSHA=sha(F.with_suffix('.in')),
 independently_proven_global=True),indent=2)+'\n')
print(v,old)
