"""Fixed menu counterexamples, including the two outer half-lines."""
from hashlib import sha256
from pathlib import Path
import gzip
import json

from risk_menus import Graph,native_bytes,material,fmt
from enclosure import F,score,interval,difference

HERE=Path(__file__).resolve().parent


def split_menu(extra=None):
    B=3402010110014
    A=tuple(range(487,501))
    def chain(step,start):
        return tuple(1+(step*i+start)%486 for i in range(486))
    L,E,V,M=[chain(*a) for a in [(1,0),(5,1),(7,2),(11,3)]]
    if extra is None:
        vpos,mpos=100,323
        prices=((8312702,0),(49900000,396120),(49900000,499000),(23860249,157707))
    else:
        assert 0<=extra<=100000
        vpos,mpos=390,352
        prices=((15096920,0),(49900000,97767),(49900000,499000),(33502000+extra,137329))
    words=(L+A,A[::-1]+E,V[:vpos]+A[::-1]+V[vpos:],M[:mpos]+A+M[mpos:])
    path=[tuple(zip(w,w[1:])) for w in words]
    s={e:100000 for e in set(path[1])|set(path[2])}
    r={e:1000 for e in path[2]}
    if extra is not None:
        singled=path[3][0]
        assert all(singled not in arcs for arcs in path[:3])
        s[singled]=extra
    for index,values in enumerate(prices):
        for mat,cap,goal in [(s,100000,values[0]),(r,1000,values[1])]:
            left=goal-sum(mat.get(e,0) for e in path[index])
            assert left>=0
            for e in path[index]:
                if not left:
                    break
                if max(e)<=486:
                    if extra is not None and mat is s and e==singled:
                        continue
                    assert e not in mat
                    mat[e]=min(cap,left)
                    left-=mat[e]
            assert left==0
    lines=[f'500 1 {B}']+['0 0 10000 1']*486+['0 50000 1 1']*14
    for mat in (s,r):
        cells=[['0']*500 for i in range(500)]
        for (x,y),amount in mat.items():
            cells[x-1][y-1]=fmt(amount)
        lines+=[' '.join(c) for c in cells]
    lines+=['0']+['1 500']*500
    data=('\n'.join(lines)+'\n').encode('ascii')
    expected=[pair+(B-7000000000*j,) for pair,j in zip(prices,(486,0,vpos,mpos))]
    return data,words,expected


def examples():
    # (risk, upper quality normalizer, L numerator, M numerator, fee tuple).
    rows=[
        ('high',171467,57550469,7804225,24898092,(2343,92,29,22,15,1,463),F(1,2),'>='),
        ('low',171467,57549326,7804070,24897594,(2343,84,15,86,10,1,484),F(3,2),'<='),
        ('one_high',150000,50572108,6857913,21879039,(2636,154,15,52,8,1,465),F(1),'>='),
        ('one_low',200000,50572108,6857913,21879039,(1954,89,15,43,6,1,451),F(1),'<='),
        ('grid_high',171467,57687129,7822757,24957216,(2343,90,17,9,3,1,467),F(2,3),'>='),
        ('grid_low',171467,57687129,7822757,24957212,(2343,88,7,4,2,1,472),F(3,2),'<=')]
    for tag,r,U,L,M,spec,w,side in rows:
        item=material((r,U,U-L,*spec),M-(U-49900000))
        yield tag,item,[(1,w,side)]
    yield 'split',split_menu(),[(1,F(1,2),'<='),(2,F(3,2),'>=')]
    for v in (0,100000):
        yield f'wide_{v}',split_menu(v),[(1,F(2,3),'<='),(2,F(3,2),'>=')]


def verify(tag,case,regions):
    data,words,expected=case
    assert native_bytes(data,words[1])==(data,(0,0))
    g=Graph.parse(data)
    scores=[]
    for w,row in zip(words,expected,strict=True):
        bill=g.judge(w)
        assert bill.legal and (bill.G,bill.R,bill.C)==row
        bounds=score(g.Q+bill.G,g.Q+49900000,bill.C,g.B,bill.R)
        assert bounds[0]<=F(bill.score)<=bounds[1]
        scores.append(bounds)
    loss=difference(scores[-1],(max(x[0] for x in scores[:-1]),max(x[1] for x in scores[:-1])))
    assert loss[0]>F('8.213927')
    base,peak=expected[0],expected[-1]
    proof=[]
    for index,cut,side in regions:
        high=expected[index]
        t=F(peak[0]-base[0],high[0]-base[0])
        assert 0<t<1
        delta=[F(peak[j])-(1-t)*base[j]-t*high[j] for j in (2,1)]
        dc,de=delta[0]/g.B,delta[1]/500000
        assert (dc>=0 if side=='>=' else de>=0)
        assert cut*dc+de>0
        proof.append(dict(second=index,w=str(t),where=side+str(cut),
                          dc=str(dc),de=str(de),margin=str(cut*dc+de)))
    offset=F(peak[2],g.B)-F(peak[1],499000)
    if tag=='high':
        assert offset>F('.000001997')
    elif tag=='low':
        assert offset<F('.000001860')
    elif tag in ('grid_low','grid_high'):
        assert g.Q==7787129 and peak[1]==171467
        assert peak[0]==(17170083 if tag=='grid_low' else 17170087)
    else:
        assert not (171418<=peak[1]<=171515)
    path=HERE/'pencil-inputs'
    raw_words=''.join(' '.join(map(str,w))+'\n' for w in words).encode('ascii')
    assert gzip.decompress((path/(tag+'.in.gz')).read_bytes())==data
    assert (path/(tag+'.txt')).read_bytes()==raw_words
    return dict(input_sha=sha256(data).hexdigest(),words_sha=sha256(raw_words).hexdigest(),
                Q_milli=g.Q,B=g.B,gain_risk_cost=expected,scores=[interval(s) for s in scores],
                comparison_gap=interval(loss),offset=interval((offset,offset)),directions=proof)


if __name__=='__main__':
    rows={tag:verify(tag,meta,region) for tag,meta,region in examples()}
    first=split_menu(0)[0].split()
    last=split_menu(100000)[0].split()
    assert [(i,u,v) for i,(u,v) in enumerate(zip(first,last)) if u!=v]==[(3+500*4+3*500+14,b'0',b'100')]
    for k,v in rows.items():
        print(k,v['comparison_gap'],v['offset'])
    assert (HERE/'pencils.json').read_bytes()==(json.dumps(rows,indent=2)+'\n').encode('ascii')
