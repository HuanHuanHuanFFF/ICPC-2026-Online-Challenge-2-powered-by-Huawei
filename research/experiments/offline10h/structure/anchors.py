"""Build synthetic alternating-anchor traps only. All generated cases have a witness."""
from common import *
NEW=WORK/'inputs'
FAMILIES=['camouflage','broadcast','tinygap','softcam','softcast','random']
def create(kind,seed=197117,m=250):
    assert m%2==0
    n=2*m
    rng=np.random.default_rng(seed)
    source=np.arange(n)
    t=source%m
    odd=source<m
    x=odd[:,None]; y=odd[None,:]
    match=(x!=y)&(t[:,None]%2==t[None,:]%2)
    if kind in ('broadcast','tinygap','softcast'):
        surplus=(source<m//2)[:,None]
        match=(~x&y)|(surplus&y)|(x&~surplus&~y)
    L=np.where(odd,1,2*t+2);H=np.where(odd,n-1,2*t+2)
    S=match.astype(np.int32)*100000
    if kind in ('softcam','softcast'):S=match.astype(np.int32)*75000+rng.integers(0,14001,(n,n))
    if kind=='tinygap':S=match.astype(np.int32)*160+70000+rng.integers(0,13,(n,n))
    if kind=='random':S=rng.integers(0,100001,(n,n))
    np.fill_diagonal(S,0)
    Q=np.full(n,1000);O=np.ones(n,dtype=np.int64);P=O.copy()
    if kind=='tinygap':
        Q[:]=100000
        O[odd]=rng.integers(0,50001,m)
        O[~odd]=rng.integers(10000,50001,m)
        P[:]=3500
    order=np.column_stack((np.arange(m),np.arange(m,2*m))).ravel()
    witness=' '.join(map(str,order+1))
    B=int((1+O[order].cumsum()-O[order])@P[order]+O.sum())
    if kind=='tinygap':B*=3
    p=NEW/f'structA{seed}-{kind}.in'
    NEW.mkdir(exist_ok=True)
    with p.open('w',encoding='ascii',newline='\n') as f:
        print(n,1,B,file=f)
        for i in range(n):print(int(Q[i])//1000,O[i],P[i],1,file=f)
        for row in S.tolist():print(' '.join(f'{v//1000}.{v%1000:03d}' for v in row),file=f)
        for _ in range(n):print(' '.join(['0']*n),file=f)
        print(0,file=f)
        for i in range(n):print(L[i],H[i],file=f)
    p.with_suffix('.witness').write_text(witness)
    z=bench.parse(p);v=bench.inspect(z,witness)
    assert v['status']=='ok'
    return dict(case=p.stem,kind=kind,seed=seed,n=n,input_sha=sha(p),B=B,score=v['score'],quality=v['quality'])
def generate():
    rows=[create(k) for k in FAMILIES]
    writecsv(HERE/'anchors.csv',rows)
    return rows
if __name__=='__main__':print(generate())
