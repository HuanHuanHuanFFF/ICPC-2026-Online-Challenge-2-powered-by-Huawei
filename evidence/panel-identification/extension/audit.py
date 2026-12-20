"""Read back the eight given inputs. Verify every listed polynomial bound."""
from pathlib import Path
import argparse
import csv
import gzip
import hashlib
import io
import json
from fractions import Fraction as F

import fixtures
import readback
from envelopes import all_degrees, parity, universal

HERE = Path(__file__).resolve().parent


def check_summary(table):
    rows = list(csv.DictReader(io.StringIO(table.decode()),delimiter="\t"))
    first = [r for r in rows if r["family"]=="separated"]
    mixed = [r for r in rows if r["family"]=="three"]
    assert [int(r["d"]) for r in first]==list(range(1,167))
    assert [int(r["d"]) for r in mixed]==list(range(2,85))
    assert [int(r["d"]) for r in first if r["simultaneous"]=="0"]==list(range(55,166,2))
    for r in first:
        d = int(r["d"])
        assert (F(r["max_pass_gap"])>F(1,2))==(d<=72)
        assert (F(r["gap_lo"])>10 if d<=124 else F(r["gap_hi"])<10)
    assert F(mixed[38]["gap_lo"])>F(1,10)
    assert F(mixed[-1]["gap_lo"])>F(3,100)
    assert F(first[-1]["max_pass_gap"])==F(json.loads(universal())["full_order_pass_gap"])
    assert [first[-1]["gap_lo"],first[-1]["gap_hi"]]==json.loads(parity())[0]["absolute_score_gap"]
    print("249 degrees, 56 incompatible maxima")


def main():
    if not __debug__:
        raise RuntimeError("verification requires Python assertions")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--record",action="store_true",help="create missing results only")
    args = parser.parse_args()
    for kind,k in fixtures.CASES.items():
        for label,raw in fixtures.inputs(kind,k):
            assert raw==gzip.decompress((HERE/f"{kind}-{label}.in.gz").read_bytes())
    table = all_degrees()
    check_summary(table)
    for key,data in (("envelopes.tsv",table),("parity.json",parity()),
                     ("universal.json",universal()),("native.json",readback.records())):
        dest = HERE/key
        if args.record and not dest.exists():
            with dest.open("xb") as f:
                f.write(data)
        if dest.read_bytes()!=data:
            raise ValueError(f"verification mismatch: {key}")
        print(key,hashlib.sha256(data).hexdigest())


if __name__=="__main__":
    main()
