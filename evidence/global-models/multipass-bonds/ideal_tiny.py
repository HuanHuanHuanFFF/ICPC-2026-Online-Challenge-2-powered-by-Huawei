import random,itertools,json,collections
from ideal import codecert
r=random.Random(124491);nums=collections.Counter()
for z in range(95):
 n=r.randrange(3,8);a=list(range(n));t=r.sample(a,n);p={x:i for i,x in enumerate(t)}
 d=[(i,j)for i,j in itertools.combinations(a,2)if p[i]<p[j]and r.random()<.36];masks=[[x for x in a if mask>>x&1]for mask in range(1,2**n-1)if all((mask>>x&1)<=(mask>>y&1)for x,y in d)]
 # Enumerate the whole graph of *physically allowed stable passes*, not old-rank lower by construction.
 sets=list(map(set,masks));q=collections.deque([tuple(a)]);dist={tuple(a):0}
 while q:
  row=q.popleft()
  if row==tuple(t):break
  for s in sets:
   nxt=tuple(x for x in row if x not in s)+tuple(x for x in row if x in s)
   if nxt not in dist:dist[nxt]=dist[row]+1;q.append(nxt)
 c=codecert(a,t,d);true=dist[tuple(t)];assert c['lower']<=true<=c['actual'];nums['graphs']+=1;nums['permutations_seen']+=len(dist);nums['state_arcs_considered']+=(len(dist)-len(q)-1)*len(sets);nums['stronger_native_lower']+=c['lower']>c['uncon'];nums['sharp_lower']+=c['lower']==true;nums['upper_exact']+=c['actual']==true
print(json.dumps(dict(seed=124491,**nums)))
