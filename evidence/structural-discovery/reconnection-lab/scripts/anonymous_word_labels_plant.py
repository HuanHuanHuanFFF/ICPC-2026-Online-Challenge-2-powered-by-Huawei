"""Only original graph rows and physical dates; no prior or target input."""
import json,random
from paths import BUILD
from bench import sha
from judge import Instance
n=500;k=150;d=2;L0=200000;S=100;link=99
p=list(range(1,n+1));r=random.Random(16438992);r.shuffle(p)
W=[p[d*j:d*j+d]for j in range(k)];rest=p[d*k:]
starts=[2+3*j for j in range(k)]
holes=sorted(set(range(1,n+1))-{t+j for t in starts for j in range(d)})
outer={i:x for i,x in zip(holes,rest)};fixed={x:t for t,x in outer.items()}
# Only positive original arc rewards encode preferences. The manufactured checker
# order and the word IDs are never given separately to the candidate executable.
label=list(range(k));r.shuffle(label)
internal=set(tuple(w)for w in W)
G={w:S for w in internal}
path=[0]*n
for t,x in outer.items():path[t-1]=x
for j,w in enumerate(label):
 t=starts[j];a,b=W[w];path[t-1:t+1]=[a,b]
 G[outer[t-1],a]=G[b,outer[t+2]]=link
assert len(set(path))==n
c=0;q=L0
for x in path:
 o=3 if x in fixed else 0;c+=q+o;q+=o
B=c
f=BUILD/'inputs'/'anonymous-word-labels-500.in'
def line(q):return ' '.join(map(str,q))+'\n'
with f.open('w')as out:
 out.write(line((n,L0,B)))
 for x in range(1,n+1):out.write(line((1,3 if x in fixed else 0,1,1)))
 for x in range(1,n+1):out.write(line(G.get((x,y),0)for y in range(1,n+1)))
 for x in range(n):out.write(line([0]*n))
 out.write(line([len(internal)]))
 for a,b in sorted(internal):out.write(line((a,b)))
 for x in range(1,n+1):out.write(line((fixed[x],fixed[x])if x in fixed else(1,n)))
v=Instance(f).judge(line(path).encode());assert v['valid']and v['cost']==B
f.with_suffix('.json').write_text(json.dumps(dict(n=n,words=k,all_labels_permitted='150!',anonymous_selected_starts=len(starts),
 exact_C=B,original_graph_only=True,positive_arcs=len(G),degree_sum=sum(G.values()),score=v,shaInput=sha(f)),indent=2)+'\n')
print(v)
