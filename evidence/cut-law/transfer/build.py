"""Two fixed phase families. No search or permutation output."""
from collections import Counter
from hashlib import sha256
import json


N = 500
X, Y = 17, 18
RUN = [2, 2, 6, 10, 20, 40, 82]


def milli(amount):
    return f'{amount//1000}.{amount%1000:03d}'.rstrip('0').rstrip('.')


def fixture(uniform=58082, *, version=19):
    assert 0 <= uniform <= 100000
    assert version in (17,19)
    short = version == 17
    ticks = [5 * (1 << i) for i in range(16)] + [5 * 34264, 2, 3]
    if short:
        ticks = [4] + ticks[1:16] + [171326]
    budget_total = 4990025000000 if short else 4990020000000
    owners, attributes, chords = [], [], []
    fee_pair = [[] for _ in range(version)]
    quotas = [{16:1000} for _ in range(N-1)]

    def slot(bit, o=0, p=1):
        owners.append(bit)
        attributes.append((o,p))
        return len(owners)-1

    def adjacent(bit):
        left, right = slot(bit), slot(bit)
        chords.append((bit,left,right))
        return left,right

    def share(edge, bit, amount):
        assert 0 <= amount <= 1000 and bit != 16
        quotas[edge] = {bit:amount,16:1000-amount}

    # Prefix crossing pattern. All spacers have equal job attributes.
    letter = [X,Y,*range(17),X,Y,15,16,*range(14,-1,-1)]
    if short:
        letter = [16,*range(16),16,*range(15,-1,-1)]
        for _ in range(6):
            adjacent(15)
    ends = {}
    for j, bit in enumerate(letter):
        if j:
            adjacent(15)
        a,b = (((0,1),(1,1)) if bit == X else ((0,3),(0,1)) if bit == Y else
               ((21 if bit == 16 else 1,2),(0,1)))
        if short:
            a,b = ((0,1),(1,1)) if bit == 16 else ((0,3),(0,1))
        if bit in ends:
            chords.append((bit,ends[bit],slot(bit,*b)))
        else:
            ends[bit] = slot(bit,*a)
    assert len(owners) == 112
    for e in range(111):
        share(e,15,1000)

    # Two zero-output spacers are inside each short fee transposition.
    for bit in (range(8) if short else [*range(8),X,Y]):
        adjacent(16)
        left = slot(bit)
        adjacent(16)
        right = slot(bit)
        chords.append((bit,left,right))
        fee_pair[bit].append((left,right))
        share(left-1,bit,ticks[bit])
    if short:
        for _ in range(6):
            adjacent(16)
    assert len(owners) == 172

    # Give each remaining bit a contiguous run and two variable endpoints.
    adjacent(16)
    for bit, length in enumerate(RUN,8):
        start = len(owners)
        fee_pair[bit] = [adjacent(bit) for _ in range(length//2)]
        for e in range(start,start+length-1):
            share(e,bit,1000)
        rest = ticks[bit] - 1000*(length-1)
        share(start-1,bit,rest//2)
        share(start+length-1,bit,rest-rest//2)
        adjacent(16)
    assert len(owners) == 350
    fee_pair[15] = [adjacent(15) for _ in range(26)]
    fee_pair[16] = [adjacent(16) for _ in range(49)]
    share(349,15,920)
    share(401,15,920)
    for e in range(350,401):
        share(e,15,1000)
    assert len(owners) == N and len(chords) == N//2
    partner = [None]*N
    for bit,i,j in chords:
        assert partner[i] is None and partner[j] is None
        partner[i], partner[j] = j,i

    # All active edge variants use different ordered pairs of physical chords.
    risk = [[0]*N for _ in range(N)]
    used = set()
    tally = Counter()
    for e, budget in enumerate(quotas):
        assert sum(budget.values()) == 1000
        tally.update(budget)
        i,j = owners[e:e+2]
        key = (min(e,partner[e]),min(e+1,partner[e+1]))
        assert key not in used
        used.add(key)
        assert all(a in [i,j] or val == 0 for a,val in budget.items())
        for x,y in ([(0,0),(1,1)] if i == j else [(0,0),(0,1),(1,0),(1,1)]):
            u = partner[e] if x else e
            v = partner[e+1] if y else e+1
            risk[u][v] = sum(val for key,val in budget.items() if
                             (key == i and x) or (key == j and y))
    assert [tally[i] for i in range(version)] == ticks

    # Correct the unary costs left by the crossed prefix.
    unary = []
    for bit in range(version):
        i,j = next((left,right) for b,left,right in chords if left in ends.values() and bit == b)
        ox,px = attributes[i]
        oy,py = attributes[j]
        actual = ((oy-ox)*sum(p for o,p in attributes[i:j])
                  -(py-px)*sum(o for o,p in attributes[i:j]))
        needed = 19960*ticks[bit] + (75 if bit == Y else 21 if bit == 16 else 1) - actual
        if short:
            needed = 19950*ticks[bit] + (16 if bit == 16 else 1) - actual
        unary.append(needed)
        assert needed > 0
        for left,right in fee_pair[bit]:
            if not needed:
                break
            part = min(needed,500000000)
            inner = right-left-1
            assert inner in [0,2]
            mul = inner+1
            ob = (part + 9999)//10000
            while (ob*10000-part) % mul:
                ob += 1
            oa = (ob*10000-part)//mul
            assert 0 <= oa <= 50000 and 0 <= ob <= 50000
            attributes[left] = (oa,10000-inner)
            attributes[right] = (ob,1)
            needed -= part
        assert not needed

    lines = [f'{N} 1 {budget_total}'] + [f'{milli(uniform)} {o} {p} 1' for o,p in attributes]
    for scale in (100,1):
        lines += [' '.join(milli(scale*r) for r in row) for row in risk]
    lines += ['0'] + ['1 500']*N
    raw = ('\n'.join(lines)+'\n').encode('ascii')
    manifest = dict(baseline='identity, positions indexed from zero', q_milli=uniform,
                    directed_chord_pairs=len(used), unary_cost_corrections=unary,
                    chords=sorted(chords), input_bytes=len(raw),
                    uncompressed_sha256=sha256(raw).hexdigest())
    return raw,manifest


if __name__ == '__main__':
    data, manifest = fixture()
    print(json.dumps(manifest,separators=(',',':')))
