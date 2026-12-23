"""Independent readback of every frozen .in.gz and its task words."""
from collections import Counter
from decimal import Decimal,localcontext
from fractions import Fraction
from hashlib import sha256
from pathlib import Path
from tempfile import TemporaryDirectory
import csv
import gzip
import json
import sys

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[1]/'structural-discovery'/'scripts'))
from judge import Instance


def read_json(stem):
    return json.loads((HERE/(stem+'.json')).read_text(encoding='ascii'))


def actual(reader,line):
    value=reader.judge(line)
    assert value['valid']
    H=value['quality_milli']
    c=value['cost']
    r=value['risk_milli']
    P=Decimal(100)*H/(reader.Q+49900000)*(-Decimal(c)/reader.B-Decimal(r)/500000).exp()
    assert abs(float(P)-value['score'])<1e-12
    return (H,c,r,P)


def check():
    plans=read_json('pencils')
    menu=read_json('menu')
    receipts={r['risk_milli']:r for r in csv.DictReader(
        (HERE/'risk-results.tsv').read_text(encoding='ascii').splitlines(),delimiter='\t')}
    lines=Counter()
    with TemporaryDirectory(dir=HERE) as tmp:
        for fp in sorted(HERE.rglob('*.in.gz')):
            data=gzip.decompress(fp.read_bytes())
            name=fp.name[:-6]
            local=Path(tmp)/(name+'.in')
            local.write_bytes(data)
            reader=Instance(local)
            assert reader.n==500 and not reader.edges
            if name=='menu':
                assert sha256(data).hexdigest()==menu['input_sha']
                words=dict(s.split('\t') for s in (HERE/'menu-words.tsv').read_text(encoding='ascii').splitlines())
                bills={k:actual(reader,w) for k,w in words.items()}
                for k,cert in menu['certificates'].items():
                    weights={key:Fraction(v) for key,v in cert['weights'].items()}
                    for j in (0,1,2):
                        residual=bills[k][j]-sum(w*bills[t][j] for t,w in weights.items())
                        assert residual==(Fraction(cert['cost_slack']) if j==1 else 0)
                    D=bills[k][-1]-max(bills[x][-1] for x in ('L','E','V','W'))
                    assert Decimal(cert['loss'][0])<=D<=Decimal(cert['loss'][1])
            else:
                words=(fp.parent/(name+'.txt')).read_text(encoding='ascii').splitlines()
                items=[actual(reader,w) for w in words]
                D=items[-1][-1]-max(s[-1] for s in items[:-1])
                if name.startswith('risk-'):
                    receipt=receipts[name[5:]]
                    assert sha256(data).hexdigest()==receipt['input_sha256']
                    assert Decimal(receipt['loss_low'])<=D<=Decimal(receipt['loss_high'])
                else:
                    cert=plans[name]
                    assert sha256(data).hexdigest()==cert['input_sha']
                    assert Decimal(cert['comparison_gap'][0])<=D<=Decimal(cert['comparison_gap'][1])
                    for row in cert['directions']:
                        weight=Fraction(row['w'])
                        vector=[items[-1][i]-(1-weight)*items[0][i]-weight*items[row['second']][i]
                                for i in (0,1,2)]
                        assert vector==[0,Fraction(row['dc'])*reader.B,Fraction(row['de'])*500000]
            lines['files']+=1
            lines['words']+=len(words)
    assert lines['files']==12 and lines['words']==43
    return lines


if __name__=='__main__':
    with localcontext() as ctx:
        ctx.prec=75
        print(check())
