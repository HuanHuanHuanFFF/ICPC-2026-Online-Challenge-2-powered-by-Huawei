"""Fixed equal-pass input and exact upper-bound tables for the 166-observation case."""
from fractions import Fraction as F
from gzip import compress, decompress
from hashlib import sha256
from math import comb, factorial
import sys

from review import HERE, display, exp_interval, mass


def upper():
    p = 166
    u,v = F(3,998), F(3,1000)
    inv = exp_interval(F(1))[1]
    moments = [0, 0]
    crude = 0
    for a in range(84):
        b = p-a
        # One increasing i, one decreasing j. Each term has weight
        # binomial(a,i) binomial(b,j) |a-b-2i+2j|^k for k=1,2.
        one, two = [0]*(b+2), [0]*(b+2)
        old = 0
        for i in range(a+1):
            f, g = [0]*(b+2), [0]*(b+2)
            x = 0
            for j in range(b,-1,-1):
                z = abs(a-b-2*i+2*j)
                w = comb(a,i)*comb(b,j)*z
                x = max(x,w)
                f[j] = max(one[j], f[j+1], one[j+1]+w)
                g[j] = max(two[j], g[j+1], two[j+1]+w*z)
            old += x
            one,two = f,g
        assert one[0] <= old
        crude = max(crude,old)
        moments[0] = max(moments[0], one[0])
        moments[1] = max(moments[1], two[0])
    c,d = [F(m,2**p) for m in moments]
    pin = (u+v)*mass(166)
    print("one-axis step upper",display(100*inv*((u+v)*F(crude,2**p)+pin),up=True))
    print("antichain bounds",display(c,up=True),display(d,up=True))
    limited = [min(c,i*mass(i)*mass(167-i)) for i in range(167)]
    damping = [exp_interval(v*max(0,j-1))[1] for j in range(167)]
    primary,i,j = max(((u*limited[i]+(1-u*i)*v*limited[j])*damping[j],i,j)
                      for i in range(167) for j in range(167))
    rest = (u*v+v*v/2)*d
    step = 100*inv*(primary+rest+pin)
    L = lambda m: (F(m*m*1000,4587)-m)/2
    smooth = 100*(inv*mass(149)/(2*L(150))+mass(148)/(4*L(150)*L(149)))
    assert smooth > F(100,2**18) > F(200,2**167)
    print("linear",display(primary,up=True),"i,j",i,j)
    print("quadratic",display(rest,up=True),"pin",display(pin,up=True))
    print("step",display(step,up=True),"smooth",display(smooth,up=True))
    assert step+smooth < F(116,1000)
    print("total cap",display(step+smooth,up=True))


def source():
    n = 500
    w = [10000]+[101]*83+[100]*83
    gain = [["100" if i!=j else "0" for j in range(n)] for i in range(n)]
    outputs = [0]*n
    windows = [(i,i) for i in range(1,n+1)]
    for i,d in enumerate(w):
        a,b = 3*i, 3*i+1
        outputs[b] = d
        windows[a] = windows[b] = (a+1,b+1)
        if i:
            first,last = (b,a) if i<=83 else (a,b)
            gain[a-1][first] = "0"
            gain[first][last] = "0"
            if b+1<n:
                gain[last][b+1] = "0"
    base = n+sum(z*(10000+n-1-i) for i,z in enumerate(outputs))
    lines = [f"{n} 1 {base+8341}"]+[f"0 {z} 1 10000" for z in outputs]
    lines += [" ".join(row) for row in gain]+[" ".join(["0"]*n)]*n
    lines += ["0"]+[f"{l} {r}" for l,r in windows]
    return ("\n".join(lines)+"\n").encode("ascii")


def lower():
    name = HERE/"equal-pass.in.gz"
    if "--record" in sys.argv:
        with name.open("xb") as f:
            f.write(compress(source(),mtime=0))
    raw = decompress(name.read_bytes())
    assert raw == source()
    print("input raw",sha256(raw).hexdigest())
    lines = raw.decode("ascii").splitlines()
    n,L,B = map(int,lines[0].split())
    base = B-8341
    assert (n,L,B) == (500,1,275958217)
    jobs = [tuple(map(int,t.split())) for t in lines[1:n+1]]
    assert all(q==0 and 0 <= o <= 50000 and p==1 and r==10000 for q,o,p,r in jobs)
    gains = [tuple(map(int,t.split())) for t in lines[n+1:2*n+1]]
    assert all(len(row)==n and row[i]==0 and set(row)<={0,100} for i,row in enumerate(gains))
    assert all(list(map(int,t.split()))==[0]*n for t in lines[2*n+1:3*n+1])
    assert lines[3*n+1] == "0"
    windows = [tuple(map(int,t.split())) for t in lines[3*n+2:]]
    assert len(windows)==n and all(1 <= l <= r <= n for l,r in windows)

    def read(flips):
        word = list(range(n))
        for z in flips:
            a,b = 3*z,3*z+1
            word[a],word[b] = word[b],word[a]
        length,fee,quality = L,0,0
        for k,i in enumerate(word):
            assert windows[i][0]<=k+1<=windows[i][1]
            _,o,p,r = jobs[i]
            fee += p*length+o*r
            length += o
            if k:
                quality += gains[word[k-1]][i]
        return fee,quality//100

    assert read([])==(base,251)
    assert read([0])==(base+10000,251)
    for i in range(1,167):
        expected = (base+101,248) if i<=83 else (base+100,254-int(i==166))
        assert read([i])==expected
    total, paths = 0, 0
    passing = [0,0]
    den = 24*B**4
    for j in range(84):
        for k in range(84):
            for last in (0,1):
                if 0 <= k-last <= 82:
                    flipped = list(range(1,j+1))+list(range(84,84+k-last))+[166]*last
                    assert read(flipped) == (base+101*j+100*k,251-3*j+3*k-last)
                    paths += 1
            amount = comb(83,j)*comb(83,k)
            x = 8341-101*j-100*k
            if x < 0:
                continue
            passing[(j+k)%2] += amount
            approx = sum(24//factorial(r)*x**r*B**(4-r) for r in range(5))
            total += (-1)**(j+k)*amount*(83*(251-3*j+3*k)-k)*approx
    assert total < 0 and passing == [2**164]*2
    value = -F(100*total,499*83*den*2**166)
    inv_lo,inv_hi = exp_interval(F(1))
    z = F(8341,B)
    error = 100*z**5/(120*(1-z))
    low, high = inv_lo*(value-error), inv_hi*(value+error)
    assert low > F(3,100)
    print("layer paths",paths,"passing ratio",F(passing[0],2**166))
    print("equal-pass gap",display(low),display(high,up=True))
    print("conditional gap",display(4*low),display(4*high,up=True))


if __name__ == "__main__":
    assert __debug__
    upper()
    lower()
