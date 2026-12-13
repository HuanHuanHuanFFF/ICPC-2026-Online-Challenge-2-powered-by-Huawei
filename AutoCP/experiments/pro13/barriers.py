"""Synthetic internal Hall blocks, with no fixed task. No solver output in generation."""
import random,sys
from apply import BUILD

def generate(d,seed,kind,width):
    n=420
    r=random.Random(seed)
    ids=list(range(n));r.shuffle(ids)
    pos=[0]*n
    for j,x in enumerate(ids):pos[x]=j+1
    l=(n-width)//2+1
    q=[(r.randint(1,100),r.randint(0,50000),r.randint(1,10000),r.randint(1,10000)) for _ in ids]
    C=0;z=12000
    for x in ids:
        _,o,p,m=q[x];C+=z*p+o*m;z+=o
    rows=[(n,12000,C*13//10),*q]
    types=[r.randrange(14) for _ in ids]
    for i in range(n):
        row=[]
        for j in range(n):
            a=r.randrange(101)
            if kind==1:a=a*7//10+30*(types[j]==types[i])
            if kind==2:a=a*6//10+40*(abs(pos[i]-pos[j])<=35)
            row.append(a if i!=j else 0)
        rows.append(row)
    for i in range(n):
        rows.append([r.randrange(481)/1000 if i!=j else 0 for j in range(n)])
    edges=set()
    while len(edges)<[0,85,640][kind]:
        a,b=sorted(r.sample(range(n),2))
        edges.add((ids[a]+1,ids[b]+1))
    rows.extend([(len(edges),),*sorted(edges)])
    rows.extend((l,l+width-1) if l<=pos[i]<l+width else (1,n) for i in range(n))
    (d/f'k{kind}-w{width}-{seed}.in').write_text(''.join(' '.join(map(str,row))+'\n' for row in rows))
if __name__=='__main__':
    d=BUILD/sys.argv[1];d.mkdir()
    for i in range(3):
        for w in (22,120):generate(d,int(sys.argv[2])+i*500+w,i,w)
