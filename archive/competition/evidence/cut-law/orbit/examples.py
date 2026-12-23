"""The seven deterministic native text fixtures. Output is read-only."""
from family import pricing
from stabilizer import materialize


def instance(m, amount, discount=None):
    n = 2*m
    lines = [f'{n} 1 500000']
    for i in range(n):
        lines.append(f'1 {amount if i == 0 else 0} {1 + (i == m)} 1')
    lines.extend([' '.join(['0']*n)]*n)
    for i in range(n):
        row = []
        for j in range(n):
            ticks = 0 if i == j else 500 - (discount[i][j] if discount else 0)
            assert 0 <= ticks <= 1000
            row.append(f'{ticks//1000}.{ticks%1000:03d}')
        lines.append(' '.join(row))
    lines.append('0')
    lines.extend([f'1 {n}']*n)
    return ('\n'.join(lines)+'\n').encode()


def fixtures():
    yield 'four-before.in', instance(4,0)
    yield 'four-unit.in', instance(4,1)
    _, scale, tick, _ = pricing(4,5)
    assert scale == 1
    yield 'four-five.in', instance(4,5,[[500-tick(i,j) for j in range(8)] for i in range(8)])
    yield 'five.in', instance(5,1)
    yield 'twelve-hidden.in', instance(6,1)
    flat, _ = materialize(6, frozenset((i,j) for i in range(6) for j in range(6)))
    yield 'six-flat.in', instance(6,1,flat)
    periodic, _ = materialize(8, frozenset([(0,0),(4,4)]))
    yield 'eight-period.in', instance(8,1,periodic)
