"""A few hard separators in a high-width partial order can block every rotation."""
from probe import root
import argparse,random

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('seed',type=int)
    p.add_argument('--n',type=int,default=380)
    a=p.parse_args()
    folder=root/a.name
    folder.mkdir()
    for i,spacing in enumerate([5,8,12,18,24,32,48,72]):
        r=random.Random(f'islands:{spacing}:{a.seed}')
        n=a.n
        seq=list(range(1,n+1));r.shuffle(seq)
        jobs=[None]*n
        intervals=[None]*n
        c=0;l0=70000;s=l0
        for j,x in enumerate(seq,1):
            v=r.randint(3500,36000)
            u=r.randint(200,9800)
            jobs[x-1]=(55,v,u,3500)
            intervals[x-1]=(j,j)if j%spacing==0 else(1,n)
            c+=s*u+v*3500
            s+=v
        rel=set()
        while len(rel)<n//6:
            u,v=sorted(r.sample(range(n),2))
            rel.add((seq[u],seq[v]))
        lines=[(n,l0,c*13//10),*jobs]
        for e in [False,True]:
            for j in range(n):
                lines.append([round(r.random()*(.45 if e else 100),3) if k!=j else 0 for k in range(n)])
        lines.extend([(len(rel),),*sorted(rel),*intervals])
        file=folder/f'isle{spacing:02}-{a.seed}.in'
        file.write_text('\n'.join(' '.join(map(str,k)) for k in lines)+'\n')
