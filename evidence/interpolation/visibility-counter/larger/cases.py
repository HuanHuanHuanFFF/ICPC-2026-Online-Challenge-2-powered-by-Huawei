"""The prescribed larger visibility examples. No general input."""
from fractions import Fraction as F
from hashlib import sha256
from itertools import product
from pathlib import Path
from tempfile import TemporaryDirectory
import gzip
import json
import sys


ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT.parents[2]/"structural-discovery"/"scripts"))
from judge import Instance


def integer(x):
    assert x == int(x)
    return int(x)


def params(d, b):
    assert (d == 9 and 10 <= b <= 17) or (d == 10 and 17 <= b <= 19) or (d == 11 and b in (19, 20, 21))
    if d == 11 and b == 21:
        j, lam, alpha = F("10.75"), F("10.725"), F(".1")
        p, q, s = F(".0375"), F(".04375"), F(".15")
        mass = (2*b*j-lam/2, 2*j, j, F(1), j+alpha)
        linear = (-b*p+lam*2*b*j-lam*lam/4-F(1,40),
                  2*j*lam-p, j*lam-q, lam, (j+alpha)*lam-s)
        budget = 15_680_000_000
        gain = [integer(160*w) for w in mass]
        price = [round(1120000*w-40*v) for w,v in zip(mass,linear)]
        base = 2_240_000-gain[0]-19*gain[2]
        return (1, b, 19, 204, 1), budget, base, gain, price
    if d == 9 and b < 15:
        cap = int(b == 14)
        i, m = b, 249-2*b-cap
        spec = {
            10: "1.40 .047 .005 -.247985 -.126981 .002561 .000047",
            11: "1.50 .051 .005 -.153513 -.054025 .002983 .000051",
            12: "1.62 .056 .005 -.059632 .028752 .003556 .000056",
            13: "1.72 .061 .005 .015541 .112483 .004178 .000061",
            14: "1.82 .061 .005 .040643 .116686 .004178 .000061",
        }
        beta, eta, delt, c, p, rho, kap = map(F, spec[b].split())
        budget = 18_000_000_000
        t = eta
        extra = c+t*t+kap+eta*delt/2
        mass = (b*beta-delt, beta, F(1), eta, 1+t)
        linear = (p*b-delt*delt-kap, p, c, rho, extra)
        gain = [integer(3000*w) for w in mass]
        price = [round(budget*(w/1000-v/2_000_000)) for w,v in zip(mass,linear)]
        price[0] = b*price[1]-integer(18_000_000*delt)+round(9000*(delt*delt+kap))
        base = 3_000_000-gain[0]-i*gain[2]
    else:
        i = min(b, 2*d-2)
        cap = 0
        j = (b+1)//2+F(1, 2)
        m = min(249-i-b, integer((2*d-2)*j))
        lam = j-F(1, 8) if i == 2*d-3 else F(9, 8)
        mass = (2*b*j-lam/2, 2*j, j, F(1), F(1))
        linear = (-F(11*b,48)+lam*2*b*j-lam*lam/4-F(1,16),
                  2*j*lam-F(11,48), j*lam-F(11,48), lam, lam)
        budget = 15_000_000_000
        gain = [integer(224*w) for w in mass]
        price = [round(1200000*w-48*v) for w,v in zip(mass,linear)]
        base = 2_800_000-gain[0]-i*gain[2]
    return (1, b, i, m, cap), budget, base, gain, price


def token(x):
    return str(x//1000) if x % 1000 == 0 else f"{x//1000}.{x%1000:03d}"


def render(sizes, budget, base, gain, price):
    k = sum(sizes)
    stride = 3 if 3*k-1 <= 500 else 2
    n = stride*(k-1)+2
    unit = budget//500000
    assert unit*500000 == budget
    slots = [g for g in (0,1,2,4,3) for _ in range(sizes[g])]
    lines = [f"{n} 1 {budget}"]
    tasks = [(0,1)]*n
    table = [dict(),dict()]
    win = [f"{j+1} {j+1}" for j in range(n)]
    for j, g in enumerate(slots):
        start = j*stride
        a, b = (start+1, start) if g in (1,2) else (start,start+1)
        risk = min(1000, price[g]//unit)
        fee = price[g]-unit*risk
        pin = (10000,1000,1,1,1000)[g]
        out = (fee+pin-1)//pin
        tasks[a] = (pin*out-fee,pin)
        tasks[b] = (out,1)
        table[0][b] = (a, token(gain[g]))
        table[1][b] = (a, token(risk))
        win[a] = win[b] = f"{start+1} {start+2}"
    for j, (out, p) in enumerate(tasks):
        s = max(0, min(100000, base-100000*j))
        lines.append(f"{token(s)} {out} {p} 1")
    blank = " ".join(["0"]*n)
    for tab in table:
        for j in range(n):
            if j in tab:
                a,s = tab[j]
                lines.append("0 "*a+s+" 0"*(n-a-1))
            else:
                lines.append(blank)
    return ("\n".join([*lines,"0",*win])+"\n").encode("ascii")


def readback(raw, sizes, budget, base, gain, price):
    with TemporaryDirectory(dir=ROOT) as directory:
        file = Path(directory)/"sample.in"
        file.write_bytes(raw)
        data = Instance(file)
    n = data.n
    assert n <= 500 and not data.edges and data.L == 1 and data.Q == base and data.B == budget
    assert all(0 <= q <= 100000 and 0 <= out <= 50000 and 1 <= p <= 10000 and v == 1
               for q,out,p,v in data.items)
    starts = [j for j, win in enumerate(data.windows) if win == (j+1,j+2)]
    groups = [g for g in (0,1,2,4,3) for _ in range(sizes[g])]
    assert len(starts) == len(groups)
    assert all(data.windows[j] == data.windows[j+1] for j in starts)
    assert all(j in starts or j-1 in starts or win == (j+1,j+1)
               for j,win in enumerate(data.windows))
    for matrix, limit in ((data.S,100000), (data.R,1000)):
        for j, x in enumerate(matrix):
            if x:
                a,b = divmod(j,n)
                assert abs(a-b) == 1 and min(a,b) in starts and 0 < x <= limit
    count = 0
    def run(point, single=None):
        nonlocal count
        count += 1
        seq = list(range(1,n+1))
        left = list(point)
        for ix, (j,g) in enumerate(zip(starts,groups)):
            bit = (ix == single) if single is not None else bool(left[g])
            left[g] -= int(bit)
            if bit != (g in (1,2)):
                seq[j],seq[j+1] = seq[j+1],seq[j]
        assert not any(left)
        status = data.judge(" ".join(map(str,seq)).encode())
        assert status["valid"]
        q = base+sum(a*w for a,w in zip(point,gain))
        assert q == status["quality_milli"]
        return status["cost"], status["risk_milli"]
    c0, zero = run((0,0,0,0,0))
    assert zero == 0
    steps = [0]*5
    for j,g in enumerate(groups):
        point = tuple(int(i == g) for i in range(5))
        fee,risk = run(point,j)
        assert fee-c0+risk*(budget//500000) == price[g]
        assert fee-c0 >= 0
        if steps[g]:
            assert steps[g] == fee-c0
        steps[g] = fee-c0
    top, _ = run(sizes)
    assert top == c0+sum(a*w for a,w in zip(sizes,steps)) <= budget
    _,b,i,m,cap = sizes
    for pt in ((0,b,i,0,0),(1,0,0,m,cap),(1,0,i,0,0),(1,0,i,1,0),(1,1,i-2,0,0)):
        cost, risk = run(pt)
        assert cost-c0+risk*(budget//500000) == sum(x*y for x,y in zip(pt,price))
    return dict(n=n,c0=c0,max_fee=top,calls=count,sha256_raw=sha256(raw).hexdigest())


def test(d,b):
    sizes, budget, base, gain, price = params(d,b)
    _, _, i, m, cap = sizes
    k = sum(sizes)
    raw = render(sizes,budget,base,gain,price)
    info = readback(raw,sizes,budget,base,gain,price)
    den = 1
    factors = []
    for j in range(22,0,-1):
        den *= j*budget
        factors.append(den)
    den *= base+100000*(info["n"]-1)
    def bounds(a,x,y,z,v):
        p = info['c0']+a*price[0]+x*price[1]+y*price[2]+z*price[3]+v*price[4]
        assert 0 < p < budget
        q = 100*(base+a*gain[0]+x*gain[1]+y*gain[2]+z*gain[3]+v*gain[4])
        acc = 1
        for step in factors:
            acc = step-p*acc
        return q*(acc-p**22), q*acc

    lo,hi = bounds(0,b,i,0,0)
    gap = den*100
    critical_gap = gap
    display_variants = []
    def rounded(num):
        return ((2*num*10**10+den)//(2*den), num*10**10//den)
    assert rounded(lo) == rounded(hi)
    valid = {}
    shell = set()
    for a,x,y,v in product(range(2),range(b+1),range(i+1),range(cap+1)):
        accepted = []
        for z in range(m+1):
            l,h = bounds(a,x,y,z,v)
            if (a,x,y,z,v)==(0,b,i,0,0) or l > hi:
                accepted.append(z)
                dist = a+b-x+i-y+z+v
                assert not dist or dist >= b+2, (a,x,y,z,v,dist)
                if dist == b+2:
                    shell.add((a,b-x,i-y,z,v))
            else:
                assert h<lo
                gap = min(gap,lo-h)
                critical = a+b-x+i-y+z+v <= b+2 or (not a and b-x >= d)
                if critical:
                    critical_gap = min(critical_gap, lo-h)
                if (lo-h)*10**10 <= den:
                    assert rounded(l) == rounded(h)
                    assert not critical
                    display_variants.append([(a,x,y,z,v), rounded(h), rounded(lo)])
        if accepted:
            assert len(accepted)==accepted[-1]-accepted[0]+1
            valid[a,x,y,v] = accepted[0],accepted[-1]
    assert critical_gap*10**10 > den
    assert valid[1,0,i,0][0] == 1 and valid[1,1,i-2,0][0] == 0
    if cap:
        assert valid[1,0,i-1,1][0] == 0
    assert valid[1,0,0,cap][1] == m
    assert not any(a==0 and b-x>=d for a,x,y,v in valid)
    tests=0
    for a,x,y,v in product(range(2),range(d+1),range(d+1),range(cap+1)):
        z=d-a-x-y-v
        if z<0:
            continue
        for aa,xx,yy,zz,vv in product(*(range(c+1) for c in (a,x,y,z,v))):
            assert any(aa<=a0<=aa+1-a and xx<=x0<=xx+b-x and yy<=y0<=yy+i-y
                       and vv<=v0<=vv+cap-v and first<=m+zz-z and last>=zz
                       for (a0,x0,y0,v0),(first,last) in valid.items()), (a,x,y,z,v,aa,xx,yy,zz,vv)
            tests+=1
    first_i = int((1,0,0,0) not in valid)
    route = ([(1,0,0,1)] if cap else [])+[(1,0,z,0) for z in range(first_i,i)]+[(1,1,i-2,0)]
    segments = [valid[pt] for pt in route]
    high = max(max(p-q,r-s,0)+sum(abs(a-b) for a,b in zip(route[j],route[j+1]))
               for j,((p,s),(r,q)) in enumerate(zip(segments,segments[1:])))
    assert high <= b+1
    for a,x,y,v in product(range(2),range(b+1),range(i+1),range(cap+1)):
        z=b+2-a-x-y-v
        if 0<=z<=m:
            assert z or (y and v) or (x and y>=2) or (a and x==b)
        z-=1
        if 0<=z<=m:
            support=(a,x,y,z,v)
            assert any(support[:j]+(u+1,)+support[j+1:] not in shell
                       for j,(u,sz) in enumerate(zip(support,sizes)) if u<sz)
    path = ROOT/f"d{d}-b{b}.in.gz"
    if sys.argv[1:]==["--emit"]:
        path.write_bytes(gzip.compress(raw,compresslevel=9,mtime=0))
    assert gzip.decompress(path.read_bytes()) == raw
    return dict(**info,d=d,b=b,i=i,m=m,M=cap,k=k,r=b+2,w=k-b-1,price=price,gain=gain,
                modes=tests,through_U=high,path_rows=segments,
                checked_counts=2*(b+1)*(i+1)*(m+1)*(cap+1),gap_floor_1e12=gap*10**12//den,
                critical_gap_floor_1e12=critical_gap*10**12//den, close_bad=display_variants)


if __name__ == "__main__":
    print(json.dumps([test(d,b) for d in (9,10,11)
                      for b in range(10 if d==9 else 2*d-3,2*d)],indent=2))
