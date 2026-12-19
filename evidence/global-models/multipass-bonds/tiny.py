import random,itertools,json
from riffle import words,arrange,apply_passes
r=random.Random(124441);counts=[0]*4;strict=0
for i in range(600):
 n=r.randrange(2,10);a=r.sample(range(n),n);t=r.sample(a,n);q=r.uniform(.18,.86);p=[(x,y)for x,y in itertools.pairwise(t)if r.random()<q];w=words(a,p);ix={x:i for i,x in enumerate(a)}
 def desc(order):
  rr=[x for k in order for x in k];return sum(ix[x]>ix[y]for x,y in itertools.pairwise(rr))
 nwords=len(w);c=arrange(a,w);best=min(desc(v)for v in itertools.permutations(w));assert best==c['desc'];assert apply_passes(a,c['order'])==c['passes'] and set(p)<=set(itertools.pairwise(c['order']));counts[0]+=1;counts[1]+=__import__('math').factorial(nwords);counts[2]+=c['disconnected'];counts[3]+=c['desc']>c['internal'];strict+=c['passes']>max((arrange(a,words(a,[(x,y)]))['passes']for x,y in p),default=0)
print(json.dumps(dict(seed=124441,inputs=counts[0],exhaustive_complete_orders=counts[1],connectivity_premium=counts[2],extra_exterior_descent=counts[3],strict_joint_pass_over_any_single=strict)))
