"""Four forced chains. Any order beating the incumbent must use the reversed phase."""
from probe import root,score
import sys

def write(folder,k,flat):
    n=4*k
    o=[40000+x for x in ([0]*4 if flat else [0,3,0,1]) for _ in range(k)]
    current=list(range(n))
    wanted=[i+j for i in reversed(range(0,n,k)) for j in range(k)]
    def cost(seq):return n+sum((n-i)*o[x] for i,x in enumerate(seq))
    assert cost(current)==cost(wanted)
    m=[[0]*n for _ in range(n)]
    for i in range(1,n):m[i-1][i]=99
    for x,y in zip(wanted,wanted[1:]):m[x][y]=100
    pred=[(i,i+1) for i in range(1,n)if i%k]
    lohi=[sorted([i+1,wanted.index(i)+1]) for i in current]
    rows=[(n,1,cost(current)),*((0,size,1,1) for size in o),
           *m,*([[0]*n]*n),(len(pred),),*pred,*lohi]
    name=f'phase{k}-'+('flat' if flat else 'tilted')
    case=folder/(name+'.in')
    case.write_text('\n'.join(' '.join(map(str,row))for row in rows)+'\n')
    def output(seq,tail):
        p=folder/f'{name}.{tail}.out'
        p.write_text(' '.join(str(x+1) for x in seq)+'\n')
        return score(case,p)
    print(name,output(current,'base'),output(wanted,'best'))

if __name__=='__main__':
    folder=root/sys.argv[1]
    folder.mkdir()
    for k in [22,120]:
        for flat in (False,True):write(folder,k,flat)
