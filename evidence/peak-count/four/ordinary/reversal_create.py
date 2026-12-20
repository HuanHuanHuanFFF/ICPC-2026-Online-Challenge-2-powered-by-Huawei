"""Build the four fixed layer tables for ++-0 and +++-. Verification needs only stdlib."""
import gzip
import json
from pathlib import Path
from transfer_create import shipment


def pairs():
    yield "1111", "0002", 54
    for i in (0, 1):
        def order(x):
            return x if i == 0 else x[1]+x[0]+x[2:]
        yield order("2100"), order("3011"), 18
        yield order("2132"), order("3011"), 6


def triples(i):
    for j in range(3):
        if j != i and i >= 0:
            continue
        a = "".join("2" if k == j else "1" for k in range(3))+"3"
        b = "".join("3" if k == j else "0" for k in range(3))+"1"
        yield a, b, 9
        if i == j:
            yield "1113", b, 18


if __name__ == "__main__":
    path = Path(__file__).with_name("reversal.json.gz")
    if path.exists():
        raise SystemExit("certificate already present")
    out = [shipment("++-0", 4, list(pairs()))]
    out.extend(shipment("+++-", 3, list(triples(i))) for i in range(-1, 3))
    path.write_bytes(gzip.compress(json.dumps(out, separators=(",", ":")).encode("ascii"), mtime=0))
