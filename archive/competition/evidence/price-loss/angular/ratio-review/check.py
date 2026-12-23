"""Read-only verification of one named, immutable input and its finite bounds."""
from hashlib import sha256
import json

import arith
import front
from input_audit import Audit,HERE,NATIVE,SHA
import terminal


def run():
    a=Audit()
    late,hot=terminal.review(a)
    results=dict(input_sha256=SHA,words_sha256=sha256((NATIVE/'final.txt').read_bytes()).hexdigest(),
                 bills=a.bills,front_risk=front.estimate(a,False),front_cost=front.estimate(a,True),
                 direct=front.exceptions(a),prefix=terminal.displacement(a),
                 late=late,joint=terminal.joint(a,hot),arithmetic=arith.review(a))
    return (json.dumps(results,indent=2)+'\n').encode()


if __name__=='__main__':
    if not __debug__:
        raise RuntimeError('Run Python without -O')
    files={p.name for p in HERE.iterdir() if p.is_file() and p.name!='SHA256SUMS'}
    for line in (HERE/'SHA256SUMS').read_text(encoding='ascii').splitlines():
        digest,name=line.split('  ',1)
        assert name in files and sha256((HERE/name).read_bytes()).hexdigest()==digest,name
        files.remove(name)
    assert not files
    data=run()
    assert data==(HERE/'checked.json').read_bytes()
    print('input',SHA)
    print('checked.json',sha256(data).hexdigest())
