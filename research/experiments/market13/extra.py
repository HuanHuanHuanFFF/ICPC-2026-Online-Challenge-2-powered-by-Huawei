"""Predeclared independent synthetic open instances and shift-only control."""
from transport import *
def synthetic(i):
    g=random.Random(13439814+i)
    n=[450,472,488,500][i]
    init=15223
    O=[g.randint(50,50000) for _ in range(n)]
    P=[g.randint(400,10000) for _ in range(n)]
    Q=[g.randint(20000,85000) for _ in range(n)]
    outprice=[g.randint(400,10000) for _ in range(n)]
    if i==0:O=[3*p for p in P]
    order=list(range(n))
    g.shuffle(order)
    pos=[0]*n
    for j,x in enumerate(order,1):pos[x]=j
    edges=set()
    for h in range([0,50,105,160][i]):
        a,b=g.sample(order,2)
        if pos[a]>pos[b]:a,b=b,a
        edges.add((a,b))
    acc=init;cost=0
    for x in order:
        cost+=acc*P[x]+O[x]*outprice[x]
        acc+=O[x]
    budget=cost*[146,128,106,110][i]//100
    inp=out/f'made{i}.in'
    with inp.open('w') as f:
        print(n,init,budget,file=f)
        for x in range(n):print(f'{Q[x]/1000:.3f}',O[x],P[x],outprice[x],file=f)
        for x in range(n):
            print(*[0 if x==y else g.randint(0,100) for y in range(n)],file=f)
        for x in range(n):
            print(*[0 if x==y else f'{g.random():.3f}' for y in range(n)],file=f)
        print(len(edges),file=f)
        for x,y in sorted(edges):print(x+1,y+1,file=f)
        for x in range(n):
            k=25 if i==3 else 1
            print(min(pos[x],g.randint(1,k)),max(pos[x],n-g.randint(0,k-1)),file=f)
    witness=out/f'made{i}.witness'
    witness.write_text(' '.join(str(x+1) for x in order)+'\n')
    print('witness',i,score(inp,witness),flush=True)
    return inp

def audit_gate(graphs):
    t=code()
    t=patch(t,'    bool broad=open>.85 && chainPath::chains.size()>.55*n;', '''    bool broad=open>.85 && chainPath::chains.size()>.55*n;
    cerr<<open<<" "<<chainPath::chains.size()/double(n)<<" "<<tight<<" "<<broad<<"\\\\n";
    return;'''.replace(r'\\n',r'\n'))
    t=patch(t,'    if(!tight && !pins) twin::run(end);','    if(true){} else if(!tight && !pins) twin::run(end);')
    gen('gate',t);build('gate')
    with (out/'gate.txt').open('w') as f:
        for inp in graphs:
            _,q=run('gate',inp,out/'gate.out')
            print(inp.stem,q.strip(),file=f)

def test():
    t=patch(code(),'key-=.0024f*shift;','key-=.0011f*shift;')
    gen('lowshift',t);build('lowshift')
    graphs=list(map(synthetic,range(4)))
    audit_gate(graphs+inputs('012',cases[:2])+inputs('12','corr risk cluster dense sparse mix tight'.split()))
    duel('full_extra',['v11','lowshift','transport'],'',2,extra=graphs)
if __name__=='__main__':test()
