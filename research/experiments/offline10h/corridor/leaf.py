from scan import *
from fractions import Fraction as Q
a=read(out/'portfolio.csv')
b=read(out/'portfolio-cert.csv')
assert len(a)==len(b)==16720
for x,y in zip(a,b):
    x.pop('ns');y.pop('ns')
    assert x==y
pending={(x['case'],x['j'],x['mode']):x for x in a if int(x['uncertain'])}
done=collections.Counter()
proof=[]
for line in (out/'portfolio-cert.csv.leaves').read_text().splitlines():
    c,j,m,*v=line.split()
    key=c,j,m
    done[key]+=1
    c0,g0,e0,c1,g1,e1,B=map(int,v)
    d=Q(c1-c0,B)+Q(e1-e0,500000)
    t=q=Q(1)
    for h in range(1,81):
        q*=d/h;t+=q
        if h%2 and g0*t>=g1:break
    else:raise RuntimeError(line)
    proof.append(dict(case=c,j=j,mode=m,c0=c0,g0=g0,e0=e0,c1=c1,g1=g1,e1=e1,budget=B,degree=h))
assert {k:int(v['uncertain']) for k,v in pending.items()}==done
save(out/'terminal-certificates.csv',proof)
print('certified',len(proof),'remaining leaves, degree',max(x['degree'] for x in proof))
