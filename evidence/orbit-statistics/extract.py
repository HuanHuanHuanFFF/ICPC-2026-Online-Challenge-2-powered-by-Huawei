"""Read only the already frozen paired orders. Save compressed old circles."""

from hashlib import sha256
from json import dumps
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
REVIEW = HERE.parent / "receipt-audit/circle-review"
sys.path.insert(0, str(REVIEW))
from pairs import records, additions


def cycles(p):
    seen = set()
    for x in sorted(p):
        if x not in seen:
            cycle = []
            y = x
            while y not in seen:
                seen.add(y)
                cycle.append(y)
                y = p[y]
            assert y == x
            yield cycle


def succ(v):
    return dict(zip(v, v[1:] + v[:1]))


def compress(tags, u, v):
    assert sorted(u) == sorted(v) == list(range(1, len(u)+1))
    p, q = succ((0,) + u), succ((0,) + v)
    inv = {y: x for x, y in p.items()}
    group = list(cycles({x: inv[q[x]] for x in p if p[x] != q[x]}))
    index = {x: i for i, x in enumerate(x for c in group for x in c)}
    old = succ([index[x] for x in (0,) + u if x in index])
    new = succ([index[x] for x in (0,) + v if x in index])
    first, second = p.copy(), q.copy()
    for c in group:
        for i, x in enumerate(c):
            assert new[index[x]] == old[index[c[(i + 1) % len(c)]]]
            first[x] = p[c[(1-i) % len(c)]]
            second[x] = q[c[-i % len(c)]]
    assert first == second
    rings = sorted(sum(x in index for x in cycle) for cycle in cycles(first))
    assert rings[0] > 0
    word_sha = lambda w: sha256((' '.join(map(str, w)) + '\n').encode('ascii')).hexdigest()
    return dict(**tags, source=word_sha(u), target=word_sha(v), anchored=0 in index,
                lengths=list(map(len, group)), p=[old[i] for i in range(len(old))], actual=rings)


def extract(raw):
    meta = {}
    data = [compress(*r) for r in records(Path(raw))]
    data.extend(compress(*r) for r in additions(meta))
    assert len(data) == 145 + 294
    return dict(archive_sha256=sha256(Path(raw).read_bytes()).hexdigest(), meta=meta, pairs=data)


if __name__ == '__main__':
    print(dumps(extract(sys.argv[1]), sort_keys=True, separators=(',', ':')))
