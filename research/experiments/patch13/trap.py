"""A six-job witness: even a correct arc AND position do not rescue greedy peeling."""
import itertools as it,sys
from run import root,score

weights={
    'PD':71,'PA':70,'PC':69,'CQ':71,'FQ':70,'DQ':69,
    'CD':100,'FA':90,'AB':80,'EF':80,'BC':70,'DE':70,
    'DB':75,'BF':76,'AE':75,'EC':76,'CE':89,'BD':89,
}
def w(x,y):return weights.get(x+y,0)
def total(z):
    return sum(w(x,y) for x,y in it.pairwise('P'+z+'Q'))
def force(z,free,t,x,stable):
    f=z.index(x)
    s=list(z)
    if stable:
        a=[z[i] for i in free if i!=f]
        for i in free:s[i]=x if i==t else a.pop(0)
    else:s[t],s[f]=s[f],s[t]
    free.remove(t)
    return ''.join(s)
def check(stable,order):
    z='ABCDEF';free=list(range(6))
    z=force(z,free,2,'F',stable)
    z=force(z,free,3,'A',stable)
    seen=[z]
    for side in order:
        t=free[side]
        a,b=('P'+z+'Q')[t:t+3:2]
        def key(x):return (0 if t-1 in free else w(a,x))+(0 if t+1 in free else w(x,b))
        order=sorted((z[j] for j in free),key=key,reverse=True)
        assert len(order)==1 or key(order[0])>key(order[1])
        z=force(z,free,t,order[0],stable)
        seen.append(z)
    assert max(map(total,seen))<=534
    return seen

def run(tag):
    ways=sorted((''.join(p) for p in it.permutations('ABCDEF')),key=total,reverse=True)
    assert total(ways[0])==566 and total(ways[1])<566 and ways[0]=='CEFABD'
    assert total('ABCDEF')==540
    visited=set()
    for stable in (False,True):
        for order in it.product((0,-1),repeat=4):
            visited.update(check(stable,order))
    print('initial, optimal, second, all reached',540,566,total(ways[1]),sorted((total(z),z) for z in visited))
    folder=root/tag
    folder.mkdir()
    bank='PABCDEFQ'+'_'*92
    case=folder/'trap.in'
    with case.open('w') as f:
        print('100 1 100',file=f)
        for x in bank:print('1 0 1 1',file=f)
        for x in bank:print(*(w(x,y)for y in bank),file=f)
        for x in bank:print(*([0]*100),file=f)
        print(0,file=f)
        for i,x in enumerate(bank,1):print(*( [2,7] if x in 'ABCDEF' else [i,i]),file=f)
    for z in ['ABCDEF','CEFABD',*sorted(visited)]:
        ans=folder/(z+'.out')
        ans.write_text(' '.join(map(str,[1,*[bank.index(v)+1 for v in z],*range(8,101)]))+'\n')
        print(z,total(z),score(case,ans))
if __name__=='__main__':run(sys.argv[1])
