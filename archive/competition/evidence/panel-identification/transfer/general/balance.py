"""Check a three-output perturbation which leaves all regular accounts unchanged."""
from dataclasses import replace
from hashlib import sha256
from itertools import product
import gzip

from physical import HERE, BASE
from given_routes import Graph
from native_input import native_bytes


def check(g,literal,record):
    lines=gzip.decompress((HERE/"markers.in.gz").read_bytes()).splitlines()
    for i,inc in ((1,1),(4,-2),(7,1)):
        item=lines[i].split()
        item[1]=str(int(item[1])+inc).encode()
        lines[i]=b" ".join(item)
    adjusted=b"\n".join(lines)+b"\n"
    dest=HERE/"balanced.in.gz"
    if record and not dest.exists():
        with dest.open("xb") as f:
            f.write(gzip.compress(adjusted,mtime=0))
    assert gzip.decompress(dest.read_bytes())==adjusted
    assert native_bytes(adjusted,tuple(range(1,501)))==(adjusted,(0,0))
    model=Graph.parse(adjusted)
    assert replace(model,O=g.O)==g
    assert [model.O[i] for i in (1,4,7)]==[93,70,41]
    coef=[g.q[i]+sum(g.p[i+1:]) for i in (1,4,7)]
    assert coef[0]-coef[1]==coef[1]-coef[2]==100
    assert all(g.p[i+1]==1 for i in (1,4,7))
    assert sum(model.O)==sum(g.O)
    # Original residual fees are multiples of 20 by the physical decomposition.
    # The five equality witnesses were verified in physical.measure().
    special=[]
    for x,y in product((0,1),repeat=2):
        word=list(literal(1,189,1023))
        for bit,i in ((x,0),(y,6)):
            if not bit:
                word[i],word[i+1]=word[i+1],word[i]
        old,new=g.judge(word),model.judge(word)
        assert new.legal and new.C-old.C==2-x-y
        assert old.C-16*old.G==BASE
        special.append(new.C-16*new.G-BASE)
    return dict(raw_sha256=sha256(adjusted).hexdigest(),suffix_prices=coef,
                former_high_slacks=special)
