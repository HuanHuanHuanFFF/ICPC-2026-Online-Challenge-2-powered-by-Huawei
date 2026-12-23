"""Independent closed fee accounting with alternating price lanes and genuine date capacities."""
import json,random
from paths import BUILD
from bench import sha
from judge import Instance
n=500;k=30;length=4;m=n-k*length;ratio=2;pW=length;delta=8
R=random.Random(9964321);labels=list(range(1,n+1));R.shuffle(labels)
W=[labels[j*length:(j+1)*length]for j in range(k)];outs=labels[k*length:]
P={x:1+R.randrange(5)for x in outs};O={x:ratio*P[x]for x in outs}
a=[];low=[];high=[]
for j,Q in enumerate(W):
 a+=Q
 for x in Q:P[x]=1;O[x]=4 if j%2==0 else 0
 # On odd-numbered gaps in 0-based coordinates, all exterior jobs pay extra delta*p.
 low.append(8+11*j);high.append(15+11*j)
bounds=[(low[j],high[j])for j in range(k)]
f=[high[j]if j%2==0 else low[j]for j in range(k)]
fmid=[(l+r)//2 for l,r in bounds]
H=lambda f:sum(f[j]-f[j-1]for j in range(1,k,2))
assert sorted(f)==f and H(f)<H(fmid) and f[-1]<m
S=sorted(outs,key=lambda x:(P[x],x))
left=S[:H(f)];right=S[H(f):]
word=[]
for j in range(k+1):
 l=f[j-1]if j else 0;r=f[j]if j<k else m;count=r-l
 pool=left if j%2 else right
 word.extend(pool[:count]);del pool[:count]
 if j<k:word.extend(W[j])
assert not left and not right and set(word)==set(labels)
L0=200000;c=0;z=L0
for x in word:c+=z*P[x]+O[x];z+=O[x]
B=c
Q=BUILD/'inputs'/'prefix-word-gap-500'
win={}
for j,G in enumerate(W):
 for i,x in enumerate(G):
  win[x]=(j*length+i+1+low[j],j*length+i+1+high[j])
arcs=list(zip(a,a[1:]));good={edge for w in W for edge in zip(w,w[1:])}
def row(xs):return ' '.join(map(str,xs))+'\n'
with Q.with_suffix('.in').open('w')as out:
 out.write(row((n,L0,B)))
 for x in range(1,n+1):out.write(row((1,O[x],P[x],1)))
 for x in range(1,n+1):out.write(row(100 if (x,y)in good else 0 for y in range(1,n+1)))
 for x in range(n):out.write(row([0]*n))
 out.write(row([len(arcs)]))
 for a,b in arcs:out.write(row((a,b)))
 for x in range(1,n+1):out.write(row(win.get(x,(1,n))))
J=Instance(Q.with_suffix('.in'));v=J.judge(row(word).encode());assert v['valid']and v['cost']==B
data=dict(n=n,n_words=k,word_length=length,true_budget=B,negotiated_gap_start_quota=f,high_gap_count=H(f),
 mid_fixed_quotas=fmid,infeasible_cheapest_mid=B+delta*(sum(sorted(P[x]for x in outs)[:H(fmid)])-sum(sorted(P[x]for x in outs)[:H(f)])),
 pure_relax_no_quota_min=B-delta*sum(sorted(P[x]for x in outs)[:H(f)]),
 intrinsic_original_adjacencies=len(good),full_score=v,inputSHA=sha(Q.with_suffix('.in')))
Q.with_suffix('.json').write_text(json.dumps(data,indent=2)+'\n');print(data)
