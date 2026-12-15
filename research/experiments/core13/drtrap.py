"""Two families with known orientations for fixed-root chain diagnostics."""
from probe import root
import sys

def make(name,n,edges):
    data=[(n,1,10**9),*[(50,1,1,1)]*n]
    for i in range(1,n+1):data.append([edges.get((i,j),0)for j in range(1,n+1)])
    data.extend([[0]*n]*n+[(0,)]+[(1,n)]*n)
    (folder/f'{name}.in').write_text('\n'.join(' '.join(map(str,r))for r in data)+'\n')
    (folder/f'{name}.base.out').write_text(' '.join(str(i+1)for i in range(n))+'\n')

if __name__=='__main__':
    folder=root/sys.argv[1];folder.mkdir()
    for k in [11,23,49,101]:
        # There are k segments. Number 0 is represented by k+1, dummy, 1.
        arcs={(i,i+1):99 for i in range(1,k+1)}
        for i in range(1,k+1):
            arcs[i,i+2 if i<k else 2]=100
        make('ring'+str(k),k+1,arcs)
    for width in [16,64,256]:
        n=width+6
        arcs={(i,i+1):90 for i in range(1,n)}
        for i in range(2,width+1):arcs[i,i+1]=100
        for i in range(3,width+3):arcs[1,i]=4
        for i,j in [(1,n-2),(n-1,n-4),(n-3,2),(n-5,n)]:arcs[i,j]=100
        make('bridge'+str(width),n,arcs)
