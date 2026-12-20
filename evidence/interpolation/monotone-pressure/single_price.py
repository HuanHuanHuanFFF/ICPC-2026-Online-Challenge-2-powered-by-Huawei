"""Two native price obstructions and small checks of the adjacent price sweep."""
from decimal import Decimal as D
from fractions import Fraction as F
from itertools import combinations,product
import json

from test_pressure import HERE, native, bits_route


def example(full):
    labels = list(range(250))+list(range(249,-1,-1))
    low = 33430 if full else 33708
    old = bits_route(labels,[0]*250)
    arcs = {}
    for pos,(a,b) in enumerate(zip(old,old[1:])):
        i,j = a//2,b//2
        for x,y in product((0,1),repeat=2):
            if i==j and x!=y:
                continue
            if not full and i in (0,249):
                reading = (250*x if i==0 else 125*(1-x),0)
            elif full and (i,j)==(125,124):
                # Half the change belongs to each of the opposite-sign switches.
                h = 1-x+y
                reading = (low+(100000-low)*h//2,500*h)
            elif i<=124:
                surplus = 0
                if full:
                    if pos<250:
                        surplus = 410 if i==0 else (1 if i<=67 else (-421 if i==124 else -1))
                else:
                    if i<=67:
                        surplus = int(pos<250)
                    else:
                        surplus = -int(pos<250 or i>=115)
                reading = (100000 if x else low-surplus,1000*x)
            else:
                reading = (low if x else 100000,1000*(1-x))
            arcs[a^x,b^y] = reading
    data = dict(labels=labels,tasks=[(0,0,1,1)]*500,length=1,budget=500,arcs=arcs)
    if full:
        witness = [0]+[j for i in range(1,124) for j in (249-i,i)]+[249,125,124]
        # Descending tilt priority at lambda equal to the common base rate.
        priced = list(range(68))+list(range(249,124,-1))+list(range(68,125))
    else:
        witness = [0]+[j for i in range(1,125) for j in (249-i,i)]+[249]
        priced = [0]+list(range(1,68))+list(range(248,124,-1))+list(range(68,125))+[249]
    name = "price-full" if full else "price-sparse"
    return dict(name=name,labels=labels,input_sha256=native(data,name),witness=witness,priced=priced,
                lambda0=str(F(100000-low,100000)))


def fraction_floor(omega):
    if not omega:
        return D(1)
    u = omega/(omega.exp()-1)
    return u*(1-u).exp()


def small():
    examples = tested_orders = tied_swaps = 0
    for k in range(2,7):
        values = [p for p in product((-1,0,1),repeat=k) if not sum(p)]
        for gain,risk in product(values,repeat=2):
            examples += 1
            # Unnormalized X starts at 4. Difference in the risk exponent is r/5.
            knots = {F(0)}
            for i,j in combinations(range(k),2):
                if risk[i]!=risk[j]:
                    p = F(gain[i]-gain[j],risk[i]-risk[j])
                    if p>=0:
                        knots.add(p)
            order = sorted(range(k),key=lambda i:(-gain[i],-risk[i],i))
            best = D(0)
            def path():
                nonlocal tested_orders
                tested_orders += 1
                g = r = 0
                ret = D(1)
                for i in order:
                    g += gain[i]
                    r += risk[i]
                    ret = min(ret,(4+g)*exp_table[r]/4)
                return ret
            best = path()
            for slope in sorted(knots):
                key = [g*slope.denominator-r*slope.numerator for g,r in zip(gain,risk)]
                target = sorted(range(k),key=lambda i:(-key[i],risk[i],i))
                for j,v in enumerate(target):
                    loc = order.index(v)
                    while loc>j:
                        assert key[order[loc-1]]==key[v]
                        order[loc-1],order[loc]=order[loc],order[loc-1]
                        tied_swaps += 1
                        loc -= 1
                        best = max(best,path())
            size = max(sum(z for z in risk if z>0),max(risk)-min(risk))
            assert best+D("1e-50")>=floor_table[size]
    return dict(examples=examples,tested_orders=tested_orders,tied_swaps=tied_swaps)


if __name__=="__main__":
    assert __debug__
    exp_table = {i:(-D(i)/5).exp() for i in range(-3,4)}
    floor_table = {i:fraction_floor(D(i)/5) for i in range(4)}
    report = dict(examples=[example(False),example(True)],sweep=small())
    print(report["sweep"])
    (HERE/"single.json").write_bytes((json.dumps(report)+"\n").encode())
