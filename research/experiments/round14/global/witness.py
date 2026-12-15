from pathlib import Path
n=13
identity=list(range(1,n+1))
opt=[1,4,6,8,2,9,3,5,7,10,11,12,13]
s=[[0]*n for _ in identity]
for order,v in ((identity,50),(opt,90)):
    for i,j in zip(order,order[1:]):
        s[i-1][j-1]=v
edges=[(2,x) for x in [3,5,7]]+[(x,9) for x in [4,6,8]]
win=[(i,i) if i==1 or i>=10 else (2,9) for i in identity]
rows=[(n,1,n),*[(50,0,1,1)]*n,*s,*[[0]*n]*n,(len(edges),),*edges,*win]
Path('six.in').write_text('\n'.join(' '.join(map(str,r)) for r in rows)+'\n')
Path('six.before').write_text(' '.join(map(str,identity)))
Path('six.goal').write_text(' '.join(map(str,opt)))
