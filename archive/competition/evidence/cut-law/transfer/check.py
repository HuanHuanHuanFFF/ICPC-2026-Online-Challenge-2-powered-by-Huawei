"""Direct readings and exact verification of prescribed phase tables and q contacts."""
from decimal import Decimal, localcontext
from fractions import Fraction as F
import gzip
from hashlib import sha256
from itertools import combinations
import json
from pathlib import Path


ROOT = Path(__file__).resolve().parent
K = 99800


def ticks(text):
    a, _, b = text.partition(b'.')
    assert 1 <= len(a) <= 3 and a.isdigit() and len(b) <= 3
    return 1000*int(a) + int(b.ljust(3,b'0'))


def load(bits):
    f, g = ('star.in.gz','star.json') if bits == 17 else ('fan.in.gz','orbit.json')
    data = json.loads((ROOT/g).read_bytes())
    raw = gzip.decompress((ROOT/f).read_bytes())
    assert data['input_bytes'] == len(raw) and sha256(raw).hexdigest() == data['uncompressed_sha256']
    it = iter(raw.split())
    n, initial, budget = (int(next(it)) for _ in range(3))
    assert n == 500 and initial == 1
    jobs = [(ticks(next(it)),int(next(it)),int(next(it)),int(next(it))) for _ in range(n)]
    assert all(q==58082 and 0<=o<=50000 and 1<=p<=10000 and 1<=out<=10000 for q,o,p,out in jobs)
    gain,risk = [[[ticks(next(it)) for j in range(n)] for i in range(n)] for _ in range(2)]
    assert all(0 <= v <= 100000 for row in gain for v in row)
    assert all(0 <= v <= 1000 for row in risk for v in row)
    assert all(gain[i][i] == risk[i][i] == 0 for i in range(n))
    assert int(next(it)) == 0
    windows = [(int(next(it)),int(next(it))) for _ in range(n)]
    assert windows == [(1,n)]*n and next(it,None) is None
    chords = data['chords']
    assert sorted(i for _,a,b in chords for i in [a,b]) == list(range(n))
    assert set(t for t,_,_ in chords) == set(range(bits))

    def direct(mask):
        ids = list(range(n))
        for t,a,b in chords:
            if (mask>>t)&1:
                ids[a], ids[b] = ids[b], ids[a]
        assert sorted(ids) == list(range(n))
        tokens = initial
        cost = s = r = 0
        for k, i in enumerate(ids):
            _,o,p,q = jobs[i]
            cost += p*tokens+q*o
            tokens += o
            if k:
                s += gain[ids[k-1]][i]
                r += risk[ids[k-1]][i]
        assert cost <= budget
        return cost,s,r
    return budget,direct


def formula(bits, mask):
    lo = mask & 65535
    high = (mask>>16)&1
    count = lo.bit_count()
    if bits == 17:
        r = 5*lo - (lo&1) + 171326*high
        phi = count if not high else 16-count
        return r,phi
    x,y = (mask>>17)&1,(mask>>18)&1
    r = 5*(lo+34264*high)+2*x+3*y
    phi = ((x-y)**2+(count+high)*(1-x)+(2*(16-count)+42*(1-high))*y
           +20*high*(1-(lo>>15)))
    return r,phi


def witness(bits, j):
    if not j:
        return (1<<bits)-1
    if j>K:
        return 0
    k = K-j
    if bits == 17:
        return k+1 if k < 34265 or (k<=65535 and k%2==0) else 65536+k-34265
    return (1<<17) + (k if k<=65535 else 65536+k-34264)


def exp_bounds(x, degree=26):
    assert x>=0 and degree%2==0
    term = value = F(1)
    for i in range(1,degree+1):
        term *= -x/i
        value += term
    return value - term*x/(degree+1), value


def display(x):
    with localcontext() as ctx:
        ctx.prec = 38
        return str(Decimal(x.numerator)/x.denominator)


def replay(bits):
    b, direct = load(bits)
    def params(mask):
        r,phi = formula(bits,mask)
        return base + step*r+phi, 100*r, r
    last = (1<<bits)-1
    base = direct(0)[0]
    step = 19950 if bits==17 else 19960
    center = F(K) + (F(1,2) if bits==17 else F(2,5))
    assert F(5*step,b)+F(1,100000) == 1/center
    assert F(base,b)<F('0.03')
    actual = {}
    for length in [0,1,2]:
        for comb in combinations(range(bits),length):
            m = sum(1<<i for i in comb)
            actual[m] = direct(m)
            assert actual[m] == params(m), (bits,m,actual[m],params(m))
    nonzero = []
    for i,j in combinations(range(bits),2):
        x,y = 1<<i,1<<j
        d = [actual[x|y][k]-actual[x][k]-actual[y][k]+actual[0][k] for k in range(3)]
        assert d[1:]==[0,0]
        if d[0]:
            nonzero.append([i,j,d[0]])
    for m in [last,0x1AAAA,0x15555,*[witness(bits,j) for j in [1,2,34264,34265,58082,65535,65536,K-1,K]]]:
        assert direct(m) == params(m)
    # The q-independent table. Every primitive billing and adjacency term has
    # degree <= 2 in the bits. The readings above determine the full table.
    contacts = set()
    records = {}
    digest = sha256()
    largest_phi = cmax = 0
    for m in range(1<<bits):
        c,s,r = params(m)
        phi = c - base-step*r
        assert 0 <= r <= 499000 and 0<=s<=49900000 and c <= b
        assert (phi == 0) == (m in [0,last]) and phi>=0
        contacts.add(r)
        if r not in records:
            records[r] = (phi,m,None)
        else:
            low,arg,second = records[r]
            records[r] = ((phi,m,low) if phi < low else
                          (low,arg,phi if second is None else min(second,phi)))
        largest_phi = max(largest_phi,phi)
        cmax = max(cmax,c)
        digest.update(f'{m},{c},{s},{r}\n'.encode())

    def loss_low(g):
        return g*g/(2*center*(center+g))

    def loss_high(g):
        return g*g/(2*center*(center-g))

    candidates = []
    if bits==17:
        for g,h in [(F(3,10),F(1,2)),(F(1,2),F(7,10))]:
            candidates.append(loss_low(h)-loss_high(g)-F(16,b))
        gap = F(4,5)
    else:
        candidates = [F(20,b),loss_low(F(1,5))+F(17,b),loss_low(F(2,5))-F(21,b)]
        gap = F(2,5)
    candidates.extend([gap*(1/F(K)-1/center), gap*(1/center-1/F(K+1))])
    assert min(contacts-{0}) == 5*gap and max(contacts-{5*K}) == 5*(K-gap)
    delta = min(candidates)
    assert delta > F('3.7e-12')
    # All interior witness scores exceed 100 exp(-1.031); the endpoints obey
    # the same bound. This lower certificate includes the q normalization.
    floor = 100*exp_bounds(F('1.031'))[0]
    assert floor>35 and F(base+largest_phi,b)<F('.031')
    raw_margin = floor * delta / (1+delta)
    assert raw_margin > (F('1.72e-10') if bits==17 else F('1.36e-10'))
    distinct, qdigest = set(), sha256()
    for j in range(100001):
        m = witness(bits,j)
        distinct.add(m)
        r,phi = formula(bits,m)
        assert records[r][:2] == (phi,m)
        if 1<=j<=K:
            if bits==17:
                nearest = abs(2*r-(10*(K-j)+5))
                assert nearest in [3,5]
                assert records[r][2] is None
                assert all(a not in contacts for a in range(5*(K-j)-1,5*(K-j)+7)
                           if a != r and abs(2*a-(10*(K-j)+5))<nearest+2)
            else:
                assert r == 5*(K-j)+2 and phi in [1,21]
                assert records[r][2] is None or records[r][2] >= phi+20
                assert r-1 not in contacts and records[r+1][0]>=phi+17
        qdigest.update(f'{j},{m},{r},{phi}\n'.encode())
    assert len(distinct) == 99802
    j = 58082

    def exact(mask):
        c,s,r = direct(mask)
        penalty = F(c,b)+F(r,500000)
        factor = F(100*(500*j+s),500*j+49900000)
        low,high = exp_bounds(penalty)
        return factor*low,factor*high
    selected = witness(bits,j)
    win = exact(selected)
    end = [exact(m) for m in [0,last]]
    gap_support = (win[0]-max(x[1] for x in end),win[1]-max(x[0] for x in end))
    assert gap_support[0]>4 and gap_support[1]-gap_support[0]<F('1e-23')
    # Bound only the closest score difference; no ordering of unspecified words.
    near = []
    for r, (phi,mask,second) in records.items():
        if abs(2*r + 10*j - int(10*center)) > 20:
            continue
        if mask!=selected:
            near.append(exact(mask))
        if second is not None:
            c = F(base+step*r+second,b)+F(r,500000)
            fac = F(100*(5*j+r),5*(j+K))
            near.append(tuple(fac*x for x in exp_bounds(c)))
    runner_low,runner_high = max(x[0] for x in near),max(x[1] for x in near)
    far = loss_low(F(2))-loss_high(F(1,2))-F(largest_phi,b)
    assert runner_low > win[1]/(1+far)
    positive = None
    if bits==17:
        # Keep all data except B. Moving the centre by one permits using
        # only q>0 while still attaining the count upper bound.
        newer = 5015213916877
        middle = center+1
        drift = abs(F(5*step,newer)+F(1,100000)-1/middle)*K
        assert drift<F('1e-14')
        assert len({witness(bits,j-1) for j in range(1,K+3)})==99802
        for g,h in [(F(3,10),F(1,2)),(F(1,2),F(7,10))]:
            assert (h*h/(2*middle*(middle+h))-g*g/(2*middle*(middle-g))
                    -F(16,newer)-drift) > F('4.8e-12')
        assert gap*(1/F(K+1)-1/middle)-drift>F('4.8e-12')
        assert gap*(1/middle-1/F(K+2))-drift>F('4.8e-12')
        positive = dict(budget=newer,j_range=[1,K+2],slope_error_times_span=display(drift))
    return dict(bits=bits, phases=1<<bits, physical_basis=len(actual), base=base, budget=b, max_fee=cmax,
                positive_variant=positive,
                max_toll=largest_phi, interaction=nonzero, gain_levels=len(contacts),
                q_values=100001, distinct_witnesses=len(distinct), min_log_gap_lower=display(delta),
                min_raw_gap_lower=display(raw_margin), table_sha256=digest.hexdigest(), q_sha256=qdigest.hexdigest(),
                sample=dict(q_milli=j, phase=selected, scores=[display(ex[0]) for ex in end+[win]],
                            runner_gap_lower=display(win[0]-runner_high),runner_gap_upper=display(win[1]-runner_low),
                            advantage_lower=display(gap_support[0]),advantage_upper=display(gap_support[1])))


if __name__ == '__main__':
    assert __debug__
    print(json.dumps([replay(17),replay(19)],indent=2))
