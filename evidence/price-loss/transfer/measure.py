"""Independent integer accounting of the specified receiver words on the saved input."""
import gzip
import hashlib
import json
from pathlib import Path
import sys

from channel import CAPS, HERE, fixture, sequence, rows
sys.path.insert(0,str(HERE.parents[1]/"given-routes"))
from given_routes import Graph
from native_input import native_bytes


def check():
    data=gzip.decompress((HERE/"receivers.in.gz").read_bytes())
    assert data==fixture(CAPS["peak"],58081)
    inputs={}
    for name,cap in CAPS.items():
        j=15657 if name=="wide" else (58081 if name=="peak" else 58082)
        raw=fixture(cap,j)
        assert (raw,(0,0))==native_bytes(raw,sequence(499000))
        assert data.splitlines()[501:]==raw.splitlines()[501:]
        g=Graph.parse(raw)
        assert g.B==cap and g.n==500 and g.L==1 and set(g.quality[1:])=={j}
        assert not g.edges and set(g.windows[1:])=={(1,500)}
        assert g.judge(sequence(0)).legal and g.judge(sequence(499000)).legal
        inputs[name]=[cap,j,hashlib.sha256(raw).hexdigest()]
    g=Graph.parse(data)
    assert sorted(rows())==[0,*range(3,499000,5),499000]
    digest=hashlib.sha256()
    # Full judge via suffix prices and actual graph arcs. No aggregated interchange sums.
    last=-1
    for i,r in enumerate(rows(),1):
        word=sequence(r)
        z=g.judge(word)
        assert (z.G,z.R,z.C)==(100*r,r,5244970+2499975*r+(0<r<499000))
        assert last<z.C<=min(CAPS.values()) and z.legal
        last=z.C
        digest.update((" ".join(map(str,word))+"\n").encode())
    assert i==99802
    bad=list(sequence(0))
    bad[54],bad[55]=bad[55],bad[54]
    z=g.judge(bad)
    assert z.legal and (z.G,z.R,z.C)==(100000,1000,5244970)
    return {"inputs":inputs,"count":i,"words_sha256":digest.hexdigest(),
            "max_fee":last,"slack":min(CAPS.values())-last,
            "extra_word":{"G":z.G,"R":z.R,"C":z.C,"score_at_peak":str(z.score)}}


if __name__=="__main__":
    print(json.dumps(check(),indent=2))
