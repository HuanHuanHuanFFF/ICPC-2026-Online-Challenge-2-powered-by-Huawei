"""Synthetic developer panel, no contest inputs. Kind names do not reach solvers."""
from common import *
NEW=WORK/'inputs'
KINDS=['ring','transfer','holes','gainring','hybrid','twin','balanced','plain']
def make(kind,seed):
    p=NEW/(f'struct{seed}-{kind}.in')
    NEW.mkdir(exist_ok=True)
    n=431
    # Same random base for the variants. Edge generation is independent of algorithm output.
    rng=np.random.default_rng(seed)
    O=rng.integers(0,50001,n)
    P=rng.integers(1,10001,n)
    Q=rng.integers(40000,95001,n)
    R=rng.integers(1,10001,n)
    initial=int(rng.integers(1,200001))
    order=rng.permutation(n)
    t=np.argsort(order)
    base=rng.random((n,n));risk=rng.random((n,n))
    k=2 if kind=='twin' else 9
    head=rng.integers(k,size=n)
    tail=(head+2)%k
    if kind in ('transfer','holes','hybrid'):
        tail=rng.integers(k,size=n)
    if kind=='balanced':tail=rng.permutation(head)
    if kind=='twin':head=(head&(rng.random(n)<.76)).astype(int);tail=1-head
    same=tail[:,None]==head[None,:]
    hole=rng.random((n,n));other=rng.random((n,n))
    if kind=='holes':same=(same&(hole>.08))|(other<.003)
    a,b=.65,.52
    if kind=='hybrid':a,b=.36,.27
    if kind=='gainring':a,b=.75,.04
    if kind=='plain':a=b=0
    S=np.rint((base*(1-a)+same*a)*100000).astype(np.int32)
    G=np.rint((risk*(1-b)+(~same)*b)*1000).astype(np.int32)
    np.fill_diagonal(S,0);np.fill_diagonal(G,0)
    arcs=set()
    for _ in range(560):
        i=int(rng.integers(n-1));j=int(rng.integers(i+1,n))
        arcs.add((order[i],order[j]))
    need=rng.random(n)<.57
    L=np.where(need,np.maximum(0,t-rng.integers(0,170,n)),0)
    H=np.where(need,np.minimum(n-1,t+rng.integers(0,190,n)),n-1)
    B=int((initial+O[order].cumsum()-O[order])@P[order]+O@R)
    witness=' '.join(map(str,order+1))
    def mat(arr):
        return '\n'.join(' '.join(f'{v//1000}.{v%1000:03d}' for v in row) for row in arr.tolist())
    with p.open('w',encoding='ascii',newline='\n') as f:
        print(n,initial,B,file=f)
        for i in range(n):print(f'{Q[i]//1000}.{Q[i]%1000:03d}',O[i],P[i],R[i],file=f)
        print(mat(S),mat(G),len(arcs),sep='\n',file=f)
        for i,j in sorted(arcs):print(i+1,j+1,file=f)
        for i in range(n):print(L[i]+1,H[i]+1,file=f)
    assert bench.inspect(bench.parse(p),witness)['status']=='ok'
    p.with_suffix('.witness').write_text(witness)
    return dict(case=p.stem,kind=kind,seed=seed,c=int((np.bincount(tail,minlength=k)-np.bincount(head,minlength=k)).clip(0).sum()),n=n,B=B,input_sha=sha(p))
def generate(label,seeds):
    rows=[make(kind,s) for s in seeds for kind in KINDS]
    writecsv(HERE/(label+'.csv'),rows)
    print(len(rows),'inputs, user CPU',time.process_time())
if __name__=='__main__':
    if len(sys.argv)>1 and sys.argv[1]=='fresh':
        F=['ring','transfer','twin','holes','gainring','balanced']
        samples=[make(k,52261217+617771*j+1133*i) for j in range(3) for i,k in enumerate(F)]
        assert len(set(x['seed'] for x in samples))==18
        writecsv(HERE/'fresh.csv',samples)
        print(len(samples),'new inputs, user CPU',time.process_time())
    else:
        generate('synth',[3141721,6119009])
