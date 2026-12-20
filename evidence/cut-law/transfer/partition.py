"""The displayed fifteen separated block reversals and two fixed weight lists."""
from decimal import Decimal, localcontext
from fractions import Fraction as F
import gzip
from hashlib import sha256
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
B = 300_000_000_000_000
SIZE = 15
FULL = (1<<SIZE)-1


def block_data(compact):
    xs = [7**i if compact else 3**(2*i) for i in range(4)]
    ys = [x*(2 if compact else 3) for x in xs]
    c = 8 if compact else 16
    changes = []
    labels = []
    for i,(u,v) in enumerate(zip(xs,ys)):
        labels.extend([(i,4),(i,5),(i,6)])
        changes.extend([c*u,c*v,-c*(u+v)-1])
    labels.extend([(4,5),(4,6),(5,6)])
    changes.extend([-c*(sum(xs)+sum(ys))-1,c*sum(ys)+3,c*sum(xs)+3])
    stars = [sum(1<<j for j,pair in enumerate(labels) if v in pair) for v in range(7)]
    return changes,stars


def sums(values):
    total = [0]
    for v in values:
        total += [x+v for x in total]
    return total


def bracket(s):
    # log(1+s), |s| < 1/1000. Taylor's remaining absolute sum.
    assert abs(s)<F(1,1000)
    partial = sum((-1)**(k-1)*s**k/k for k in range(1,11))
    err = abs(s)**11/(11*(1-abs(s)))
    return partial-err,partial+err


def linear(bounds, coeff):
    low = high = F()
    for (a,b),c in zip(bounds,coeff):
        low += min(c*a,c*b)
        high += max(c*a,c*b)
    return low,high


def penalties(w,x):
    logs = [bracket(-x),bracket(2*x)]
    out = []
    for j, value in enumerate(w):
        k = 2 if j<12 else -1
        bound = linear(logs,[F(-15*value+2*k,45),F(15*value+k,45)])
        lo,hi = [B*(v-F(value,50000)) for v in bound]
        assert lo//1 == hi//1 and lo//1 < lo <= hi < lo//1+1
        delta = lo//1+91
        assert 90 < delta-hi <= delta-lo < 91
        out.append(delta)
    return out


def block_ranges(w):
    intervals = []
    left = 0
    for item in w:
        right = left+1+(abs(item)+99)//100
        intervals.append((left,right))
        left = right+1
    assert intervals[-1][1] == 422
    return intervals


def fixture():
    w,_ = block_data(True)
    targets = penalties(w,F(4,199997))
    spans = block_ranges(w)
    n = spans[-1][1]
    win = [(i+1,i+1) for i in range(n)]
    attrs = [(0,1)]*n
    prices = [[0]*n for _ in range(n)]
    for (l,r),delta,change in zip(spans,targets,w):
        ob = (-delta) % 10000
        while 9999*ob < delta:
            ob += 10000
        oa = (9999*ob-delta)//10000
        assert 0 <= oa <= 50000 and 0 <= ob <= 50000
        attrs[l] = (oa,9999-(r-l-2))
        attrs[r-1] = (ob,10000-(r-l-2))
        win[l:r] = [(l+1,r)]*(r-l)
        ticks = abs(change)*10
        for j in range(l,r-1):
            i,k = (j,j+1) if change<0 else (j+1,j)
            prices[i][k] = min(1000,ticks)
            ticks -= prices[i][k]
        assert ticks == 0
    lines = [f'{n} 1 {B}']
    for i,(o,p) in enumerate(attrs):
        quality = '100' if i<307 else '94.250' if i==307 else '0'
        lines.append(f'{quality} {o} {p} 1')
    for scale in (100,1):
        for row in prices:
            lines.append(' '.join('0' if not v else f'{scale*v//1000}.{scale*v%1000:03d}' for v in row))
    lines.append('0')
    lines.extend(f'{l} {r}' for l,r in win)
    return ('\n'.join(lines)+'\n').encode('ascii')


def audit_input(w, delta):
    raw = gzip.decompress((HERE/'fifteen.in.gz').read_bytes())
    assert raw == fixture()
    it = iter(raw.split())
    n, start, budget = (int(next(it)) for _ in range(3))
    assert (n,start,budget)==(422,1,B)
    jobs = [(Decimal(next(it).decode()),int(next(it)),int(next(it)),int(next(it))) for _ in range(n)]
    assert all(0<=a<=100 and 0<=o<=50000 and 1<=p<=10000 and 1<=q<=10000 for a,o,p,q in jobs)
    g,r = [[[int(Decimal(next(it).decode())*1000) for _ in range(n)] for _ in range(n)] for _ in range(2)]
    assert all(0<=g[i][j]<=100000 and 0<=r[i][j]<=1000 for i in range(n) for j in range(n))
    assert all(g[i][i]==r[i][i]==0 for i in range(n))
    assert int(next(it))==0
    windows = [(int(next(it)),int(next(it))) for _ in range(n)]
    assert all(1<=l<=h<=n for l,h in windows) and next(it,None) is None
    q0 = sum(int(1000*a) for a,_,_,_ in jobs)
    spans = block_ranges(w)

    def read(mask):
        order = list(range(n))
        for j,(l,u) in enumerate(spans):
            if (mask>>j)&1:
                order[l:u] = reversed(order[l:u])
        assert sorted(order)==list(range(n))
        loaded = start
        c = risk = 0
        quality = q0
        for k,i in enumerate(order):
            assert windows[i][0]<=k+1<=windows[i][1]
            _,o,p,q = jobs[i]
            c += p*loaded + o*q
            loaded += o
            if k:
                quality += g[order[k-1]][i]
                risk += r[order[k-1]][i]
        assert c<=B and quality>0
        return c,quality,risk

    c0,q,r0 = read(0)
    assert (q,r0)==(49999250,192050)
    fee_sums, quality_sums = sums(delta), sums(w)
    for mask, (fee_delta, change) in enumerate(zip(fee_sums, quality_sums)):
        assert read(mask)==(c0+fee_delta,q+1000*change,r0+10*change)
    assert c0+sum(max(0,a) for a in delta)<B//100
    return c0,r0,q0,sha256(raw).hexdigest()


def dec(a):
    return Decimal(a.numerator)/a.denominator


def certify_exp(num,den,w,x):
    # Taylor degree 13 is a global lower bound on exp. Fixed denominator
    # Horner evaluation lets us compare the two sides by integer products.
    a = b = 1
    for k in range(13,0,-1):
        b *= den*k
        a = b + num*a
    assert a*x.denominator > b*(x.denominator+w*x.numerator)


def audit(compact):
    w,stars = block_data(compact)
    x = F(4,199997) if compact else F(1,200000)
    all_w = sums(w)
    weights = sums([2]*12+[-1]*3)
    complements = [FULL^s for s in stars]
    assert all_w[FULL]==1 and (1+min(all_w)*x)>0
    assert [all_w[s] for s in stars]==[-1]*4+[2]*3
    assert [weights[s] for s in stars]==[6]*7
    assert [weights[s] for s in complements]==[15]*7
    assert all(sum((s>>i)&1 for s in complements)==5 for i in range(15))
    assert [s for s in range(1,FULL) if -1<=all_w[s]<=2]==sorted(stars+complements)
    assert max(weights)==24
    lower = 2*x*x/(1+3*x)**2-F(3,5)*x*x/(1-x)**2
    assert lower > x*x
    assert F(3,5)*x*x/(1+2*x)**2 > x*x/2
    logs = [bracket(-x),bracket(2*x),bracket(x)]
    # A second, direct inequality check for *every* nonsaturating subset.
    denominator = 10**24
    lambda0 = linear(logs[:2],[F(-1,3),F(1,3)])
    tau0 = linear(logs[:2],[F(2,3),F(1,3)])
    lambdas = [denominator*lambda0[0]//1,denominator*lambda0[1]//1+1]
    taus = [denominator*tau0[0]//1,denominator*tau0[1]//1+1]
    for s in range(1,FULL):
        if s not in complements:
            t,k = all_w[s],weights[s]
            n = 15*t*lambdas[int(t<0)]+k*taus[int(k<0)]
            certify_exp(n,15*denominator,t,x)
    integer = linear(logs,[-1,-1,1])
    fractional = linear(logs,[F(-3,5),F(-4,5),1])
    assert integer[0]>fractional[1]>fractional[0]>0
    out = dict(changes=w, min_w=min(all_w), max_w=max(all_w), proper=FULL-1,
               tight=complements, ordinary_upper=str(dec(integer[1])), fractional_upper=str(dec(fractional[1])))
    if compact:
        delta = penalties(w,x)
        c0,r0,q0,fingerprint = audit_input(w,delta)
        full_penalty = F(sum(delta),B)+F(1,50000)
        gain = logs[2][0]-full_penalty
        assert gain > F('0.991917')*fractional[1]
        # The only proper subsets tight in the continuous argument are the
        # seven complement stars. For the others the slack is > x^2/2.
        all_fees = sums(delta)
        for s in range(1,FULL):
            slack = F(s.bit_count()*90,B)+(0 if s in complements else x*x/2)
            assert slack>=F(810,B)
            certify_exp(all_fees[s]+(B//50000)*all_w[s]-810,B,all_w[s],x)
        assert F(49999250*100,q0+42100000)*(1-F(c0,B)-F(r0,500000))>40
        assert 40*F(810,B+810)>F(1,10**10)
        with localcontext() as ctx:
            ctx.prec = 70
            base = Decimal(49999250)*100/(q0+42100000)*(-Decimal(c0)/B-Decimal(r0)/500000).exp()
            full = base*(1+dec(x))*(-dec(full_penalty)).exp()
            contacts = [base*(1+dec(x)*all_w[s])*
                        (-dec(F(sum(d for i,d in enumerate(delta) if s>>i&1),B)+F(all_w[s],50000))).exp()
                        for s in complements]
            out.update(fee_changes=delta, baseline_cost=c0, fingerprint=fingerprint, direct_words=FULL+1,
                       actual_log_gain_lower=str(dec(gain)),
                       attained_fraction_lower=str(dec(gain/fractional[1])),
                       displayed=[format(v,'.10f') for v in [max(contacts),base,full]],
                       base=str(base),full=str(full),highest_proper=str(max(contacts)))
    return out


if __name__ == '__main__':
    assert __debug__
    print(json.dumps(dict(first=audit(False),native=audit(True)),indent=2))
