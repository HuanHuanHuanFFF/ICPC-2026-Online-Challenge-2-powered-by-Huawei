"""Validate the pinned layout. Set only nonzero entries of the two diagonals to 0."""
import re
from tempfile import TemporaryDirectory
from pathlib import Path

from route_sources import CACHE, require


QUALITY = rb"(?:[0-9]{1,2}(?:\.[0-9]{1,3})?|100(?:\.0{1,3})?)"
RISK = rb"(?:0(?:\.[0-9]{1,3})?|1(?:\.0{1,3})?)"


def bounded(s, lo, hi):
    require(s.isdigit() and lo <= int(s) <= hi, (s, lo, hi))
    return int(s)


def native_bytes(data, witness):
    """An existing valid word certifies acyclicity, windows and the hard fee bound."""
    rows = data.split(b"\n")
    n, initial, budget = rows[0].split()
    n = bounded(n, 1, 500)
    length = bounded(initial, 1, 200000)
    budget = bounded(budget, 1, 10**15)
    jobs = [None]
    for row in rows[1:n+1]:
        q, o, p, extra = row.split()
        require(re.fullmatch(QUALITY, q), q)
        jobs.append((bounded(o, 0, 50000), bounded(p, 1, 10000), bounded(extra, 1, 10000)))
    require(sorted(witness) == list(range(1, n+1)), "invalid witness")
    rank = {x: i for i, x in enumerate(witness, 1)}
    fee = 0
    for x in witness:
        o, p, extra = jobs[x]
        fee += length * p + o * extra
        length += o
    require(fee <= budget, "witness over budget")

    changes = []
    for start, pattern in ((1 + n, QUALITY), (1 + 2*n, RISK)):
        count = 0
        valid = re.compile(pattern + rb"(?: " + pattern + rb")*")
        for i in range(n):
            where = start + i
            require(valid.fullmatch(rows[where]), ("range or precision", where))
            values = rows[where].split(b" ")
            require(len(values) == n, ("width", where))
            if values[i].strip(b"0."):
                values[i] = b"0"
                rows[where] = b" ".join(values)
                count += 1
        changes.append(count)

    m = bounded(rows[3*n + 1], 0, 5000)
    base = 3*n + 2
    edges = set()
    for line in rows[base:base+m]:
        a, b = (bounded(v, 1, n) for v in line.split())
        require(rank[a] < rank[b], "DAG witness")
        edges.add((a, b))
    require(len(edges) == m, "repeated edge")
    require(len(rows) == base + m + n + 1 and rows[-1] == b"", "length")
    for x, line in enumerate(rows[base+m:-1], 1):
        lo, hi = (bounded(v, 1, n) for v in line.split())
        require(lo <= rank[x] <= hi, "window witness")
    return b"\n".join(rows), tuple(changes)


def native_file(path: Path, data, witness):
    result, changes = native_bytes(data, witness)
    out = CACHE / "native" / path.name
    out.parent.mkdir(parents=True, exist_ok=True)
    if not out.exists():
        with TemporaryDirectory(dir=out.parent) as tmp:
            src = Path(tmp) / out.name
            src.write_bytes(result)
            src.replace(out)
    require(out.read_bytes() == result, f"unexpected cached bytes: {out.name}")
    return out, result, changes
