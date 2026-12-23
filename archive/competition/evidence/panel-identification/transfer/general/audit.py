"""Reproduce the all-legal fixed-input certificate. Standard library only."""
import argparse
from hashlib import sha256
import gzip
import json

from physical import HERE, measure
from grid import sweep
import fixture
import balance


def main():
    if not __debug__:
        raise RuntimeError("run without -O")
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--record",action="store_true",help="create missing certificate only")
    args=parser.parse_args()
    if not args.record:
        for line in (HERE/"SHA256SUMS").read_text("ascii").splitlines():
            expected, name=line.split("  ")
            if sha256((HERE/name).read_bytes()).hexdigest()!=expected:
                raise ValueError(f"changed source or data: {name}")
    raw=gzip.decompress((HERE/"markers.in.gz").read_bytes())
    if fixture.fixture()!=raw:
        raise ValueError("physical input regeneration mismatch")
    g, literal, structural=measure()
    enhanced=balance.check(g,literal,args.record)
    certified=sweep(g,literal)
    report=(json.dumps(dict(physical=structural,grid=certified),indent=2)+"\n").encode()
    dest=HERE/"certificate.json"
    if args.record and not dest.exists():
        with dest.open("xb") as f:
            f.write(report)
    if dest.read_bytes()!=report:
        raise ValueError("certificate mismatch")
    print("raw input",structural["raw_sha256"])
    print("balanced input",enhanced)
    print("legal permutations",structural["legal_count"])
    print("regular words",certified["regular"],"distinct champions",certified["distinct_winners"])
    print("winning integer cost <=",certified["max_code"],"code margin >=",certified["min_code_gap"])
    print("point gap >",certified["raw_gap_lower"])
    print("certificate",sha256(report).hexdigest())


if __name__=="__main__":
    main()
