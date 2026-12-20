"""Read-only verification. Recompute the three frozen experiments and small fixtures."""

from decimal import Decimal, localcontext
import hashlib
import json
from pathlib import Path
import subprocess
import sys


HERE = Path(__file__).resolve().parent


def check_hashes():
    paths = set()
    for line in (HERE / 'SHA256SUMS').read_text(encoding='utf-8').splitlines():
        expected, filename = line.split('  ', 1)
        path = (HERE / filename).resolve()
        assert path == HERE.parents[1] / 'knowledge/cut-law.md' or path.parent == HERE
        assert hashlib.sha256(path.read_bytes()).hexdigest() == expected, filename
        paths.add(path)
    required = {p for p in HERE.iterdir() if p.suffix in {'.md', '.py', '.in', '.json'}}
    assert required | {HERE.parents[1] / 'knowledge/cut-law.md'} == paths
    print('SHA256', len(paths), 'files match', flush=True)


def fixed_fixtures():
    # Separate second reading of the actual text fixtures by pair expansion.
    area = json.loads((HERE / 'area.json').read_bytes())
    counted = 0
    for name in ['three', 'four-a', 'four-b']:
        tokens = iter((HERE / (name + '.in')).read_text(encoding='ascii').split())
        n, initial, b = (int(next(tokens)) for _ in range(3))
        assert n == (3 if name == 'three' else 4)
        jobs = [tuple(int(next(tokens)) for _ in range(4)) for _ in range(n)]
        s, r = [[[Decimal(next(tokens)) for _ in range(n)] for _ in range(n)]
                for _ in range(2)]
        assert int(next(tokens)) == 0
        windows = [(int(next(tokens)), int(next(tokens))) for _ in range(n)]
        assert all(w == (1, n) for w in windows) and next(tokens, None) is None
        q = sum(j[0] for j in jobs)
        base = sum(initial * p + o * price for _, o, p, price in jobs)
        words = [tuple((j + k) % n for k in range(n)) for j in range(n)]
        words = words + [w[::-1] for w in words]
        if n == 3:
            expected = area['unsupported']['rows']
        else:
            words.append((1, 0, 2, 3))
            expected = area['collision']['common'] + [area['collision']['after'][int(name == 'four-b')]]
        for w, rec in zip(words, expected, strict=True):
            assert sorted(w) == list(range(n))
            c = base + sum(jobs[i][1] * jobs[j][2] for i in range(n) for j in range(n)
                           if w.index(i) < w.index(j))
            g, e = (sum(mat[i][j] for i, j in zip(w, w[1:])) for mat in [s, r])
            assert rec['valid'] and c <= b and c == rec['cost']
            assert g * 1000 == rec['gain'] and e * 1000 == rec['risk']
            with localcontext() as ctx:
                ctx.prec = 80
                score = 100 * (q + g) / (q + 100 * (n - 1)) * (-Decimal(c) / b - e / 500).exp()
                assert abs(score - Decimal(rec['score'])) < Decimal('1e-74')
            counted += 1
    print('Fixture readings', counted, 'match', flush=True)


if __name__ == '__main__':
    assert __debug__, 'Run without -O'
    check_hashes()
    fixed_fixtures()
    for name in ['area', 'masks', 'order']:
        output = subprocess.check_output([sys.executable, '-B', 'check_' + name + '.py'], cwd=HERE)
        assert output.replace(b'\r\n', b'\n') == (HERE / (name + '.json')).read_bytes(), name
        print(name, 'matches', flush=True)
