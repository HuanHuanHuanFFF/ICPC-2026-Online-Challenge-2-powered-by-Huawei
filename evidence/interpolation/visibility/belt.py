"""The specified (126,124) family, including ten-decimal readings."""
from decimal import Decimal as D, localcontext
from pathlib import Path
from math import comb
from hashlib import sha256
import gzip
import json
from star import Graph, native_bytes, word

HERE=Path(__file__).resolve().parent
B=850_000_000_000


def build():
    rows=[f'500 1 {B}']
    for i in range(500):
        value=['100','100','100','82.820'][i] if i<4 else '0'
        rows.append(f'{value} {1-i%2} 1 1')
    for _ in range(2):
        for i in range(500):
            row=['0']*500
            if i<252 and i%2:
                row[i-1]='0.930'
            if i>=252 and not i%2:
                row[i+1]='0.945'
            rows.append(' '.join(row))
    rows.append('0')
    rows.extend(f'{2*i+1} {2*i+2}' for i in range(250) for _ in range(2))
    return ('\n'.join(rows)+'\n').encode()


def main():
    raw=build()
    assert native_bytes(raw,word(250,0))[0]==raw
    g=Graph.parse(raw)
    base=g.judge(word(250,0))
    assert g.Q==382820 and base.C==63250 and base.R==117180
    readings={}
    for a in range(127):
        for b in range(125):
            mask=((1<<a)-1)+(((1<<b)-1)<<126)
            f=g.judge(word(250,mask))
            d=15*(62*a-63*b)
            assert f.legal and g.Q+f.G==500000+d and f.R==117180+d and f.C==63250-a-b
            readings[a,b]=f.score
    target={(0,0),(63,62),(126,124)}
    assert {k for k,v in readings.items() if v>=base.score}==target
    assert {k for k,v in readings.items() if round(v,10)>=round(base.score,10)}==target
    assert sum(comb(126,a)*comb(124,b) for a,b in readings)==1<<250
    rest,j=max((v,k) for k,v in readings.items() if k not in target)
    scores=[rest]+[readings[k] for k in sorted(target)]
    assert min(q-p for p,q in zip(scores,scores[1:]))>D('1e-10')
    # The shortest forbidden projection for a word with both signs is a
    # monochromatic surplus in either part plus one opposite literal.
    limits={}
    for width in (63,64,65):
        live=[]
        for a,b in readings:
            if a+b in (0,250): live.append((a,b));continue
            bad=min([64]*(max(b,124-b)>62)+[65]*(max(a,126-a)>63)+[251])
            if bad>width: live.append((a,b))
        assert set(live)=={(a,b) for a,b in readings if a+b in (0,250) or width==63
                           or (b==62 and (width==64 or a==63))}
        limits[width]=min(a+b for a,b in live if a+b)
    print(scores,j,limits)
    result=dict(sha256=sha256(raw).hexdigest(),readings=len(readings),
                admitted=2+comb(126,63)*comb(124,62),radius=limits,
                strongest_other=j,scores=list(map(str,scores)))
    (HERE/'belt.json').write_bytes((json.dumps(result,indent=2)+'\n').encode())
    (HERE/'belt.in.gz').write_bytes(gzip.compress(raw,mtime=0))


if __name__=='__main__':
    with localcontext() as ctx:
        ctx.prec=60
        main()
