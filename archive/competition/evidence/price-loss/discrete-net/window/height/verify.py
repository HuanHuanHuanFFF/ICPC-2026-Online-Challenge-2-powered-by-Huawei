"""Reproduce the finite projections and compare them with the frozen files."""
from pathlib import Path
from hashlib import sha256
import json

import triangle
import margin
import physical


HERE=Path(__file__).resolve().parent


def compute():
    direct=triangle.minima()
    cuts,first,more=triangle.separate()
    data,records,summary=margin.record()
    external=(HERE.parent/'cone/region.json').read_bytes()
    fingerprint=sha256(external).hexdigest()
    assert fingerprint=='a206f47559b143ce9f1b7b7eaa78f7b8d259627655d757e091260a1b1da23372'
    region=json.loads(external)
    assert triangle.F(region['t0'])==triangle.T
    assert tuple(map(triangle.F,region['long'][-1]['best']))==margin.CENTER[1:]
    for row in [region['zero_limit'],region['k_1_to_166_same'],*region['long']]:
        k=row['cap']
        edges=triangle.corners(k)
        assert triangle.F(row['least_t'])==edges[0][2]*triangle.N/500000
        assert triangle.F(row['tau'])==edges[1][2]*triangle.N/500000
    outcome=dict(physical=physical.verify(first,records),cone_sha256=fingerprint,
                 height=direct,separation=more,margin=summary,checks=margin.widths(records))
    return {'cuts.csv':cuts,'records.csv':data,'proof.json':(json.dumps(outcome,indent=2)+'\n').encode()}


if __name__=='__main__':
    if not __debug__:
        raise RuntimeError('Enable assertions')
    names={v.name for v in HERE.iterdir() if v.is_file() and v.name!='SHA256SUMS'}
    for line in (HERE/'SHA256SUMS').read_text(encoding='ascii').splitlines():
        sha,name=line.split('  ',1)
        assert name in names and sha256((HERE/name).read_bytes()).hexdigest()==sha,name
        names.remove(name)
    assert not names
    for name,data in compute().items():
        assert data==(HERE/name).read_bytes(),name
        print(name,sha256(data).hexdigest())
