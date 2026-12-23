"""Use exact rationals to certify the only close unequal-quality comparison."""
from decimal import Decimal as D, getcontext
from fractions import Fraction as F
from hashlib import sha256
from pathlib import Path
import json,csv,sys

getcontext().prec=60
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[2]


def run():
    near,=json.loads((HERE/'boundary.json').read_text())
    table=list(csv.DictReader((HERE/'replay.tsv').read_text().splitlines(),delimiter='\t'))
    src,=[r for r in table if (r['tag'],r['name'])==(near['group'],near['name'])]
    path=ROOT/'build'/'given-routes'/'dev'/'dev-chain-braid-02.in'
    old=[r for r in csv.DictReader((HERE.parent/'crosscheck'/'holdout.tsv').read_text().splitlines(),delimiter='\t')
         if r['source']==src['endpoint_a'] and r['target']==src['endpoint_b']]
    assert old and all(r['graph']==src['graph'] for r in old)
    blob=path.read_bytes()
    n,_,budget=map(int,blob.splitlines()[0].split())
    assert sha256(blob).hexdigest()==json.loads((HERE.parent/'crosscheck'/'holdout.json').read_text())[
        'inputs']['dev-chain-braid-02']['raw']
    c,h,r=near['candidate']
    c0,h0,r0=near['anchor']
    assert max(c,c0)<=budget
    t=F(c0-c,budget)+F(r0-r,500000)
    assert 0<t<F(1,100)
    # For t>0, every term after degree 6 is positive. Beyond the first
    # omitted term all successive ratios are at most t/8.
    term=lower=F(1)
    for deg in range(1,7):
        term*=t/deg
        lower+=term
    upper=lower+(term*t/7)/(1-t/8)
    a,b=F(h,h0)*lower,F(h,h0)*upper
    assert a<=b<1 and not near['allowed']
    changes={}
    for tag in ('record','4','6','H','P','old','S','Z','bench'):
        records=[r for r in table if r['tag']==tag or (tag=='old' and r['tag'] in ('record','4','6','H','P'))
                 or (tag in ('S','Z') and r['tag'].startswith(tag))
                 or (tag=='bench' and r['tag'][0] in 'SZ')]
        control=sum(int(r['dips']) for r in records)
        cert=sum(int(r['certified']) for r in records)
        rm=sum(256-int(r['dips']) for r in records if int(r['true_dip']))
        add=sum(int(r['dips']) for r in records if not int(r['true_dip']))
        assert 256*sum(int(r['true_dip']) for r in records)-rm+add==control
        changes[tag]=dict(total=len(records),seams=sum(int(r['seams'])>0 for r in records),
                         raw=sum(int(r['true_dip']) for r in records),
                         raw_certified=sum(int(r['orig_cert'])>0 for r in records),
                         dip_num=control,cert_num=cert,removed_num=rm,created_num=add)
    return dict(exponent=str(t),ratio_lower=str(D(a.numerator)/a.denominator),
                ratio_upper=str(D(b.numerator)/b.denominator),changes=changes)


if __name__=='__main__':
    output=(json.dumps(run(),indent=2)+'\n').encode()
    path=HERE/'bounds.json'
    if sys.argv[1:]==['--record'] and not path.exists(): path.write_bytes(output)
    else: assert path.read_bytes()==output
    print(output.decode())
