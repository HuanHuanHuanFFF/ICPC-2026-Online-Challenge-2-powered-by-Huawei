"""Direct integer substitution for seven fixed words on six fixed public micro-graphs.
No generation, no unlisted words or inferred input parameters."""
import json
words=['1234','2134','2314','2341','3241','3421','4321']
labels=['12','13','14','23','24','34']
witnesses=[
    [(1,1),(5,8),(3,5),(1,2)],
    [(1,1),(3,4),(2,3),(1,2)],
    [(1,1),(2,3),(3,5),(4,7)],
    [(1,1),(3,4),(3,5),(1,2)],
    [(1,1),(2,3),(3,5),(1,2)],
    [(1,1),(3,4),(5,7),(1,2)],
]
target=[1,2,1,1,2,1]
d12,d13,d14,d23,d24,d34=target
assert d12*d34-d13*d24+d14*d23==-2
rows=[]
for removed,ops in enumerate(witnesses):
    fees=[]
    for w in words:
        length=1; c=0
        for t in w:
            o,p=ops[int(t)-1]
            c+=length*p+o # all q_i=1
            length+=o
        assert c<=1000
        fees.append(c)
    delta=[a-b for a,b in zip(fees,fees[1:])]
    x,y,z,a,b,c=delta
    assert x*c-y*b+z*a==0
    assert [i for i,(s,t) in enumerate(zip(target,delta)) if s!=t]==[removed]
    rows.append(dict(removed=labels[removed],public_O_p=ops,fees=fees,differences=delta))
print(json.dumps(dict(words=words,labels=labels,target=target,budget=1000,target_residual=-2,rows=rows),indent=2))
