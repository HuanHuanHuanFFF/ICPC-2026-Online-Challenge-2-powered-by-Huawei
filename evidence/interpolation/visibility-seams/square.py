"""Two disjoint seams at four switches. Audit all 16 legal words."""
from verify import BASE,BUDGET,Instance,sha256,TemporaryDirectory,Path,itertools,gzip,variable_pairs,word,exponential,K,F,show
import json


def build():
    # Physical pair labels and two contacts between slots 2-3 and 6-7.
    stamps={}
    for j,(x,y) in enumerate(variable_pairs(4,False)):
        if j<2:stamps[y,x]=30025,300
        else:stamps[x,y]=29975,300
    for bits in itertools.product((0,1),repeat=4):
        w=word(4,False,bits,0)
        a=(90000,900) if bits[0]==bits[1] else (25,0)
        b=(0,0) if bits[2]==bits[3] else (90025,900)
        assert stamps.setdefault((w[1],w[2]),a)==a
        assert stamps.setdefault((w[5],w[6]),b)==b
    def token(n):
        return f'{n//1000}.{n%1000:03d}' if n else '0'
    Q=50000000-90000-2*29975
    lines=[f'500 1 {BUDGET}']
    lines.extend(token(Q//500+(i<Q%500))+' 0 1 1' for i in range(500))
    for col in range(2):
        for i in range(1,501):
            lines.append(' '.join(token(stamps.get((i,j),(0,0))[col]) for j in range(1,501)))
    lines.append('0')
    lines.extend(f'{i|1} {(i|1)+1}' if i<8 else f'{i+1} {i+1}' for i in range(500))
    return ('\n'.join(lines)+'\n').encode('ascii')


def check():
    raw=build()
    path=BASE/'square.in.gz'
    if not path.exists():
        path.write_bytes(gzip.compress(raw,mtime=0))
    assert gzip.decompress(path.read_bytes())==raw
    with TemporaryDirectory() as tmp:
        z=Path(tmp)/'sample.in'
        z.write_bytes(raw)
        g=Instance(z)
    assert g.windows[:8]==[(1,2),(1,2),(3,4),(3,4),(5,6),(5,6),(7,8),(7,8)]
    assert all(g.windows[i]==(i+1,i+1) for i in range(8,500))
    assert g.n==500 and not g.edges and g.Q==49850050
    assert all(0<=s<=100000 and 0<=r<=1000 for s,r in zip(g.S,g.R))
    obs={}
    for bits in itertools.product((0,1),repeat=4):
        p=word(4,False,bits,0)
        r=g.judge(' '.join(map(str,p)).encode())
        assert r['valid'] and r['cost']==500 and r['budget']==BUDGET
        i,j=sum(bits[:2]),sum(bits[2:])
        X=50000000+[0,-59950,60050][i]+[0,60050,-59950][j]
        R=1500+[0,-600,600][i]+[0,600,-600][j]
        assert r['quality_milli']==X and r['risk_milli']==R
        lo,hi=show(*(F(100*X*v,K*(g.Q+49900000)) for v in exponential(R)),20)
        mask=''.join(map(str,bits))
        if sum(bits)==3:
            assert F(hi)<F(obs['0000'][0])-F('1e-10')
        elif sum(bits):
            assert F(lo)>F(obs['0000'][1])+F('1e-10')
        obs[mask]=[lo,hi]
    return {'sha256':sha256(raw).hexdigest(),'all_words':obs}


if __name__=='__main__':
    print(json.dumps(check(),indent=2))
