"""A separate decimal audit of the actual text inputs. No formula imports."""
from decimal import Decimal, localcontext
from pathlib import Path
import json

HERE = Path(__file__).resolve().parent


def read_fixture(name):
    tokens = iter((HERE / (name+'.in')).read_text(encoding='ascii').split())
    n, initial, budget = (int(next(tokens)) for _ in range(3))
    assert n in (8, 10, 12, 16) and initial == 1 and budget == 500000
    m = n // 2
    agents = [tuple(int(next(tokens)) for _ in range(4)) for _ in range(n)]
    gain, risk = [[[Decimal(next(tokens)) for j in range(n)] for i in range(n)] for _ in range(2)]
    assert all(q == out == 1 and 0 <= o <= 5 and p in (1, 2) for q,o,p,out in agents)
    assert all(sum(row) == 0 for row in gain)
    assert all(0 <= v <= 1 and v*1000 == int(v*1000) for row in risk for v in row)
    assert all(risk[i][i] == 0 for i in range(n))
    assert int(next(tokens)) == 0
    windows = [(int(next(tokens)),int(next(tokens))) for _ in range(n)]
    assert windows == [(1,n)]*n and next(tokens,None) is None
    balanced = all(2*sum(row) == n-1 for row in risk) and all(2*sum(col) == n-1 for col in zip(*risk))
    word = 'ABBAABAAABBB' if name == 'twelve-hidden' else 'AB' + 'A'*(m-2) + 'B'*(m-2) + 'AB'
    rows = []
    score, recorded = {}, {}
    for u in range(m):
        for v in range(m):
            a = list(range(m))
            b = list(range(m,n))
            a = iter(a[-u:] + a[:-u])
            b = iter(b[-v:] + b[:-v])
            order = [next(a) if c=='A' else next(b) for c in word]
            assert sorted(order) == list(range(n))
            assert all(windows[j][0] <= k <= windows[j][1] for k,j in enumerate(order,1))
            tokens_in, fee, collab, error = initial, 0, 0, 0
            for k, i in enumerate(order):
                _, o, p, q = agents[i]
                fee += tokens_in*p+o*q
                tokens_in += o
                if k:
                    collab += gain[order[k-1]][i]
                    error += risk[order[k-1]][i]
            assert fee <= budget
            quality = sum(a[0] for a in agents)
            with localcontext() as ctx:
                ctx.prec = 75
                raw = (100 * (quality+collab) / (quality + 100*(n-1))
                       * (-Decimal(fee)/budget).exp() * (-error/500).exp())
            score[u,v] = fee + int(1000*error)
            recorded[u,v] = format(raw, '.10f')
            rows.append([u,v,fee,int(1000*error),recorded[u,v]])
    assert len(set(recorded.values())) == len(set(score.values()))
    stabilizer = [(i,j) for (i,j) in score
                  if all(s == score[(u+i)%m,(v+j)%m] for (u,v),s in score.items())]
    return dict(word=word, balanced=balanced, stabilizer=stabilizer, rows=rows)


if __name__ == '__main__':
    assert __debug__
    report = {name:read_fixture(name) for name in [
        'four-before','four-unit','four-five','five','twelve-hidden','six-flat','eight-period']}
    assert all(row[2]+row[3] == 3509 for name in ['four-before','four-five'] for row in report[name]['rows'])
    for name, count in [('four-unit',1),('five',1),('six-flat',36),('eight-period',2)]:
        assert report[name]['balanced'] and len(report[name]['stabilizer']) == count
    print(json.dumps(report,separators=(',',':')))
