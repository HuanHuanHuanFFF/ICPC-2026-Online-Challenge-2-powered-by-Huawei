"""Full-permutation checks on random endpoint instances and M T34."""
from trial import *
from verify import cf
PATH=BIN/'endface.exe'
def solve(raw):
    p=subprocess.run([str(PATH)],input=raw,capture_output=True,timeout=7,creationflags=PRIO)
    assert p.returncode==0,(p.returncode,p.stderr[:180])
    return list(map(int,p.stdout.split())),list(map(float,p.stderr.split()))
def sample(g,n):
    base=g.sample(range(n),n);other=g.sample(range(n),n)
    pos=np.argsort(base);alt=np.argsort(other)
    K=g.randrange(1,7);P=g.randrange(1,14)
    bounds=[tuple(sorted((int(a)+1,int(b)+1)))for a,b in zip(pos,alt)]
    O=[K*(2*n-l-r)+3 for l,r in bounds];v=[g.randrange(1,25)for i in range(n)]
    C=sum(o*w+P for o,w in zip(O,v))
    B=C+sum((n-k-1)*P*O[x]for k,x in enumerate(base))
    edges=[(i,j)for i,j in itertools.combinations(base,2)if g.random()<.12]
    S=[[g.randrange(0,101) if i!=j else 0 for i in range(n)]for j in range(n)]
    rows=[f'{n} 1 {B}']+[f'0 {O[i]} {P} {v[i]}'for i in range(n)]
    rows+=[' '.join(map(str,row))for row in S]+[' '.join(['0']*n)]*n+[str(len(edges))]+[f'{i+1} {j+1}'for i,j in edges]+[f'{a} {b}'for a,b in bounds]
    order,log=solve(('\n'.join(rows)+'\n').encode())
    count=0;best=-1;witness=False
    for q in itertools.permutations(range(n)):
        if any(not(bounds[x][0]<=k<=bounds[x][1])for k,x in enumerate(q,1)):continue
        if any(q.index(x)>=q.index(y) for x,y in edges):continue
        real=C+sum((n-k-1)*P*O[x]for k,x in enumerate(q))
        assert real-B==K*P*sum((k-bounds[x][0])*(bounds[x][1]-k)for k,x in enumerate(q,1))
        if real>B:continue
        val=sum(S[i][j]for i,j in zip(q,q[1:]))
        best=max(best,val);count+=1
        if [x+1 for x in q]==order:witness=1000*val==log[3]
    assert witness and count==log[1] and best*1000==log[3]
    return count
def main(save):
    inp=casefile('M34wheel')
    sol,log=solve(inp.read_bytes())
    q=bench.inspect(bench.parse(inp),' '.join(map(str,sol)))
    assert q['status']=='ok' and log[0]==24 and log[1]==5716 and q['cost']==81576832
    assert abs(q['score']-(50+700/499)/math.e)<1e-10
    if (WORK/'score.exe').exists():
        official=cf(inp,sol,WORK/'score.exe')
        assert official['valid']=='yes' and abs(float(official['points'])-q['score'])<1.e-8
    elif save:raise RuntimeError('need archived scorer before saving receipt')
    print('M34',log,q['score'],q['cost'],flush=True)
    g=random.Random(6449678);tested=perms=legal=0
    for n in range(3,9):
        for j in range(25):
            legal+=sample(g,n);tested+=1;perms+=math.factorial(n)
    print('verified',tested,perms,legal,flush=True)
    if save:
        receipt=dict(order=sol,cycles=int(log[0]),leaves=int(log[1]),nodes=int(log[2]),
             seconds=log[4],input_sha=sha(inp),source_sha=sha(HERE/'endface.cpp'),official=official,score=q['score'],cost=q['cost'],
             checked=tested,perms=perms,legal=legal)
        (HERE/'findings/stars/endface.json').write_bytes((json.dumps(receipt,sort_keys=True,separators=(',',':'))+'\n').encode('ascii'))
if __name__=='__main__':main('--save' in sys.argv)
